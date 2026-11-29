/**
 * @file cobol_serde_sql.c
 * @brief Module K — Connectionless SQL DDL, escaped literals, parameterized
 * DML (`INSERT`, `UPSERT`, `UPDATE`, `SELECT`, `IN (...)`, `ARRAY[...]`), tuple
 * & dump parsers, and driver-agnostic `sql_row_t` / `sql_rowset_t` /
 * `sql_params_t` hydration maps across 6 SQL dialects.
 * @ingroup cobol_serde_ffi
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <stdlib.h>
#include <string.h>
/* clang-format on */

/* ========================================================================= *
 * Handle Guards & Dynamic String Builder                                    *
 * ========================================================================= */

/**
 * @brief Validates a `cobol_serde_sql_row_t` handle.
 *
 * @param[in] row Handle to inspect.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_HANDLE`, or
 * `STALE_HANDLE`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_row_check(const cobol_serde_sql_row_t *row) {
  if (!row) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (row->magic == CSRD_FREED_MAGIC) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  if (row->magic != COBOL_SERDE_MAGIC_SQL_ROW) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  return COBOL_SERDE_OK;
}

/**
 * @brief Validates a `cobol_serde_sql_rowset_t` handle.
 *
 * @param[in] rs Handle to inspect.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_HANDLE`, or
 * `STALE_HANDLE`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_rowset_check(const cobol_serde_sql_rowset_t *rs) {
  if (!rs) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (rs->magic == CSRD_FREED_MAGIC) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  if (rs->magic != COBOL_SERDE_MAGIC_SQL_ROWSET) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  return COBOL_SERDE_OK;
}

/**
 * @brief Validates a `cobol_serde_sql_params_t` handle.
 *
 * @param[in] pm Handle to inspect.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_HANDLE`, or
 * `STALE_HANDLE`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_params_check(const cobol_serde_sql_params_t *pm) {
  if (!pm) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (pm->magic == CSRD_FREED_MAGIC) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  if (pm->magic != COBOL_SERDE_MAGIC_SQL_PARAMS) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  return COBOL_SERDE_OK;
}

/**
 * @brief Validates a `cobol_serde_type_t` handle for SQL operations.
 *
 * @param[in] th Type handle to inspect.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_HANDLE`, or
 * `STALE_HANDLE`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_sql_type_check(const cobol_serde_type_t *th) {
  if (!th) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (th->magic == CSRD_FREED_MAGIC) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  if (th->magic != COBOL_SERDE_MAGIC_TYPE) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  return COBOL_SERDE_OK;
}

/**
 * @brief Matches an ASCII keyword case-insensitively against `s[0..len)`.
 *
 * @param[in] s Candidate character slice.
 * @param[in] len Byte length of `s`.
 * @param[in] kw_lower Lowercase NUL-terminated ASCII keyword.
 * @return `COBOL_SERDE_OK` on exact case-insensitive match, else `NOT_FOUND`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_kw_match(const char *s, size_t len, const char *kw_lower) {
  size_t i;
  for (i = 0u; kw_lower[i] != '\0'; i++) {
    if (i >= len ||
        (((unsigned char)s[i] | 0x20u) != (unsigned char)kw_lower[i])) {
      return COBOL_SERDE_ERR_NOT_FOUND;
    }
  }
  return (i == len) ? COBOL_SERDE_OK : COBOL_SERDE_ERR_NOT_FOUND;
}

/**
 * @brief Dynamic SQL text accumulator buffer.
 */
typedef struct csrd_sbuf {
  /** @brief Heap character storage. */
  char *data;
  /** @brief Current byte length. */
  size_t len;
  /** @brief Allocated byte capacity. */
  size_t cap;
} csrd_sbuf_t;

/**
 * @brief Appends `n` bytes from `s` to `sb`.
 *
 * @param[in,out] sb Dynamic string buffer.
 * @param[in] s Source bytes.
 * @param[in] n Number of bytes to append.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_MEMORY`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_sb_add(csrd_sbuf_t *sb,
                                                              const char *s,
                                                              size_t n) {
  if (sb->len + n + 2u > sb->cap) {
    size_t ncap = (sb->cap + n + 64u) * 2u;
    char *grown = NULL;
    cobol_serde_error_t rc = csrd_realloc(sb->data, ncap, (void **)&grown);
    if (rc != COBOL_SERDE_OK) {
      return rc;
    }
    sb->data = grown;
    sb->cap = ncap;
  }
  if (n > 0u) {
    memcpy(sb->data + sb->len, s, n);
    sb->len += n;
  }
  sb->data[sb->len] = '\0';
  return COBOL_SERDE_OK;
}

/**
 * @brief Appends a NUL-terminated C string `s` to `sb`.
 *
 * @param[in,out] sb Dynamic string buffer.
 * @param[in] s NUL-terminated C string.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_MEMORY`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_sb_puts(csrd_sbuf_t *sb,
                                                               const char *s) {
  return csrd_sb_add(sb, s, strlen(s));
}

/**
 * @brief Appends an unsigned integer in base-10 ASCII onto `sb`.
 *
 * @param[in,out] sb Dynamic string buffer.
 * @param[in] val Unsigned value to format.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_MEMORY`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_sb_put_ul(csrd_sbuf_t *sb, unsigned long val) {
  char buf[32];
  size_t pos = sizeof(buf);
  memset(buf, 0, sizeof(buf));
  do {
    buf[--pos] = (char)('0' + (val % 10ul));
    val /= 10ul;
  } while (val > 0ul);
  return csrd_sb_add(sb, buf + pos, sizeof(buf) - pos);
}

/**
 * @brief Releases dynamic SQL buffer `sb` and copies result to `out_sql`.
 *
 * @param[in,out] sb Dynamic string buffer.
 * @param[in] primary Existing status code.
 * @param[out] out_sql Destination `PIC X` buffer.
 * @param[in] sql_cap Capacity of `out_sql`.
 * @param[out] out_len Receives exact SQL text length.
 * @return Combined `cobol_serde_error_t`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_sb_finish(csrd_sbuf_t *sb, cobol_serde_error_t primary, char *out_sql,
               cobol_serde_u32_t sql_cap, cobol_serde_u32_t *out_len) {
  cobol_serde_error_t rc = primary;
  if (rc == COBOL_SERDE_OK) {
    rc = cobol_serde_bytes_to_picx(sb->data ? sb->data : "",
                                   (cobol_serde_u32_t)sb->len, out_sql, sql_cap,
                                   out_len);
  }
  return cobol_serde_keep_err(rc, csrd_free(sb->data));
}

/**
 * @brief Frees heap members inside a `csrd_sql_cell_t`.
 *
 * @param[in,out] cell SQL cell to clean up.
 * @return Always `COBOL_SERDE_OK`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_cell_cleanup(csrd_sql_cell_t *cell) {
  cobol_serde_error_t rc = csrd_free(cell->col_name);
  rc = cobol_serde_keep_err(rc, csrd_free(cell->bytes));
  memset(cell, 0, sizeof(*cell));
  return rc;
}

/* ========================================================================= *
 * sql_row_t, sql_rowset_t & sql_params_t Builders & Inspectors              *
 * ========================================================================= */

COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_sql_params_new(cobol_serde_sql_params_t **out_params) {
  cobol_serde_sql_params_t *h = NULL;
  cobol_serde_error_t rc = csrd_calloc(1u, sizeof(*h), (void **)&h);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  h->magic = COBOL_SERDE_MAGIC_SQL_PARAMS;
  rc = csrd_next_generation(&h->generation);
  *out_params = h;
  return rc;
}

/**
 * @brief Appends a typed parameter cell onto `pm`.
 *
 * @param[in,out] pm SQL bind-parameter handle.
 * @param[in] src Source cell (deep-copied without `col_name`).
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_MEMORY`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_params_push_cell(
    cobol_serde_sql_params_t *pm, const csrd_sql_cell_t *src) {
  cobol_serde_error_t rc = COBOL_SERDE_OK;
  if (pm->n_items == pm->cap_items) {
    size_t ncap = (pm->cap_items == 0u) ? 8u : (pm->cap_items * 2u);
    csrd_sql_cell_t *grown = NULL;
    rc = csrd_realloc(pm->items, ncap * sizeof(*grown), (void **)&grown);
    if (rc != COBOL_SERDE_OK) {
      return rc;
    }
    memset(grown + pm->cap_items, 0, (ncap - pm->cap_items) * sizeof(*grown));
    pm->items = grown;
    pm->cap_items = ncap;
  }
  {
    csrd_sql_cell_t *dst = &pm->items[pm->n_items];
    *dst = *src;
    dst->col_name = NULL;
    dst->bytes = NULL;
    if (src->bytes) {
      rc = csrd_strndup(src->bytes, (size_t)src->byte_len, &dst->bytes);
      if (rc != COBOL_SERDE_OK) {
        return rc;
      }
    }
    pm->n_items++;
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_new(cobol_serde_sql_row_t **out_row) {
  cobol_serde_sql_row_t *h = NULL;
  cobol_serde_error_t rc;
  if (!out_row) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_row = NULL;
  rc = csrd_calloc(1u, sizeof(*h), (void **)&h);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  h->magic = COBOL_SERDE_MAGIC_SQL_ROW;
  rc = csrd_next_generation(&h->generation);
  *out_row = h;
  return rc;
}

/**
 * @brief Finds or allocates a named column slot inside `row`.
 *
 * @param[in,out] row Validated SQL row handle.
 * @param[in] col_name Column name buffer.
 * @param[in] name_len Byte length of `col_name`.
 * @param[out] out_cell Receives mutable pointer to column cell.
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_row_slot(cobol_serde_sql_row_t *row, const char *col_name,
              cobol_serde_u32_t name_len, csrd_sql_cell_t **out_cell) {
  char *cname = NULL;
  size_t i;
  cobol_serde_error_t rc;
  if (!col_name || name_len == 0u) {
    return !col_name ? COBOL_SERDE_ERR_NULL_POINTER
                     : COBOL_SERDE_ERR_INVALID_ARG;
  }
  rc = cobol_serde_picx_to_cstr(col_name, name_len, 1, &cname);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  for (i = 0u; i < row->n_cols; i++) {
    if (strcmp(row->cols[i].col_name, cname) == 0) {
      rc = csrd_free(row->cols[i].bytes);
      row->cols[i].bytes = NULL;
      row->cols[i].byte_len = 0u;
      *out_cell = &row->cols[i];
      return cobol_serde_keep_err(rc, csrd_free(cname));
    }
  }
  if (row->n_cols == row->cap_cols) {
    size_t ncap = (row->cap_cols == 0u) ? 8u : (row->cap_cols * 2u);
    csrd_sql_cell_t *grown = NULL;
    rc = csrd_realloc(row->cols, ncap * sizeof(*grown), (void **)&grown);
    if (rc != COBOL_SERDE_OK) {
      return cobol_serde_keep_err(rc, csrd_free(cname));
    }
    memset(grown + row->cap_cols, 0, (ncap - row->cap_cols) * sizeof(*grown));
    row->cols = grown;
    row->cap_cols = ncap;
  }
  row->cols[row->n_cols].col_name = cname;
  *out_cell = &row->cols[row->n_cols];
  row->n_cols++;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_col_count(const cobol_serde_sql_row_t *row,
                              cobol_serde_u32_t *out_cols) {
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_cols) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_cols = (cobol_serde_u32_t)row->n_cols;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_col_name(const cobol_serde_sql_row_t *row,
                             cobol_serde_u32_t col_idx, char *out_buf,
                             cobol_serde_u32_t buf_cap,
                             cobol_serde_u32_t *out_len) {
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_len || (!out_buf && buf_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((size_t)col_idx >= row->n_cols) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  return cobol_serde_cstr_to_picx(row->cols[col_idx].col_name, out_buf, buf_cap,
                                  out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_set_null(cobol_serde_sql_row_t *row, const char *col_name,
                             cobol_serde_u32_t name_len) {
  csrd_sql_cell_t *c = NULL;
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc == COBOL_SERDE_OK) {
    rc = csrd_row_slot(row, col_name, name_len, &c);
  }
  if (rc == COBOL_SERDE_OK) {
    c->kind = COBOL_SERDE_SQL_VAL_NULL;
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_set_i64(cobol_serde_sql_row_t *row, const char *col_name,
                            cobol_serde_u32_t name_len, cobol_serde_i64_t val) {
  csrd_sql_cell_t *c = NULL;
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc == COBOL_SERDE_OK) {
    rc = csrd_row_slot(row, col_name, name_len, &c);
  }
  if (rc == COBOL_SERDE_OK) {
    c->kind = COBOL_SERDE_SQL_VAL_I64;
    c->i64_val = val;
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_set_f64(cobol_serde_sql_row_t *row, const char *col_name,
                            cobol_serde_u32_t name_len, double val) {
  csrd_sql_cell_t *c = NULL;
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc == COBOL_SERDE_OK) {
    rc = csrd_row_slot(row, col_name, name_len, &c);
  }
  if (rc == COBOL_SERDE_OK) {
    c->kind = COBOL_SERDE_SQL_VAL_F64;
    c->f64_val = val;
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_set_decimal(cobol_serde_sql_row_t *row,
                                const char *col_name,
                                cobol_serde_u32_t name_len,
                                const cobol_serde_decimal_t *dec) {
  csrd_sql_cell_t *c = NULL;
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!dec) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = csrd_row_slot(row, col_name, name_len, &c);
  if (rc == COBOL_SERDE_OK) {
    c->kind = COBOL_SERDE_SQL_VAL_DECIMAL;
    c->dec_val = *dec;
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_set_str(cobol_serde_sql_row_t *row, const char *col_name,
                            cobol_serde_u32_t name_len, const char *str_buf,
                            cobol_serde_u32_t str_len,
                            cobol_serde_i32_t trim_spaces) {
  csrd_sql_cell_t *c = NULL;
  char *dup = NULL;
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_picx_to_cstr(str_buf, str_len, trim_spaces, &dup);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_row_slot(row, col_name, name_len, &c);
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, csrd_free(dup));
  }
  c->kind = COBOL_SERDE_SQL_VAL_STR;
  c->bytes = dup;
  c->byte_len = (cobol_serde_u32_t)strlen(dup);
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_set_blob(cobol_serde_sql_row_t *row, const char *col_name,
                             cobol_serde_u32_t name_len,
                             const cobol_serde_u8_t *blob_bytes,
                             cobol_serde_u32_t blob_len) {
  csrd_sql_cell_t *c = NULL;
  char *dup = NULL;
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!blob_bytes && blob_len > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = csrd_strndup((const char *)blob_bytes, (size_t)blob_len, &dup);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_row_slot(row, col_name, name_len, &c);
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, csrd_free(dup));
  }
  c->kind = COBOL_SERDE_SQL_VAL_BLOB;
  c->bytes = dup;
  c->byte_len = blob_len;
  return COBOL_SERDE_OK;
}

/**
 * @brief Extracts typed value from a `csrd_sql_cell_t` for row/params getters.
 *
 * @param[in] cell Source SQL cell.
 * @param[in] want Expected `cobol_serde_sql_val_kind_t`.
 * @return `COBOL_SERDE_OK`, `ERR_NULL_VALUE`, or `ERR_TYPE_MISMATCH`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_cell_expect(const csrd_sql_cell_t *cell, cobol_serde_sql_val_kind_t want) {
  if (cell->kind == COBOL_SERDE_SQL_VAL_NULL) {
    return COBOL_SERDE_ERR_NULL_VALUE;
  }
  return (cell->kind == want) ? COBOL_SERDE_OK : COBOL_SERDE_ERR_TYPE_MISMATCH;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_get_type(const cobol_serde_sql_row_t *row,
                             cobol_serde_u32_t col_idx,
                             cobol_serde_sql_val_kind_t *out_kind) {
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_kind) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((size_t)col_idx >= row->n_cols) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  *out_kind = row->cols[col_idx].kind;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_get_is_null(const cobol_serde_sql_row_t *row,
                                cobol_serde_u32_t col_idx,
                                cobol_serde_i32_t *out_is_null) {
  cobol_serde_sql_val_kind_t k = COBOL_SERDE_SQL_VAL_NULL;
  cobol_serde_error_t rc = cobol_serde_sql_row_get_type(row, col_idx, &k);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_is_null) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_is_null = (k == COBOL_SERDE_SQL_VAL_NULL) ? 1 : 0;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_get_i64(const cobol_serde_sql_row_t *row,
                            cobol_serde_u32_t col_idx,
                            cobol_serde_i64_t *out_val) {
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((size_t)col_idx >= row->n_cols) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  rc = csrd_cell_expect(&row->cols[col_idx], COBOL_SERDE_SQL_VAL_I64);
  if (rc == COBOL_SERDE_OK) {
    *out_val = row->cols[col_idx].i64_val;
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_get_f64(const cobol_serde_sql_row_t *row,
                            cobol_serde_u32_t col_idx, double *out_val) {
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((size_t)col_idx >= row->n_cols) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  rc = csrd_cell_expect(&row->cols[col_idx], COBOL_SERDE_SQL_VAL_F64);
  if (rc == COBOL_SERDE_OK) {
    *out_val = row->cols[col_idx].f64_val;
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_get_decimal(const cobol_serde_sql_row_t *row,
                                cobol_serde_u32_t col_idx,
                                cobol_serde_decimal_t *out_dec) {
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_dec) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((size_t)col_idx >= row->n_cols) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  rc = csrd_cell_expect(&row->cols[col_idx], COBOL_SERDE_SQL_VAL_DECIMAL);
  if (rc == COBOL_SERDE_OK) {
    *out_dec = row->cols[col_idx].dec_val;
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_get_str(const cobol_serde_sql_row_t *row,
                            cobol_serde_u32_t col_idx, char *out_buf,
                            cobol_serde_u32_t buf_cap,
                            cobol_serde_u32_t *out_len) {
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_len || (!out_buf && buf_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((size_t)col_idx >= row->n_cols) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  rc = csrd_cell_expect(&row->cols[col_idx], COBOL_SERDE_SQL_VAL_STR);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  return cobol_serde_bytes_to_picx(row->cols[col_idx].bytes,
                                   row->cols[col_idx].byte_len, out_buf,
                                   buf_cap, out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_get_blob(const cobol_serde_sql_row_t *row,
                             cobol_serde_u32_t col_idx,
                             cobol_serde_u8_t *out_blob,
                             cobol_serde_u32_t blob_cap,
                             cobol_serde_u32_t *out_len) {
  cobol_serde_u32_t blen;
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_len || (!out_blob && blob_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((size_t)col_idx >= row->n_cols) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  rc = csrd_cell_expect(&row->cols[col_idx], COBOL_SERDE_SQL_VAL_BLOB);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  blen = row->cols[col_idx].byte_len;
  *out_len = blen;
  if (blen > 0u && out_blob && blob_cap > 0u) {
    memcpy(out_blob, row->cols[col_idx].bytes,
           (size_t)((blen <= blob_cap) ? blen : blob_cap));
  }
  return (blen > blob_cap) ? COBOL_SERDE_ERR_TRUNCATION : COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_to_json_val(const cobol_serde_sql_row_t *row,
                                cobol_serde_val_t **out_val) {
  cobol_serde_val_t *ov = NULL;
  cobol_serde_obj_t *obj = NULL;
  size_t i;
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  rc = cobol_serde_val_new_object(&ov);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_as_object(ov, &obj);
  for (i = 0u; i < row->n_cols && rc == COBOL_SERDE_OK; i++) {
    const csrd_sql_cell_t *c = &row->cols[i];
    cobol_serde_u32_t kl = (cobol_serde_u32_t)strlen(c->col_name);
    if (c->kind == COBOL_SERDE_SQL_VAL_NULL) {
      rc = cobol_serde_obj_set_null(obj, c->col_name, kl);
    } else if (c->kind == COBOL_SERDE_SQL_VAL_I64) {
      rc = cobol_serde_obj_set_i64(obj, c->col_name, kl, c->i64_val);
    } else if (c->kind == COBOL_SERDE_SQL_VAL_F64) {
      rc = cobol_serde_obj_set_f64(obj, c->col_name, kl, c->f64_val);
    } else if (c->kind == COBOL_SERDE_SQL_VAL_DECIMAL) {
      rc = cobol_serde_obj_set_decimal(obj, c->col_name, kl, &c->dec_val);
    } else if (c->kind == COBOL_SERDE_SQL_VAL_STR) {
      rc = cobol_serde_obj_set_str_raw(obj, c->col_name, kl, c->bytes,
                                       c->byte_len);
    } else {
      JSON_Value *jv = NULL;
      rc = csrd_wire_scalar_to_jval(COBOL_SERDE_SCALAR_BLOB,
                                    (const cobol_serde_u8_t *)c->bytes,
                                    c->byte_len, 0u, 0u, 0, 0, NULL, &jv);
      if (rc == COBOL_SERDE_OK) {
        cdd_c_error_t crc =
            cdd_json_object_set_value(obj->raw, c->col_name, jv);
        if (crc != CDD_C_SUCCESS) {
          cdd_c_error_t frc = cdd_json_value_free(jv);
          rc = cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                                    cobol_serde_error_from_cdd(frc));
        }
      }
    }
  }
  if (obj) {
    rc = cobol_serde_keep_err(rc, cobol_serde_obj_free(obj));
  }
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, cobol_serde_val_free(ov));
  }
  *out_val = ov;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_from_json_val(const cobol_serde_val_t *val,
                                  cobol_serde_sql_row_t **out_row) {
  cobol_serde_sql_row_t *row = NULL;
  const JSON_Object *jobj;
  size_t i;
  cobol_serde_error_t rc = csrd_val_check(val);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_row) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_row = NULL;
  if (val->raw->type != JSONObject) {
    return COBOL_SERDE_ERR_TYPE_MISMATCH;
  }
  rc = cobol_serde_sql_row_new(&row);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  jobj = val->raw->object_val;
  for (i = 0u; i < jobj->count && rc == COBOL_SERDE_OK; i++) {
    const char *k = jobj->names[i];
    cobol_serde_u32_t kl = (cobol_serde_u32_t)strlen(k);
    const JSON_Value *v = jobj->values[i];
    if (v->type == JSONNull) {
      rc = cobol_serde_sql_row_set_null(row, k, kl);
    } else if (v->type == JSONBoolean) {
      rc = cobol_serde_sql_row_set_i64(row, k, kl, v->boolean_val ? 1 : 0);
    } else if (v->type == JSONString) {
      rc = cobol_serde_sql_row_set_str(row, k, kl, v->string_val,
                                       (cobol_serde_u32_t)v->string_len, 0);
    } else if (v->type == JSONNumber) {
      if (v->raw_num_str && strchr(v->raw_num_str, '.') != NULL) {
        cobol_serde_decimal_t dec;
        rc = cobol_serde_decimal_from_str(
            v->raw_num_str, (cobol_serde_u32_t)strlen(v->raw_num_str), &dec);
        if (rc == COBOL_SERDE_OK) {
          rc = cobol_serde_sql_row_set_decimal(row, k, kl, &dec);
        }
      } else if (v->num_kind == 1) {
        rc = cobol_serde_sql_row_set_i64(row, k, kl,
                                         (cobol_serde_i64_t)v->int64_val);
      } else {
        rc = cobol_serde_sql_row_set_f64(row, k, kl, v->number_val);
      }
    }
  }
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, cobol_serde_sql_row_free(row));
  }
  *out_row = row;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_free(cobol_serde_sql_row_t *row) {
  size_t i;
  cobol_serde_error_t rc = csrd_row_check(row);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (row->slot != 0u) {
    rc = csrd_legacy_vacate_slot(COBOL_SERDE_HDL_SQL_ROW, row->slot);
  }
  for (i = 0u; i < row->n_cols; i++) {
    rc = cobol_serde_keep_err(rc, csrd_cell_cleanup(&row->cols[i]));
  }
  rc = cobol_serde_keep_err(rc, csrd_free(row->cols));
  row->magic = CSRD_FREED_MAGIC;
  return cobol_serde_keep_err(rc, csrd_free(row));
}

/**
 * @brief Clones a `cobol_serde_sql_row_t` deeply.
 *
 * @param[in] src Validated source SQL row.
 * @param[out] out_copy Receives newly allocated clone.
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_row_clone(
    const cobol_serde_sql_row_t *src, cobol_serde_sql_row_t **out_copy) {
  cobol_serde_sql_row_t *dst = NULL;
  size_t i;
  cobol_serde_error_t rc = cobol_serde_sql_row_new(&dst);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  for (i = 0u; i < src->n_cols && rc == COBOL_SERDE_OK; i++) {
    const csrd_sql_cell_t *c = &src->cols[i];
    cobol_serde_u32_t nl = (cobol_serde_u32_t)strlen(c->col_name);
    if (c->kind == COBOL_SERDE_SQL_VAL_NULL) {
      rc = cobol_serde_sql_row_set_null(dst, c->col_name, nl);
    } else if (c->kind == COBOL_SERDE_SQL_VAL_I64) {
      rc = cobol_serde_sql_row_set_i64(dst, c->col_name, nl, c->i64_val);
    } else if (c->kind == COBOL_SERDE_SQL_VAL_F64) {
      rc = cobol_serde_sql_row_set_f64(dst, c->col_name, nl, c->f64_val);
    } else if (c->kind == COBOL_SERDE_SQL_VAL_DECIMAL) {
      rc = cobol_serde_sql_row_set_decimal(dst, c->col_name, nl, &c->dec_val);
    } else if (c->kind == COBOL_SERDE_SQL_VAL_STR) {
      rc = cobol_serde_sql_row_set_str(dst, c->col_name, nl, c->bytes,
                                       c->byte_len, 0);
    } else {
      rc = cobol_serde_sql_row_set_blob(dst, c->col_name, nl,
                                        (const cobol_serde_u8_t *)c->bytes,
                                        c->byte_len);
    }
  }
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, cobol_serde_sql_row_free(dst));
  }
  *out_copy = dst;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rowset_new(cobol_serde_sql_rowset_t **out_rowset) {
  cobol_serde_sql_rowset_t *h = NULL;
  cobol_serde_error_t rc;
  if (!out_rowset) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_rowset = NULL;
  rc = csrd_calloc(1u, sizeof(*h), (void **)&h);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  h->magic = COBOL_SERDE_MAGIC_SQL_ROWSET;
  rc = csrd_next_generation(&h->generation);
  *out_rowset = h;
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rowset_count(const cobol_serde_sql_rowset_t *rowset,
                             cobol_serde_u32_t *out_count) {
  cobol_serde_error_t rc = csrd_rowset_check(rowset);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_count) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_count = (cobol_serde_u32_t)rowset->n_rows;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rowset_append(cobol_serde_sql_rowset_t *rowset,
                              const cobol_serde_sql_row_t *row) {
  cobol_serde_sql_row_t *cloned = NULL;
  cobol_serde_error_t rc = csrd_rowset_check(rowset);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_row_check(row);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (rowset->n_rows == rowset->cap_rows) {
    size_t ncap = (rowset->cap_rows == 0u) ? 8u : (rowset->cap_rows * 2u);
    cobol_serde_sql_row_t **grown = NULL;
    rc = csrd_realloc(rowset->rows, ncap * sizeof(*grown), (void **)&grown);
    if (rc != COBOL_SERDE_OK) {
      return rc;
    }
    rowset->rows = grown;
    rowset->cap_rows = ncap;
  }
  rc = csrd_row_clone(row, &cloned);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rowset->rows[rowset->n_rows++] = cloned;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rowset_at(const cobol_serde_sql_rowset_t *rowset,
                          cobol_serde_u32_t row_idx,
                          cobol_serde_sql_row_t **out_row) {
  cobol_serde_error_t rc = csrd_rowset_check(rowset);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_row) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_row = NULL;
  if ((size_t)row_idx >= rowset->n_rows) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  return csrd_row_clone(rowset->rows[row_idx], out_row);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rowset_to_json_val(const cobol_serde_sql_rowset_t *rowset,
                                   cobol_serde_val_t **out_arr_val) {
  cobol_serde_val_t *av = NULL;
  cobol_serde_arr_t *arr = NULL;
  size_t i;
  cobol_serde_error_t rc = csrd_rowset_check(rowset);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_arr_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_arr_val = NULL;
  rc = cobol_serde_val_new_array(&av);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_as_array(av, &arr);
  for (i = 0u; i < rowset->n_rows && rc == COBOL_SERDE_OK; i++) {
    cobol_serde_val_t *rv = NULL;
    rc = cobol_serde_sql_row_to_json_val(rowset->rows[i], &rv);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_arr_append_val(arr, rv);
      rc = cobol_serde_keep_err(rc, cobol_serde_val_free(rv));
    }
  }
  if (arr) {
    rc = cobol_serde_keep_err(rc, cobol_serde_arr_free(arr));
  }
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, cobol_serde_val_free(av));
  }
  *out_arr_val = av;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rowset_from_json_val(const cobol_serde_val_t *arr_val,
                                     cobol_serde_sql_rowset_t **out_rowset) {
  cobol_serde_sql_rowset_t *rs = NULL;
  cobol_serde_arr_t *arr = NULL;
  cobol_serde_u32_t n = 0u;
  cobol_serde_u32_t i;
  cobol_serde_error_t rc;
  if (!out_rowset) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_rowset = NULL;
  rc = cobol_serde_val_as_array(arr_val, &arr);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_sql_rowset_new(&rs);
  if (rc == COBOL_SERDE_OK) {
    rc = cobol_serde_arr_count(arr, &n);
  }
  for (i = 0u; i < n && rc == COBOL_SERDE_OK; i++) {
    cobol_serde_val_t *rv = NULL;
    cobol_serde_sql_row_t *row = NULL;
    rc = cobol_serde_arr_get_val(arr, i, &rv);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_row_from_json_val(rv, &row);
      rc = cobol_serde_keep_err(rc, cobol_serde_val_free(rv));
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rowset_append(rs, row);
      rc = cobol_serde_keep_err(rc, cobol_serde_sql_row_free(row));
    }
  }
  rc = cobol_serde_keep_err(rc, cobol_serde_arr_free(arr));
  if (rc != COBOL_SERDE_OK) {
    if (rs) {
      rc = cobol_serde_keep_err(rc, cobol_serde_sql_rowset_free(rs));
    }
    return rc;
  }
  *out_rowset = rs;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rowset_free(cobol_serde_sql_rowset_t *rowset) {
  size_t i;
  cobol_serde_error_t rc = csrd_rowset_check(rowset);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (rowset->slot != 0u) {
    rc = csrd_legacy_vacate_slot(COBOL_SERDE_HDL_SQL_ROWSET, rowset->slot);
  }
  for (i = 0u; i < rowset->n_rows; i++) {
    rc = cobol_serde_keep_err(rc, cobol_serde_sql_row_free(rowset->rows[i]));
  }
  rc = cobol_serde_keep_err(rc, csrd_free(rowset->rows));
  rowset->magic = CSRD_FREED_MAGIC;
  return cobol_serde_keep_err(rc, csrd_free(rowset));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_count(const cobol_serde_sql_params_t *params,
                             cobol_serde_u32_t *out_count) {
  cobol_serde_error_t rc = csrd_params_check(params);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_count) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_count = (cobol_serde_u32_t)params->n_items;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_get_type(const cobol_serde_sql_params_t *params,
                                cobol_serde_u32_t idx,
                                cobol_serde_sql_val_kind_t *out_kind) {
  cobol_serde_error_t rc = csrd_params_check(params);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_kind) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((size_t)idx >= params->n_items) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  *out_kind = params->items[idx].kind;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_get_is_null(const cobol_serde_sql_params_t *params,
                                   cobol_serde_u32_t idx,
                                   cobol_serde_i32_t *out_is_null) {
  cobol_serde_sql_val_kind_t k = COBOL_SERDE_SQL_VAL_NULL;
  cobol_serde_error_t rc = cobol_serde_sql_params_get_type(params, idx, &k);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_is_null) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_is_null = (k == COBOL_SERDE_SQL_VAL_NULL) ? 1 : 0;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_get_i64(const cobol_serde_sql_params_t *params,
                               cobol_serde_u32_t idx,
                               cobol_serde_i64_t *out_val) {
  cobol_serde_error_t rc = csrd_params_check(params);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((size_t)idx >= params->n_items) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  rc = csrd_cell_expect(&params->items[idx], COBOL_SERDE_SQL_VAL_I64);
  if (rc == COBOL_SERDE_OK) {
    *out_val = params->items[idx].i64_val;
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_get_f64(const cobol_serde_sql_params_t *params,
                               cobol_serde_u32_t idx, double *out_val) {
  cobol_serde_error_t rc = csrd_params_check(params);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((size_t)idx >= params->n_items) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  rc = csrd_cell_expect(&params->items[idx], COBOL_SERDE_SQL_VAL_F64);
  if (rc == COBOL_SERDE_OK) {
    *out_val = params->items[idx].f64_val;
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_get_decimal(const cobol_serde_sql_params_t *params,
                                   cobol_serde_u32_t idx,
                                   cobol_serde_decimal_t *out_dec) {
  cobol_serde_error_t rc = csrd_params_check(params);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_dec) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((size_t)idx >= params->n_items) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  rc = csrd_cell_expect(&params->items[idx], COBOL_SERDE_SQL_VAL_DECIMAL);
  if (rc == COBOL_SERDE_OK) {
    *out_dec = params->items[idx].dec_val;
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_get_str(const cobol_serde_sql_params_t *params,
                               cobol_serde_u32_t idx, char *out_buf,
                               cobol_serde_u32_t buf_cap,
                               cobol_serde_u32_t *out_len) {
  cobol_serde_error_t rc = csrd_params_check(params);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_len || (!out_buf && buf_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((size_t)idx >= params->n_items) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  rc = csrd_cell_expect(&params->items[idx], COBOL_SERDE_SQL_VAL_STR);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  return cobol_serde_bytes_to_picx(params->items[idx].bytes,
                                   params->items[idx].byte_len, out_buf,
                                   buf_cap, out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_get_blob(const cobol_serde_sql_params_t *params,
                                cobol_serde_u32_t idx,
                                cobol_serde_u8_t *out_blob,
                                cobol_serde_u32_t blob_cap,
                                cobol_serde_u32_t *out_len) {
  cobol_serde_u32_t blen;
  cobol_serde_error_t rc = csrd_params_check(params);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_len || (!out_blob && blob_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((size_t)idx >= params->n_items) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  rc = csrd_cell_expect(&params->items[idx], COBOL_SERDE_SQL_VAL_BLOB);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  blen = params->items[idx].byte_len;
  *out_len = blen;
  if (blen > 0u && out_blob && blob_cap > 0u) {
    memcpy(out_blob, params->items[idx].bytes,
           (size_t)((blen <= blob_cap) ? blen : blob_cap));
  }
  return (blen > blob_cap) ? COBOL_SERDE_ERR_TRUNCATION : COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_free(cobol_serde_sql_params_t *params) {
  size_t i;
  cobol_serde_error_t rc = csrd_params_check(params);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (params->slot != 0u) {
    rc = csrd_legacy_vacate_slot(COBOL_SERDE_HDL_SQL_PARAMS, params->slot);
  }
  for (i = 0u; i < params->n_items; i++) {
    rc = cobol_serde_keep_err(rc, csrd_cell_cleanup(&params->items[i]));
  }
  rc = cobol_serde_keep_err(rc, csrd_free(params->items));
  params->magic = CSRD_FREED_MAGIC;
  return cobol_serde_keep_err(rc, csrd_free(params));
}

/* ========================================================================= *
 * 1. Scalar <-> SQL Literal & Row Extraction                                *
 * ========================================================================= */

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_quote_ident(const char *ident_buf, cobol_serde_u32_t ident_len,
                            cobol_serde_sql_dialect_t dialect, char *out_sql,
                            cobol_serde_u32_t sql_cap,
                            cobol_serde_u32_t *out_len) {
  char *cid = NULL;
  csrd_sbuf_t sb = {NULL, 0u, 0u};
  char open_q = '"';
  char close_q = '"';
  size_t i;
  cobol_serde_error_t rc;

  if (!ident_buf || !out_len || (!out_sql && sql_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((int)dialect < (int)COBOL_SERDE_SQL_SQLITE ||
      (int)dialect > (int)COBOL_SERDE_SQL_ANSI) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  rc = cobol_serde_picx_to_cstr(ident_buf, ident_len, 1, &cid);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (cid[0] == '\0') {
    return cobol_serde_keep_err(COBOL_SERDE_ERR_INVALID_ARG, csrd_free(cid));
  }
  if (dialect == COBOL_SERDE_SQL_MYSQL) {
    open_q = '`';
    close_q = '`';
  } else if (dialect == COBOL_SERDE_SQL_ODBC) {
    open_q = '[';
    close_q = ']';
  }
  rc = csrd_sb_add(&sb, &open_q, 1u);
  for (i = 0u; cid[i] != '\0' && rc == COBOL_SERDE_OK; i++) {
    if (cid[i] == close_q) {
      rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, &close_q, 1u));
    }
    rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, &cid[i], 1u));
  }
  rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, &close_q, 1u));
  rc = cobol_serde_keep_err(rc, csrd_free(cid));
  return csrd_sb_finish(&sb, rc, out_sql, sql_cap, out_len);
}

/**
 * @brief Unpacks a COBOL wire scalar into a `csrd_sql_cell_t`.
 *
 * @param[in] kind Scalar wire kind.
 * @param[in] bytes Raw bytes.
 * @param[in] byte_len Byte length.
 * @param[in] digits Total numeric digits.
 * @param[in] scale Fractional scale.
 * @param[in] is_signed Signed flag.
 * @param[in] sign_mode Zoned sign mode.
 * @param[in] is_null Non-zero if SQL NULL.
 * @param[in] wo Optional wire options.
 * @param[out] out_cell Populated cell (caller cleans up via
 * `csrd_cell_cleanup`).
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_scalar_to_cell(
    cobol_serde_scalar_kind_t kind, const cobol_serde_u8_t *bytes,
    cobol_serde_u32_t byte_len, cobol_serde_u32_t digits,
    cobol_serde_u32_t scale, cobol_serde_i32_t is_signed,
    cobol_serde_i32_t sign_mode, cobol_serde_i32_t is_null,
    const cobol_serde_wire_opts_t *wo, csrd_sql_cell_t *out_cell) {
  JSON_Value *jv = NULL;
  cobol_serde_error_t rc;
  memset(out_cell, 0, sizeof(*out_cell));
  if (is_null) {
    out_cell->kind = COBOL_SERDE_SQL_VAL_NULL;
    return COBOL_SERDE_OK;
  }
  if (!bytes && byte_len > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (kind == COBOL_SERDE_SCALAR_BLOB) {
    out_cell->kind = COBOL_SERDE_SQL_VAL_BLOB;
    out_cell->byte_len = byte_len;
    return csrd_strndup((const char *)bytes, (size_t)byte_len,
                        &out_cell->bytes);
  }
  rc = csrd_wire_scalar_to_jval(kind, bytes, byte_len, digits, scale, is_signed,
                                sign_mode, wo, &jv);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (jv->type == JSONString) {
    out_cell->kind = COBOL_SERDE_SQL_VAL_STR;
    out_cell->byte_len = (cobol_serde_u32_t)jv->string_len;
    rc = csrd_strndup(jv->string_val, jv->string_len, &out_cell->bytes);
  } else if (jv->type == JSONBoolean) {
    out_cell->kind = COBOL_SERDE_SQL_VAL_I64;
    out_cell->i64_val = jv->boolean_val ? 1 : 0;
  } else if (kind == COBOL_SERDE_SCALAR_F64) {
    out_cell->kind = COBOL_SERDE_SQL_VAL_F64;
    out_cell->f64_val = jv->number_val;
  } else if (scale > 0u || kind == COBOL_SERDE_SCALAR_COMP3 ||
             kind == COBOL_SERDE_SCALAR_ZONED) {
    out_cell->kind = COBOL_SERDE_SQL_VAL_DECIMAL;
    rc = cobol_serde_decimal_from_str(
        jv->raw_num_str, (cobol_serde_u32_t)strlen(jv->raw_num_str),
        &out_cell->dec_val);
  } else {
    int64_t iv = 0;
    rc = cobol_serde_error_from_cdd(cdd_json_value_get_int64(jv, &iv));
    out_cell->kind = COBOL_SERDE_SQL_VAL_I64;
    out_cell->i64_val = (cobol_serde_i64_t)iv;
  }
  return cobol_serde_keep_err(
      rc, cobol_serde_error_from_cdd(cdd_json_value_free(jv)));
}

/**
 * @brief Appends a SQL literal or bind placeholder for `cell` onto `sb`.
 *
 * @param[in] cell Typed SQL cell.
 * @param[in] orig_kind Original COBOL scalar kind (for `BOOL`/`NATIONAL`
 * formatting).
 * @param[in] dialect Target SQL dialect.
 * @param[in] param_mode `INLINE` or placeholder mode (`?`, `$N`, `:N`).
 * @param[in,out] param_seq 1-based parameter counter.
 * @param[in,out] params Optional bind-parameter accumulator.
 * @param[in,out] sb Dynamic SQL text buffer.
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_emit_sql_val(
    const csrd_sql_cell_t *cell, cobol_serde_scalar_kind_t orig_kind,
    cobol_serde_sql_dialect_t dialect, cobol_serde_sql_param_mode_t param_mode,
    cobol_serde_u32_t *param_seq, cobol_serde_sql_params_t *params,
    csrd_sbuf_t *sb) {
  static const char k_hex[] = "0123456789ABCDEF";
  cobol_serde_error_t rc = COBOL_SERDE_OK;

  if (param_mode != COBOL_SERDE_SQL_PARAM_INLINE) {
    if (param_mode != COBOL_SERDE_SQL_PARAM_QMARK &&
        param_mode != COBOL_SERDE_SQL_PARAM_DOLLAR &&
        param_mode != COBOL_SERDE_SQL_PARAM_COLON) {
      return COBOL_SERDE_ERR_INVALID_ARG;
    }
    (*param_seq)++;
    if (params) {
      rc = csrd_params_push_cell(params, cell);
    }
    if (param_mode == COBOL_SERDE_SQL_PARAM_QMARK) {
      return cobol_serde_keep_err(rc, csrd_sb_puts(sb, "?"));
    }
    rc = cobol_serde_keep_err(
        rc, csrd_sb_puts(
                sb, (param_mode == COBOL_SERDE_SQL_PARAM_DOLLAR) ? "$" : ":"));
    return cobol_serde_keep_err(
        rc, csrd_sb_put_ul(sb, (unsigned long)(*param_seq)));
  }

  if (cell->kind == COBOL_SERDE_SQL_VAL_NULL) {
    return csrd_sb_puts(sb, "NULL");
  }
  if (orig_kind == COBOL_SERDE_SCALAR_BOOL) {
    if (dialect == COBOL_SERDE_SQL_POSTGRES ||
        dialect == COBOL_SERDE_SQL_MYSQL || dialect == COBOL_SERDE_SQL_ANSI) {
      return csrd_sb_puts(sb, cell->i64_val ? "TRUE" : "FALSE");
    }
    return csrd_sb_puts(sb, cell->i64_val ? "1" : "0");
  }
  if (cell->kind == COBOL_SERDE_SQL_VAL_I64) {
    cobol_serde_decimal_t dtmp;
    char ibuf[48];
    cobol_serde_u32_t ilen = 0u;
    cobol_serde_error_t drc =
        cobol_serde_decimal_from_i64(cell->i64_val, 0u, &dtmp);
    drc = cobol_serde_keep_err(
        drc, cobol_serde_decimal_to_str(&dtmp, ibuf, 47u, &ilen));
    return cobol_serde_keep_err(drc, csrd_sb_add(sb, ibuf, (size_t)ilen));
  }
  if (cell->kind == COBOL_SERDE_SQL_VAL_F64) {
    JSON_Value jv_num;
    char *fstr = NULL;
    memset(&jv_num, 0, sizeof(jv_num));
    jv_num.type = JSONNumber;
    jv_num.number_val = cell->f64_val;
    rc = cobol_serde_error_from_cdd(
        cdd_json_serialize_to_string(&jv_num, &fstr));
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_sb_puts(sb, fstr);
      rc = cobol_serde_keep_err(rc, csrd_free(fstr));
    }
    return rc;
  }
  if (cell->kind == COBOL_SERDE_SQL_VAL_DECIMAL) {
    char dbuf[48];
    cobol_serde_u32_t dl = 0u;
    rc = cobol_serde_decimal_to_str(&cell->dec_val, dbuf, 47u, &dl);
    return cobol_serde_keep_err(rc, csrd_sb_add(sb, dbuf, (size_t)dl));
  }
  if (cell->kind == COBOL_SERDE_SQL_VAL_BLOB) {
    cobol_serde_u32_t i;
    if (dialect == COBOL_SERDE_SQL_POSTGRES) {
      rc = csrd_sb_puts(sb, "'\\x");
    } else if (dialect == COBOL_SERDE_SQL_DB2) {
      rc = csrd_sb_puts(sb, "BX'");
    } else if (dialect == COBOL_SERDE_SQL_ODBC) {
      rc = csrd_sb_puts(sb, "0x");
    } else {
      rc = csrd_sb_puts(sb, "X'");
    }
    for (i = 0u; i < cell->byte_len && rc == COBOL_SERDE_OK; i++) {
      unsigned char b = (unsigned char)cell->bytes[i];
      char pair[2];
      pair[0] = k_hex[b >> 4];
      pair[1] = k_hex[b & 0x0Fu];
      rc = csrd_sb_add(sb, pair, 2u);
    }
    if (dialect != COBOL_SERDE_SQL_ODBC) {
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(sb, "'"));
    }
    return rc;
  }

  /* SQL_VAL_STR: single-quote escaping with optional N'...' for NATIONAL */
  if (orig_kind == COBOL_SERDE_SCALAR_NATIONAL &&
      (dialect == COBOL_SERDE_SQL_DB2 || dialect == COBOL_SERDE_SQL_ODBC ||
       dialect == COBOL_SERDE_SQL_ANSI)) {
    rc = csrd_sb_puts(sb, "N'");
  } else {
    rc = csrd_sb_puts(sb, "'");
  }
  {
    cobol_serde_u32_t i;
    for (i = 0u; i < cell->byte_len && rc == COBOL_SERDE_OK; i++) {
      char ch = cell->bytes[i];
      if (ch == '\'') {
        rc = csrd_sb_puts(sb, "''");
      } else {
        rc = csrd_sb_add(sb, &ch, 1u);
      }
    }
  }
  return cobol_serde_keep_err(rc, csrd_sb_puts(sb, "'"));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_scalar_to_literal(
    cobol_serde_scalar_kind_t scalar_kind, const cobol_serde_u8_t *bytes,
    cobol_serde_u32_t byte_len, cobol_serde_u32_t digits,
    cobol_serde_u32_t scale, cobol_serde_i32_t is_signed,
    cobol_serde_i32_t is_null, cobol_serde_sql_dialect_t dialect,
    const cobol_serde_wire_opts_t *wire_opts, char *out_sql,
    cobol_serde_u32_t sql_cap, cobol_serde_u32_t *out_len) {
  csrd_sql_cell_t cell;
  csrd_sbuf_t sb = {NULL, 0u, 0u};
  cobol_serde_u32_t seq = 0u;
  cobol_serde_error_t rc;

  if (!out_len || (!out_sql && sql_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((int)dialect < (int)COBOL_SERDE_SQL_SQLITE ||
      (int)dialect > (int)COBOL_SERDE_SQL_ANSI) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  rc = csrd_scalar_to_cell(scalar_kind, bytes, byte_len, digits, scale,
                           is_signed, 0, is_null, wire_opts, &cell);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_emit_sql_val(&cell, scalar_kind, dialect,
                         COBOL_SERDE_SQL_PARAM_INLINE, &seq, NULL, &sb);
  rc = cobol_serde_keep_err(rc, csrd_cell_cleanup(&cell));
  return csrd_sb_finish(&sb, rc, out_sql, sql_cap, out_len);
}

/**
 * @brief Checks if `s[0..len)` is a SQL hex BLOB literal (`X`, `BX`,
 * PostgreSQL bytea hex, or `0x` prefix) and extracts its hex digit slice
 * `[out_hs..out_he)`.
 *
 * @param[in] s Trimmed SQL literal slice.
 * @param[in] len Byte length of `s`.
 * @param[out] out_hs Start offset of hex digits within `s`.
 * @param[out] out_he End offset of hex digits within `s`.
 * @return `COBOL_SERDE_OK` if matched, else `COBOL_SERDE_ERR_NOT_FOUND`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_hex_lit_bounds(const char *s, size_t len, size_t *out_hs, size_t *out_he) {
  if (len >= 2u && s[0] == '0' && (((unsigned char)s[1] | 0x20u) == 'x')) {
    *out_hs = 2u;
    *out_he = len;
    return COBOL_SERDE_OK;
  }
  if (len < 3u || s[len - 1u] != '\'') {
    return COBOL_SERDE_ERR_NOT_FOUND;
  }
  if ((((unsigned char)s[0] | 0x20u) == 'x') && s[1] == '\'') {
    *out_hs = 2u;
    *out_he = len - 1u;
    return COBOL_SERDE_OK;
  }
  if (len >= 4u && csrd_kw_match(s, 2u, "bx") == COBOL_SERDE_OK &&
      s[2] == '\'') {
    *out_hs = 3u;
    *out_he = len - 1u;
    return COBOL_SERDE_OK;
  }
  if (len >= 4u && s[0] == '\'' && s[1] == '\\' &&
      (((unsigned char)s[2] | 0x20u) == 'x')) {
    *out_hs = 3u;
    *out_he = len - 1u;
    return COBOL_SERDE_OK;
  }
  return COBOL_SERDE_ERR_NOT_FOUND;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_scalar_from_literal(
    const char *sql_lit, cobol_serde_u32_t lit_len,
    cobol_serde_scalar_kind_t scalar_kind, cobol_serde_u32_t digits,
    cobol_serde_u32_t scale, cobol_serde_i32_t is_signed,
    const cobol_serde_wire_opts_t *wire_opts, cobol_serde_u8_t *out_bytes,
    cobol_serde_u32_t byte_cap, cobol_serde_i32_t *out_is_null) {
  size_t s = 0u;
  size_t e = (size_t)lit_len;
  size_t hs = 0u;
  size_t he = 0u;
  JSON_Value *jv = NULL;
  cobol_serde_error_t rc = COBOL_SERDE_OK;

  if (!sql_lit || !out_bytes) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (out_is_null) {
    *out_is_null = 0;
  }
  while (s < e && memchr(" \t", (unsigned char)sql_lit[s], 2u) != NULL) {
    s++;
  }
  while (e > s && memchr(" \t\0", (unsigned char)sql_lit[e - 1u], 3u) != NULL) {
    e--;
  }
  if (s >= e) {
    return COBOL_SERDE_ERR_SQL_SYNTAX;
  }

  /* NULL */
  if (csrd_kw_match(sql_lit + s, e - s, "null") == COBOL_SERDE_OK) {
    if (!out_is_null) {
      return COBOL_SERDE_ERR_NULL_VALUE;
    }
    *out_is_null = 1;
    memset(out_bytes, 0, (size_t)byte_cap);
    return COBOL_SERDE_OK;
  }

  /* Hex BLOB literals: X'...', BX'...', '\x...', 0x... */
  if (csrd_hex_lit_bounds(sql_lit + s, e - s, &hs, &he) == COBOL_SERDE_OK) {
    if (((he - hs) & 1u) != 0u) {
      return COBOL_SERDE_ERR_SQL_SYNTAX;
    }
    rc = cobol_serde_error_from_cdd(
        cdd_json_value_init_string_with_len(sql_lit + s + hs, he - hs, &jv));
  } else if ((((unsigned char)sql_lit[s] | 0x20u) == 'n') && s + 1u < e &&
             sql_lit[s + 1u] == '\'') {
    s++;
  }

  if (rc == COBOL_SERDE_OK && !jv) {
    if (sql_lit[s] == '\'') {
      char *unesc = NULL;
      size_t k = s + 1u;
      size_t w = 0u;
      if (e - s < 2u || sql_lit[e - 1u] != '\'') {
        return COBOL_SERDE_ERR_SQL_SYNTAX;
      }
      rc = csrd_malloc(e - s, (void **)&unesc);
      if (rc != COBOL_SERDE_OK) {
        return rc;
      }
      while (k < e - 1u) {
        if (sql_lit[k] == '\'') {
          if (k + 1u >= e - 1u || sql_lit[k + 1u] != '\'') {
            return cobol_serde_keep_err(COBOL_SERDE_ERR_SQL_SYNTAX,
                                        csrd_free(unesc));
          }
          unesc[w++] = '\'';
          k += 2u;
        } else {
          unesc[w++] = sql_lit[k++];
        }
      }
      rc = cobol_serde_error_from_cdd(
          cdd_json_value_init_string_with_len(unesc, w, &jv));
      rc = cobol_serde_keep_err(rc, csrd_free(unesc));
    } else if (csrd_kw_match(sql_lit + s, e - s, "true") == COBOL_SERDE_OK) {
      rc = cobol_serde_error_from_cdd(cdd_json_value_init_boolean(1, &jv));
    } else if (csrd_kw_match(sql_lit + s, e - s, "false") == COBOL_SERDE_OK) {
      rc = cobol_serde_error_from_cdd(cdd_json_value_init_boolean(0, &jv));
    } else {
      char *ntxt = NULL;
      rc = csrd_strndup(sql_lit + s, e - s, &ntxt);
      if (rc == COBOL_SERDE_OK) {
        cdd_c_error_t crc = cdd_json_parse_string(ntxt, &jv);
        if (crc == CDD_C_ERROR_MEMORY) {
          rc = COBOL_SERDE_ERR_MEMORY;
        } else if (crc != CDD_C_SUCCESS || jv->type != JSONNumber) {
          rc = COBOL_SERDE_ERR_SQL_SYNTAX;
        }
        rc = cobol_serde_keep_err(rc, csrd_free(ntxt));
      }
    }
  }

  if (rc == COBOL_SERDE_OK) {
    if (scalar_kind == COBOL_SERDE_SCALAR_BOOL && jv->type == JSONNumber) {
      int bf = (jv->number_val != 0.0) ? 1 : 0;
      JSON_Value *bjv = NULL;
      rc = cobol_serde_keep_err(
          cobol_serde_error_from_cdd(cdd_json_value_free(jv)),
          cobol_serde_error_from_cdd(cdd_json_value_init_boolean(bf, &bjv)));
      jv = bjv;
    }
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_wire_scalar_from_jval(jv, scalar_kind, digits, scale, is_signed,
                                      0, wire_opts, out_bytes, byte_cap);
    }
  }
  if (jv) {
    rc = cobol_serde_keep_err(
        rc, cobol_serde_error_from_cdd(cdd_json_value_free(jv)));
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_scalar_from_row(
    const cobol_serde_sql_row_t *row_hdl, cobol_serde_u32_t col_idx,
    cobol_serde_scalar_kind_t scalar_kind, cobol_serde_u32_t digits,
    cobol_serde_u32_t scale, cobol_serde_i32_t is_signed,
    const cobol_serde_wire_opts_t *wire_opts, cobol_serde_u8_t *out_bytes,
    cobol_serde_u32_t byte_cap, cobol_serde_i32_t *out_is_null) {
  const csrd_sql_cell_t *c;
  JSON_Value *jv = NULL;
  cobol_serde_error_t rc = csrd_row_check(row_hdl);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_bytes) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((size_t)col_idx >= row_hdl->n_cols) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  if (out_is_null) {
    *out_is_null = 0;
  }
  c = &row_hdl->cols[col_idx];
  if (c->kind == COBOL_SERDE_SQL_VAL_NULL) {
    if (!out_is_null) {
      return COBOL_SERDE_ERR_NULL_VALUE;
    }
    *out_is_null = 1;
    memset(out_bytes, 0, (size_t)byte_cap);
    return COBOL_SERDE_OK;
  }
  if (c->kind == COBOL_SERDE_SQL_VAL_BLOB &&
      scalar_kind == COBOL_SERDE_SCALAR_BLOB) {
    if (c->byte_len > byte_cap) {
      return COBOL_SERDE_ERR_TRUNCATION;
    }
    memset(out_bytes, 0, (size_t)byte_cap);
    if (c->byte_len > 0u) {
      memcpy(out_bytes, c->bytes, (size_t)c->byte_len);
    }
    return COBOL_SERDE_OK;
  }
  if (c->kind == COBOL_SERDE_SQL_VAL_I64) {
    if (scalar_kind == COBOL_SERDE_SCALAR_BOOL) {
      rc = cobol_serde_error_from_cdd(
          cdd_json_value_init_boolean(c->i64_val ? 1 : 0, &jv));
    } else {
      rc = cobol_serde_error_from_cdd(
          cdd_json_value_init_int64((int64_t)c->i64_val, &jv));
    }
  } else if (c->kind == COBOL_SERDE_SQL_VAL_F64) {
    rc =
        cobol_serde_error_from_cdd(cdd_json_value_init_number(c->f64_val, &jv));
  } else if (c->kind == COBOL_SERDE_SQL_VAL_DECIMAL) {
    char dtxt[48];
    cobol_serde_u32_t dl = 0u;
    rc = cobol_serde_decimal_to_str(&c->dec_val, dtxt, 47u, &dl);
    if (rc == COBOL_SERDE_OK) {
      dtxt[dl] = '\0';
      rc = cobol_serde_error_from_cdd(cdd_json_parse_string(dtxt, &jv));
    }
  } else if (c->kind == COBOL_SERDE_SQL_VAL_STR) {
    rc = cobol_serde_error_from_cdd(cdd_json_value_init_string_with_len(
        c->bytes, (size_t)c->byte_len, &jv));
  } else {
    return COBOL_SERDE_ERR_TYPE_MISMATCH;
  }
  if (rc == COBOL_SERDE_OK) {
    rc = csrd_wire_scalar_from_jval(jv, scalar_kind, digits, scale, is_signed,
                                    0, wire_opts, out_bytes, byte_cap);
  }
  if (jv) {
    rc = cobol_serde_keep_err(
        rc, cobol_serde_error_from_cdd(cdd_json_value_free(jv)));
  }
  return rc;
}

/* ========================================================================= *
 * 2. Array of Scalar <-> SQL (IN list, ARRAY[...], Rowset Column)           *
 * ========================================================================= */

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_scalar_arr_to_in_list(
    cobol_serde_scalar_kind_t scalar_kind, const cobol_serde_u8_t *elem_array,
    cobol_serde_u32_t elem_stride, cobol_serde_u32_t elem_count,
    cobol_serde_u32_t digits, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, cobol_serde_sql_dialect_t dialect,
    const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_sql_param_mode_t param_mode, char *out_sql,
    cobol_serde_u32_t sql_cap, cobol_serde_u32_t *out_len,
    cobol_serde_sql_params_t **out_params) {
  csrd_sbuf_t sb = {NULL, 0u, 0u};
  cobol_serde_sql_params_t *pm = NULL;
  cobol_serde_u32_t seq = 0u;
  cobol_serde_u32_t i;
  cobol_serde_error_t rc = COBOL_SERDE_OK;

  if (!elem_array || !out_len || (!out_sql && sql_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (elem_count == 0u || elem_stride == 0u) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  if (out_params) {
    *out_params = NULL;
    if (param_mode != COBOL_SERDE_SQL_PARAM_INLINE) {
      rc = csrd_sql_params_new(&pm);
      if (rc != COBOL_SERDE_OK) {
        return rc;
      }
    }
  }

  rc = csrd_sb_puts(&sb, "(");
  for (i = 0u; i < elem_count && rc == COBOL_SERDE_OK; i++) {
    csrd_sql_cell_t cell;
    if (i > 0u) {
      rc = csrd_sb_puts(&sb, ", ");
    }
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_scalar_to_cell(scalar_kind, elem_array + i * elem_stride,
                               elem_stride, digits, scale, is_signed, 0, 0,
                               wire_opts, &cell);
      if (rc == COBOL_SERDE_OK) {
        rc = csrd_emit_sql_val(&cell, scalar_kind, dialect, param_mode, &seq,
                               pm, &sb);
        rc = cobol_serde_keep_err(rc, csrd_cell_cleanup(&cell));
      }
    }
  }
  rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ")"));
  if (rc != COBOL_SERDE_OK && pm) {
    rc = cobol_serde_keep_err(rc, cobol_serde_sql_params_free(pm));
    pm = NULL;
  }
  if (out_params) {
    *out_params = pm;
  }
  return csrd_sb_finish(&sb, rc, out_sql, sql_cap, out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_scalar_arr_to_pg_array(
    cobol_serde_scalar_kind_t scalar_kind, const cobol_serde_u8_t *elem_array,
    cobol_serde_u32_t elem_stride, cobol_serde_u32_t elem_count,
    cobol_serde_u32_t digits, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, cobol_serde_i32_t brace_style,
    const cobol_serde_wire_opts_t *wire_opts, char *out_sql,
    cobol_serde_u32_t sql_cap, cobol_serde_u32_t *out_len) {
  csrd_sbuf_t sb = {NULL, 0u, 0u};
  cobol_serde_u32_t seq = 0u;
  cobol_serde_u32_t i;
  cobol_serde_error_t rc;

  if (!out_len || (!out_sql && sql_cap > 0u) ||
      (!elem_array && elem_count > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (elem_stride == 0u && elem_count > 0u) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  rc = csrd_sb_puts(&sb, brace_style ? "'{" : "ARRAY[");
  for (i = 0u; i < elem_count && rc == COBOL_SERDE_OK; i++) {
    csrd_sql_cell_t cell;
    if (i > 0u) {
      rc = csrd_sb_puts(&sb, brace_style ? "," : ", ");
    }
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_scalar_to_cell(scalar_kind, elem_array + i * elem_stride,
                               elem_stride, digits, scale, is_signed, 0, 0,
                               wire_opts, &cell);
      if (rc == COBOL_SERDE_OK) {
        if (brace_style && cell.kind == COBOL_SERDE_SQL_VAL_STR) {
          cobol_serde_u32_t k;
          rc = csrd_sb_puts(&sb, "\"");
          for (k = 0u; k < cell.byte_len && rc == COBOL_SERDE_OK; k++) {
            char ch = cell.bytes[k];
            if (ch == '"' || ch == '\\') {
              rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "\\"));
            }
            rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, &ch, 1u));
          }
          rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "\""));
        } else {
          rc = csrd_emit_sql_val(&cell, scalar_kind, COBOL_SERDE_SQL_POSTGRES,
                                 COBOL_SERDE_SQL_PARAM_INLINE, &seq, NULL, &sb);
        }
        rc = cobol_serde_keep_err(rc, csrd_cell_cleanup(&cell));
      }
    }
  }
  rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, brace_style ? "}'" : "]"));
  return csrd_sb_finish(&sb, rc, out_sql, sql_cap, out_len);
}

/**
 * @brief Splits comma-separated SQL literal items inside `s[start..end)`.
 *
 * @param[in] s Input SQL substring.
 * @param[in] start Start offset.
 * @param[in] end End offset.
 * @param[out] out_items Receives array of item strings.
 * @param[out] out_n Receives item count.
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_split_sql_list(
    const char *s, size_t start, size_t end, char ***out_items, size_t *out_n) {
  char **items = NULL;
  size_t n = 0u;
  size_t p = start;
  cobol_serde_error_t rc = COBOL_SERDE_OK;
  *out_items = NULL;
  *out_n = 0u;

  while (p < end && memchr(" \t", (unsigned char)s[p], 2u) != NULL) {
    p++;
  }
  if (p >= end) {
    return COBOL_SERDE_OK;
  }
  while (p < end && rc == COBOL_SERDE_OK) {
    size_t tok_s = p;
    int in_sq = 0;
    int in_dq = 0;
    char **grown = NULL;
    char *item = NULL;
    while (p < end) {
      char c = s[p];
      if (in_sq) {
        if (c == '\'' && p + 1u < end && s[p + 1u] == '\'') {
          p += 2u;
          continue;
        }
        if (c == '\'') {
          in_sq = 0;
        }
      } else if (in_dq) {
        if (c == '\\' && p + 1u < end) {
          p += 2u;
          continue;
        }
        if (c == '"') {
          in_dq = 0;
        }
      } else {
        if (c == '\'') {
          in_sq = 1;
        } else if (c == '"') {
          in_dq = 1;
        } else if (c == ',') {
          break;
        }
      }
      p++;
    }
    if (in_sq || in_dq) {
      rc = COBOL_SERDE_ERR_SQL_SYNTAX;
      break;
    }
    rc = csrd_strndup(s + tok_s, p - tok_s, &item);
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_realloc(items, (n + 1u) * sizeof(char *), (void **)&grown);
      if (rc == COBOL_SERDE_OK) {
        items = grown;
        items[n++] = item;
      } else {
        rc = cobol_serde_keep_err(rc, csrd_free(item));
      }
    }
    if (p < end) {
      p++;
    }
  }
  if (rc != COBOL_SERDE_OK) {
    size_t k;
    for (k = 0u; k < n; k++) {
      rc = cobol_serde_keep_err(rc, csrd_free(items[k]));
    }
    return cobol_serde_keep_err(rc, csrd_free(items));
  }
  *out_items = items;
  *out_n = n;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_scalar_arr_from_pg_array(
    const char *sql_arr, cobol_serde_u32_t sql_len,
    cobol_serde_scalar_kind_t scalar_kind, cobol_serde_u32_t elem_stride,
    cobol_serde_u32_t digits, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_u8_t *out_elem_array, cobol_serde_u32_t max_elems,
    cobol_serde_u32_t *out_count) {
  size_t s = 0u;
  size_t e = (size_t)sql_len;
  int braced = 0;
  char **items = NULL;
  size_t n = 0u;
  size_t i;
  cobol_serde_error_t rc;

  if (!sql_arr || !out_count || (!out_elem_array && max_elems > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (elem_stride == 0u) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  while (s < e && memchr(" \t", (unsigned char)sql_arr[s], 2u) != NULL) {
    s++;
  }
  while (e > s && memchr(" \t\0", (unsigned char)sql_arr[e - 1u], 3u) != NULL) {
    e--;
  }
  if (e - s >= 7u &&
      csrd_kw_match(sql_arr + s, 5u, "array") == COBOL_SERDE_OK &&
      sql_arr[s + 5u] == '[' && sql_arr[e - 1u] == ']') {
    s += 6u;
    e -= 1u;
  } else {
    if (e - s >= 4u && sql_arr[s] == '\'' && sql_arr[e - 1u] == '\'') {
      s++;
      e--;
    }
    if (e - s >= 2u && sql_arr[s] == '{' && sql_arr[e - 1u] == '}') {
      braced = 1;
      s++;
      e--;
    } else {
      return COBOL_SERDE_ERR_SQL_SYNTAX;
    }
  }

  rc = csrd_split_sql_list(sql_arr, s, e, &items, &n);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  *out_count = (cobol_serde_u32_t)n;
  for (i = 0u; i < n && i < (size_t)max_elems && rc == COBOL_SERDE_OK; i++) {
    const char *it = items[i];
    size_t il = strlen(it);
    while (il > 0u && memchr(" \t", (unsigned char)*it, 2u) != NULL) {
      it++;
      il--;
    }
    while (il > 0u && memchr(" \t", (unsigned char)it[il - 1u], 2u) != NULL) {
      il--;
    }
    if (braced && scalar_kind == COBOL_SERDE_SCALAR_STR) {
      if (it[0] == '"' && it[il - 1u] == '"') {
        char *unesc = NULL;
        size_t k = 1u;
        size_t w = 0u;
        rc = csrd_malloc(il, (void **)&unesc);
        if (rc == COBOL_SERDE_OK) {
          JSON_Value *jv = NULL;
          while (k + 1u < il) {
            if (it[k] == '\\') {
              k++;
            }
            unesc[w++] = it[k++];
          }
          rc = cobol_serde_error_from_cdd(
              cdd_json_value_init_string_with_len(unesc, w, &jv));
          rc = cobol_serde_keep_err(rc, csrd_free(unesc));
          if (rc == COBOL_SERDE_OK) {
            rc = csrd_wire_scalar_from_jval(
                jv, scalar_kind, digits, scale, is_signed, 0, wire_opts,
                out_elem_array + (cobol_serde_u32_t)i * elem_stride,
                elem_stride);
            rc = cobol_serde_keep_err(
                rc, cobol_serde_error_from_cdd(cdd_json_value_free(jv)));
          }
        }
      } else if (csrd_kw_match(it, il, "null") == COBOL_SERDE_OK) {
        rc = COBOL_SERDE_ERR_NULL_VALUE;
      } else {
        JSON_Value *jv = NULL;
        rc = cobol_serde_error_from_cdd(
            cdd_json_value_init_string_with_len(it, il, &jv));
        if (rc == COBOL_SERDE_OK) {
          rc = csrd_wire_scalar_from_jval(
              jv, scalar_kind, digits, scale, is_signed, 0, wire_opts,
              out_elem_array + (cobol_serde_u32_t)i * elem_stride, elem_stride);
          rc = cobol_serde_keep_err(
              rc, cobol_serde_error_from_cdd(cdd_json_value_free(jv)));
        }
      }
    } else {
      rc = cobol_serde_sql_scalar_from_literal(
          it, (cobol_serde_u32_t)il, scalar_kind, digits, scale, is_signed,
          wire_opts, out_elem_array + (cobol_serde_u32_t)i * elem_stride,
          elem_stride, NULL);
    }
  }
  if (rc == COBOL_SERDE_OK && n > (size_t)max_elems) {
    rc = COBOL_SERDE_ERR_TRUNCATION;
  }
  for (i = 0u; i < n; i++) {
    rc = cobol_serde_keep_err(rc, csrd_free(items[i]));
  }
  return cobol_serde_keep_err(rc, csrd_free(items));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_scalar_arr_from_rowset(
    const cobol_serde_sql_rowset_t *rowset_hdl, cobol_serde_u32_t col_idx,
    cobol_serde_scalar_kind_t scalar_kind, cobol_serde_u32_t elem_stride,
    cobol_serde_u32_t digits, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_u8_t *out_elem_array, cobol_serde_u32_t max_elems,
    cobol_serde_u32_t *out_count) {
  size_t r;
  cobol_serde_error_t rc = csrd_rowset_check(rowset_hdl);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_count || (!out_elem_array && max_elems > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (elem_stride == 0u) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  *out_count = (cobol_serde_u32_t)rowset_hdl->n_rows;
  for (r = 0u;
       r < rowset_hdl->n_rows && r < (size_t)max_elems && rc == COBOL_SERDE_OK;
       r++) {
    rc = cobol_serde_sql_scalar_from_row(
        rowset_hdl->rows[r], col_idx, scalar_kind, digits, scale, is_signed,
        wire_opts, out_elem_array + (cobol_serde_u32_t)r * elem_stride,
        elem_stride, NULL);
  }
  if (rc == COBOL_SERDE_OK && rowset_hdl->n_rows > (size_t)max_elems) {
    rc = COBOL_SERDE_ERR_TRUNCATION;
  }
  return rc;
}

/* ========================================================================= *
 * 3 & 4. Record & Record[] <-> SQL DDL, INSERT, UPSERT, UPDATE, Row/Rowset  *
 * ========================================================================= */

/**
 * @brief Resolves effective quoted table name for `type_hdl`.
 *
 * @param[in] th Type handle.
 * @param[in] table_name Optional table name override.
 * @param[in] tlen Byte length of `table_name`.
 * @param[in] dialect Target SQL dialect.
 * @param[out] qbuf Destination buffer (`>= 128` bytes).
 * @param[out] out_qlen Quoted length.
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_resolve_qtable(const cobol_serde_type_t *th, const char *table_name,
                    cobol_serde_u32_t tlen, cobol_serde_sql_dialect_t dialect,
                    char qbuf[128], cobol_serde_u32_t *out_qlen) {
  char snk[128];
  cobol_serde_u32_t sl = 0u;
  cobol_serde_error_t rc;
  if (table_name && tlen > 0u) {
    return cobol_serde_sql_quote_ident(table_name, tlen, dialect, qbuf, 128u,
                                       out_qlen);
  }
  if (th->dclgen_table) {
    return cobol_serde_sql_quote_ident(
        th->dclgen_table, (cobol_serde_u32_t)strlen(th->dclgen_table), dialect,
        qbuf, 128u, out_qlen);
  }
  rc = cobol_serde_convert_case(th->name, (cobol_serde_u32_t)strlen(th->name),
                                COBOL_SERDE_CASE_SNAKE, snk, 128u, &sl);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  return cobol_serde_sql_quote_ident(snk, sl, dialect, qbuf, 128u, out_qlen);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_type_to_ddl(const cobol_serde_type_t *type_hdl,
                            const char *table_name, cobol_serde_u32_t tlen,
                            cobol_serde_sql_dialect_t dialect, char *out_sql,
                            cobol_serde_u32_t sql_cap,
                            cobol_serde_u32_t *out_len) {
  csrd_sbuf_t sb = {NULL, 0u, 0u};
  char qtbl[128];
  cobol_serde_u32_t qtl = 0u;
  size_t i;
  int first = 1;
  cobol_serde_error_t rc;

  rc = csrd_sql_type_check(type_hdl);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_len || (!out_sql && sql_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = csrd_resolve_qtable(type_hdl, table_name, tlen, dialect, qtbl, &qtl);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_sb_puts(&sb, "CREATE TABLE ");
  rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qtbl, (size_t)qtl));
  rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " ("));

  for (i = 0u; i < type_hdl->n_fields && rc == COBOL_SERDE_OK; i++) {
    const csrd_rec_field_t *f = &type_hdl->fields[i];
    char qcol[128];
    cobol_serde_u32_t qcl = 0u;
    if (f->is_redefines) {
      continue;
    }
    if (!first) {
      rc = csrd_sb_puts(&sb, ", ");
    }
    first = 0;
    rc = cobol_serde_keep_err(
        rc, cobol_serde_sql_quote_ident(f->sql_name,
                                        (cobol_serde_u32_t)strlen(f->sql_name),
                                        dialect, qcol, 128u, &qcl));
    rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qcol, (size_t)qcl));
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " "));
    if (f->kind == COBOL_SERDE_SCALAR_BOOL) {
      rc = cobol_serde_keep_err(
          rc,
          csrd_sb_puts(&sb, (dialect == COBOL_SERDE_SQL_SQLITE) ? "INTEGER"
                                                                : "BOOLEAN"));
    } else if (f->kind == COBOL_SERDE_SCALAR_F64) {
      rc = cobol_serde_keep_err(
          rc, csrd_sb_puts(&sb, (dialect == COBOL_SERDE_SQL_SQLITE)
                                    ? "REAL"
                                    : "DOUBLE PRECISION"));
    } else if (f->kind == COBOL_SERDE_SCALAR_BLOB) {
      rc = cobol_serde_keep_err(
          rc,
          csrd_sb_puts(&sb, (dialect == COBOL_SERDE_SQL_POSTGRES) ? "BYTEA"
                                                                  : "BLOB"));
    } else if (f->kind == COBOL_SERDE_SCALAR_COMP3 ||
               f->kind == COBOL_SERDE_SCALAR_ZONED || f->scale > 0u) {
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "DECIMAL("));
      rc = cobol_serde_keep_err(rc,
                                csrd_sb_put_ul(&sb, (unsigned long)f->digits));
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ", "));
      rc = cobol_serde_keep_err(rc,
                                csrd_sb_put_ul(&sb, (unsigned long)f->scale));
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ")"));
    } else if (f->kind == COBOL_SERDE_SCALAR_I32 ||
               f->kind == COBOL_SERDE_SCALAR_I64 ||
               f->kind == COBOL_SERDE_SCALAR_COMP) {
      if (f->elem_byte_size <= 2u) {
        rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "SMALLINT"));
      } else if (f->elem_byte_size == 4u) {
        rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "INTEGER"));
      } else {
        rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "BIGINT"));
      }
    } else {
      cobol_serde_u32_t clen =
          f->is_varchar49 ? (f->elem_byte_size - 2u) : f->elem_byte_size;
      if (f->kind == COBOL_SERDE_SCALAR_NATIONAL) {
        clen /= 2u;
      }
      rc = cobol_serde_keep_err(
          rc, csrd_sb_puts(&sb, f->is_varchar49 ? "VARCHAR(" : "CHAR("));
      rc = cobol_serde_keep_err(rc, csrd_sb_put_ul(&sb, (unsigned long)clen));
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ")"));
    }
    if (f->occurs_count > 1u && dialect == COBOL_SERDE_SQL_POSTGRES) {
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "[]"));
    }
    if (f->is_pk) {
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " PRIMARY KEY"));
    }
  }
  rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ");"));
  return csrd_sb_finish(&sb, rc, out_sql, sql_cap, out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_ddl_to_cpy(const char *sql_ddl, cobol_serde_u32_t ddl_len,
                           cobol_serde_cpy_format_t fmt,
                           cobol_serde_i32_t emit_dclgen, char *out_cpy,
                           cobol_serde_u32_t cpy_cap,
                           cobol_serde_u32_t *out_len) {
  csrd_sbuf_t sb = {NULL, 0u, 0u};
  size_t lp = 0u;
  size_t rp;
  char tbl[64];
  char rec_name[64];
  cobol_serde_u32_t rl = 0u;
  char **cols = NULL;
  size_t ncols = 0u;
  size_t i;
  int fixed = (fmt == COBOL_SERDE_CPY_FIXED) ? 1 : 0;
  cobol_serde_error_t rc;

  if (!sql_ddl || !out_len || (!out_cpy && cpy_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  while (lp < (size_t)ddl_len && sql_ddl[lp] != '(') {
    lp++;
  }
  if (lp >= (size_t)ddl_len) {
    return COBOL_SERDE_ERR_SQL_SYNTAX;
  }
  /* Extract table name immediately before '(' */
  {
    size_t te = lp;
    size_t ts;
    while (te > 0u &&
           memchr(" \"`]", (unsigned char)sql_ddl[te - 1u], 4u) != NULL) {
      te--;
    }
    ts = te;
    while (ts > 0u &&
           memchr(" \"`[.", (unsigned char)sql_ddl[ts - 1u], 5u) == NULL) {
      ts--;
    }
    if (te == ts || te - ts >= sizeof(tbl)) {
      return COBOL_SERDE_ERR_SQL_SYNTAX;
    }
    memcpy(tbl, sql_ddl + ts, te - ts);
    tbl[te - ts] = '\0';
  }
  rp = (size_t)ddl_len;
  while (rp > lp && sql_ddl[rp - 1u] != ')') {
    rp--;
  }
  if (rp <= lp + 1u) {
    return COBOL_SERDE_ERR_SQL_SYNTAX;
  }

  /* Split top-level column definitions ignoring commas inside DECIMAL(p,s) */
  rc = COBOL_SERDE_OK;
  {
    size_t p = lp + 1u;
    size_t end = rp - 1u;
    while (p < end && rc == COBOL_SERDE_OK) {
      size_t cs = p;
      int depth = 0;
      char **grown = NULL;
      char *cdef = NULL;
      while (p < end) {
        if (sql_ddl[p] == '(') {
          depth++;
        } else if (sql_ddl[p] == ')') {
          depth--;
        } else if (sql_ddl[p] == ',' && depth == 0) {
          break;
        }
        p++;
      }
      rc = csrd_strndup(sql_ddl + cs, p - cs, &cdef);
      if (rc == COBOL_SERDE_OK) {
        rc = csrd_realloc(cols, (ncols + 1u) * sizeof(char *), (void **)&grown);
        if (rc == COBOL_SERDE_OK) {
          cols = grown;
          cols[ncols++] = cdef;
        } else {
          rc = cobol_serde_keep_err(rc, csrd_free(cdef));
        }
      }
      if (p < end) {
        p++;
      }
    }
  }

  if (rc == COBOL_SERDE_OK) {
    rc = cobol_serde_convert_case(tbl, (cobol_serde_u32_t)strlen(tbl),
                                  COBOL_SERDE_CASE_COBOL_HYPHEN, rec_name, 63u,
                                  &rl);
    rec_name[rl] = '\0';
  }

  if (emit_dclgen && rc == COBOL_SERDE_OK) {
    rc = csrd_sb_puts(&sb,
                      fixed ? "       EXEC SQL DECLARE " : "EXEC SQL DECLARE ");
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, tbl));
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " TABLE END-EXEC.\n"));
  }
  if (rc == COBOL_SERDE_OK) {
    rc = csrd_sb_puts(&sb, fixed ? "       01  " : "01  ");
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, rec_name));
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "-REC.\n"));
  }

  for (i = 0u; i < ncols && rc == COBOL_SERDE_OK; i++) {
    const char *cd = cols[i];
    size_t p = 0u;
    char raw_col[64];
    char cob_col[64];
    char raw_type[64];
    cobol_serde_u32_t cl = 0u;
    size_t k = 0u;
    while (memchr(" \t\r\n", (unsigned char)cd[p], 4u) != NULL) {
      p++;
    }
    if (memchr("\"`[", (unsigned char)cd[p], 3u) != NULL) {
      p++;
      while (cd[p] != '\0' &&
             memchr("\"`]", (unsigned char)cd[p], 3u) == NULL && k < 63u) {
        raw_col[k++] = cd[p++];
      }
      if (cd[p] != '\0') {
        p++;
      }
    } else {
      while (cd[p] != '\0' && memchr(" \t", (unsigned char)cd[p], 2u) == NULL &&
             k < 63u) {
        raw_col[k++] = cd[p++];
      }
    }
    raw_col[k] = '\0';
    if (strcmp(raw_col, "PRIMARY") == 0 || strcmp(raw_col, "CONSTRAINT") == 0 ||
        strcmp(raw_col, "FOREIGN") == 0 || strcmp(raw_col, "UNIQUE") == 0) {
      continue;
    }
    while (memchr(" \t", (unsigned char)cd[p], 2u) != NULL) {
      p++;
    }
    k = 0u;
    while (cd[p] != '\0' && k < 63u) {
      if (memchr(" \t", (unsigned char)cd[p], 2u) != NULL &&
          memchr(raw_type, '(', k) == NULL) {
        break;
      }
      raw_type[k++] =
          (cd[p] >= 'a' && cd[p] <= 'z') ? (char)(cd[p] - ('a' - 'A')) : cd[p];
      if (cd[p] == ')') {
        break;
      }
      p++;
    }
    raw_type[k] = '\0';

    rc = cobol_serde_convert_case(raw_col, (cobol_serde_u32_t)strlen(raw_col),
                                  COBOL_SERDE_CASE_COBOL_HYPHEN, cob_col, 63u,
                                  &cl);
    if (rc != COBOL_SERDE_OK) {
      break;
    }
    cob_col[cl] = '\0';

    if (strncmp(raw_type, "VARCHAR", 7) == 0 && emit_dclgen) {
      unsigned long vlen = 32ul;
      const char *lp2 = strchr(raw_type, '(');
      const char *ind05 = fixed ? "           05  " : "    05  ";
      const char *ind49 = fixed ? "               49  " : "        49  ";
      if (lp2) {
        vlen = strtoul(lp2 + 1, NULL, 10);
      }
      rc = csrd_sb_puts(&sb, ind05);
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, cob_col));
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ".\n"));
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ind49));
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, cob_col));
      rc =
          cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "-LEN PIC S9(4) COMP.\n"));
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ind49));
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, cob_col));
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "-TEXT PIC X("));
      rc = cobol_serde_keep_err(rc, csrd_sb_put_ul(&sb, vlen));
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ").\n"));
    } else {
      rc = csrd_sb_puts(&sb, fixed ? "           05  " : "    05  ");
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, cob_col));
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " "));
      if (strncmp(raw_type, "SMALLINT", 8) == 0) {
        rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "PIC S9(4) COMP"));
      } else if (strncmp(raw_type, "BIGINT", 6) == 0) {
        rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "PIC S9(18) COMP"));
      } else if (strncmp(raw_type, "INT", 3) == 0) {
        rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "PIC S9(9) COMP"));
      } else if (strncmp(raw_type, "DEC", 3) == 0 ||
                 strncmp(raw_type, "NUM", 3) == 0) {
        unsigned long pr = 9ul;
        unsigned long sc = 2ul;
        const char *lp2 = strchr(raw_type, '(');
        if (lp2) {
          char *cm = NULL;
          pr = strtoul(lp2 + 1, &cm, 10);
          sc = (*cm == ',') ? strtoul(cm + 1, NULL, 10) : 0ul;
        }
        rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "PIC S9("));
        if (sc > 0ul && pr > sc) {
          rc = cobol_serde_keep_err(rc, csrd_sb_put_ul(&sb, pr - sc));
          rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ")V9("));
          rc = cobol_serde_keep_err(rc, csrd_sb_put_ul(&sb, sc));
        } else {
          rc = cobol_serde_keep_err(rc, csrd_sb_put_ul(&sb, pr));
        }
        rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ") COMP-3"));
      } else if (strncmp(raw_type, "DOUBLE", 6) == 0 ||
                 strncmp(raw_type, "FLOAT", 5) == 0 ||
                 strncmp(raw_type, "REAL", 4) == 0) {
        rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "COMP-2"));
      } else {
        unsigned long clen = 32ul;
        const char *lp2 = strchr(raw_type, '(');
        if (lp2) {
          clen = strtoul(lp2 + 1, NULL, 10);
        }
        rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "PIC X("));
        rc = cobol_serde_keep_err(rc, csrd_sb_put_ul(&sb, clen));
        rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ")"));
      }
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ".\n"));
    }
  }

  for (i = 0u; i < ncols; i++) {
    rc = cobol_serde_keep_err(rc, csrd_free(cols[i]));
  }
  rc = cobol_serde_keep_err(rc, csrd_free(cols));
  return csrd_sb_finish(&sb, rc, out_cpy, cpy_cap, out_len);
}

/**
 * @brief Extracts a single field cell from `rec_buf` for SQL DML/row
 * generation.
 *
 * @param[in] f Field descriptor.
 * @param[in] rec_buf Wire record bytes.
 * @param[in] is_null Non-zero if DCLGEN indicator marked NULL.
 * @param[in] wo Effective wire options.
 * @param[out] out_cell Populated cell.
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_rec_field_to_cell(
    const csrd_rec_field_t *f, const cobol_serde_u8_t *rec_buf,
    cobol_serde_i32_t is_null, const cobol_serde_wire_opts_t *wo,
    csrd_sql_cell_t *out_cell) {
  const cobol_serde_u8_t *base = rec_buf + f->byte_offset;
  if (is_null) {
    memset(out_cell, 0, sizeof(*out_cell));
    out_cell->kind = COBOL_SERDE_SQL_VAL_NULL;
    return COBOL_SERDE_OK;
  }
  if (f->is_varchar49) {
    cobol_serde_i64_t vlen = 0;
    cobol_serde_u32_t max_d = f->elem_byte_size - 2u;
    cobol_serde_error_t rc =
        cobol_serde_comp_unpack_i64(base, 2u, 1, wo->big_endian, &vlen);
    if (vlen < 0) {
      vlen = 0;
    }
    if (f->kind == COBOL_SERDE_SCALAR_NATIONAL) {
      vlen *= 2;
    }
    if ((cobol_serde_u32_t)vlen > max_d) {
      vlen = (cobol_serde_i64_t)max_d;
    }
    return cobol_serde_keep_err(
        rc, csrd_scalar_to_cell(f->kind, base + 2u, (cobol_serde_u32_t)vlen, 0u,
                                0u, 0, 0, 0, wo, out_cell));
  }
  return csrd_scalar_to_cell(f->kind, base, f->elem_byte_size, f->digits,
                             f->scale, f->is_signed, f->sign_mode, 0, wo,
                             out_cell);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_to_select_cols(const cobol_serde_type_t *type_hdl,
                                   const char *table_alias,
                                   cobol_serde_u32_t alen,
                                   cobol_serde_sql_dialect_t dialect,
                                   char *out_sql, cobol_serde_u32_t sql_cap,
                                   cobol_serde_u32_t *out_len) {
  csrd_sbuf_t sb = {NULL, 0u, 0u};
  char qalias[128];
  cobol_serde_u32_t qal = 0u;
  size_t i;
  int first = 1;
  cobol_serde_error_t rc = csrd_sql_type_check(type_hdl);

  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_len || (!out_sql && sql_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (table_alias && alen > 0u) {
    rc = cobol_serde_sql_quote_ident(table_alias, alen, dialect, qalias, 128u,
                                     &qal);
  }
  for (i = 0u; i < type_hdl->n_fields && rc == COBOL_SERDE_OK; i++) {
    const csrd_rec_field_t *f = &type_hdl->fields[i];
    char qcol[128];
    cobol_serde_u32_t qcl = 0u;
    if (f->is_redefines) {
      continue;
    }
    if (!first) {
      rc = csrd_sb_puts(&sb, ", ");
    }
    first = 0;
    if (qal > 0u) {
      rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qalias, (size_t)qal));
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "."));
    }
    rc = cobol_serde_keep_err(
        rc, cobol_serde_sql_quote_ident(f->sql_name,
                                        (cobol_serde_u32_t)strlen(f->sql_name),
                                        dialect, qcol, 128u, &qcl));
    rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qcol, (size_t)qcl));
  }
  return csrd_sb_finish(&sb, rc, out_sql, sql_cap, out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_to_insert(
    const cobol_serde_type_t *type_hdl, const char *table_name,
    cobol_serde_u32_t tlen, const cobol_serde_u8_t *rec_buf,
    cobol_serde_u32_t rec_len, const cobol_serde_i16_t *ind_buf,
    cobol_serde_u32_t ind_count, cobol_serde_sql_dialect_t dialect,
    const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_sql_param_mode_t param_mode, char *out_sql,
    cobol_serde_u32_t sql_cap, cobol_serde_u32_t *out_len,
    cobol_serde_sql_params_t **out_params) {
  csrd_sbuf_t sb = {NULL, 0u, 0u};
  cobol_serde_sql_params_t *pm = NULL;
  const cobol_serde_wire_opts_t *wo;
  char qtbl[128];
  char cols_sql[1024];
  cobol_serde_u32_t qtl = 0u;
  cobol_serde_u32_t cl = 0u;
  cobol_serde_u32_t seq = 0u;
  size_t i;
  size_t act = 0u;
  int first = 1;
  cobol_serde_error_t rc;

  rc = csrd_sql_type_check(type_hdl);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!rec_buf || !out_len || (!out_sql && sql_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (rec_len < type_hdl->record_byte_size) {
    return COBOL_SERDE_ERR_BUFFER_TOO_SMALL;
  }
  wo = wire_opts ? wire_opts : &type_hdl->default_wire;
  if (out_params) {
    *out_params = NULL;
    if (param_mode != COBOL_SERDE_SQL_PARAM_INLINE) {
      rc = csrd_sql_params_new(&pm);
      if (rc != COBOL_SERDE_OK) {
        return rc;
      }
    }
  }
  rc = csrd_resolve_qtable(type_hdl, table_name, tlen, dialect, qtbl, &qtl);
  rc = cobol_serde_keep_err(
      rc, cobol_serde_sql_rec_to_select_cols(type_hdl, NULL, 0u, dialect,
                                             cols_sql, sizeof(cols_sql), &cl));
  if (rc == COBOL_SERDE_OK) {
    rc = csrd_sb_puts(&sb, "INSERT INTO ");
    rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qtbl, (size_t)qtl));
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " ("));
    rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, cols_sql, (size_t)cl));
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ") VALUES ("));
  }
  for (i = 0u; i < type_hdl->n_fields && rc == COBOL_SERDE_OK; i++) {
    const csrd_rec_field_t *f = &type_hdl->fields[i];
    csrd_sql_cell_t cell;
    int is_null =
        (ind_buf && act < (size_t)ind_count && ind_buf[act] < 0) ? 1 : 0;
    if (f->is_redefines) {
      continue;
    }
    if (!first) {
      rc = csrd_sb_puts(&sb, ", ");
    }
    first = 0;
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_rec_field_to_cell(f, rec_buf, is_null, wo, &cell);
      if (rc == COBOL_SERDE_OK) {
        rc = csrd_emit_sql_val(&cell, f->kind, dialect, param_mode, &seq, pm,
                               &sb);
        rc = cobol_serde_keep_err(rc, csrd_cell_cleanup(&cell));
      }
    }
    act++;
  }
  rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ")"));
  if (rc != COBOL_SERDE_OK && pm) {
    rc = cobol_serde_keep_err(rc, cobol_serde_sql_params_free(pm));
    pm = NULL;
  }
  if (out_params) {
    *out_params = pm;
  }
  return csrd_sb_finish(&sb, rc, out_sql, sql_cap, out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_to_upsert(
    const cobol_serde_type_t *type_hdl, const char *table_name,
    cobol_serde_u32_t tlen, const char *pk_col, cobol_serde_u32_t pk_len,
    const cobol_serde_u8_t *rec_buf, cobol_serde_u32_t rec_len,
    const cobol_serde_i16_t *ind_buf, cobol_serde_u32_t ind_count,
    cobol_serde_sql_dialect_t dialect, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_sql_param_mode_t param_mode, char *out_sql,
    cobol_serde_u32_t sql_cap, cobol_serde_u32_t *out_len,
    cobol_serde_sql_params_t **out_params) {
  csrd_sbuf_t sb = {NULL, 0u, 0u};
  cobol_serde_sql_params_t *pm = NULL;
  char base_ins[2048];
  char qpk[128];
  char cpk[128];
  cobol_serde_u32_t blen = 0u;
  cobol_serde_u32_t qpkl = 0u;
  cobol_serde_u32_t cpkl = 0u;
  size_t i;
  int first = 1;
  cobol_serde_error_t rc = csrd_sql_type_check(type_hdl);

  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!rec_buf || !pk_col || !out_len || (!out_sql && sql_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (pk_len == 0u) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  if (rec_len < type_hdl->record_byte_size) {
    return COBOL_SERDE_ERR_BUFFER_TOO_SMALL;
  }
  if (out_params) {
    *out_params = NULL;
  }
  rc = cobol_serde_convert_case(pk_col, pk_len, COBOL_SERDE_CASE_SNAKE, cpk,
                                127u, &cpkl);
  cpk[cpkl] = '\0';
  rc = cobol_serde_keep_err(
      rc, cobol_serde_sql_quote_ident(cpk, cpkl, dialect, qpk, 128u, &qpkl));

  if (dialect == COBOL_SERDE_SQL_DB2) {
    /* IBM Db2 MERGE INTO tbl AS t USING (VALUES (...)) AS s (...) ON ... */
    char qtbl[128];
    char cols_sql[1024];
    char scols[1024];
    cobol_serde_u32_t qtl = 0u;
    cobol_serde_u32_t cl = 0u;
    cobol_serde_u32_t scl = 0u;
    cobol_serde_u32_t seq = 0u;
    size_t act = 0u;
    const cobol_serde_wire_opts_t *wo =
        wire_opts ? wire_opts : &type_hdl->default_wire;
    if (out_params && param_mode != COBOL_SERDE_SQL_PARAM_INLINE &&
        rc == COBOL_SERDE_OK) {
      rc = csrd_sql_params_new(&pm);
    }
    rc =
        cobol_serde_keep_err(rc, csrd_resolve_qtable(type_hdl, table_name, tlen,
                                                     dialect, qtbl, &qtl));
    rc = cobol_serde_keep_err(
        rc, cobol_serde_sql_rec_to_select_cols(
                type_hdl, NULL, 0u, dialect, cols_sql, sizeof(cols_sql), &cl));
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "MERGE INTO "));
    rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qtbl, (size_t)qtl));
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " AS t USING (VALUES ("));
    first = 1;
    for (i = 0u; i < type_hdl->n_fields && rc == COBOL_SERDE_OK; i++) {
      const csrd_rec_field_t *f = &type_hdl->fields[i];
      csrd_sql_cell_t cell;
      int is_null =
          (ind_buf && act < (size_t)ind_count && ind_buf[act] < 0) ? 1 : 0;
      if (f->is_redefines) {
        continue;
      }
      if (!first) {
        rc = csrd_sb_puts(&sb, ", ");
      }
      first = 0;
      if (rc == COBOL_SERDE_OK) {
        rc = csrd_rec_field_to_cell(f, rec_buf, is_null, wo, &cell);
        if (rc == COBOL_SERDE_OK) {
          rc = csrd_emit_sql_val(&cell, f->kind, dialect, param_mode, &seq, pm,
                                 &sb);
          rc = cobol_serde_keep_err(rc, csrd_cell_cleanup(&cell));
        }
      }
      act++;
    }
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ")) AS s ("));
    rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, cols_sql, (size_t)cl));
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ") ON t."));
    rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qpk, (size_t)qpkl));
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " = s."));
    rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qpk, (size_t)qpkl));
    rc = cobol_serde_keep_err(
        rc, csrd_sb_puts(&sb, " WHEN MATCHED THEN UPDATE SET "));
    first = 1;
    for (i = 0u; i < type_hdl->n_fields && rc == COBOL_SERDE_OK; i++) {
      const csrd_rec_field_t *f = &type_hdl->fields[i];
      char qc[128];
      cobol_serde_u32_t qcl = 0u;
      if (f->is_redefines || strcmp(f->sql_name, cpk) == 0) {
        continue;
      }
      if (!first) {
        rc = csrd_sb_puts(&sb, ", ");
      }
      first = 0;
      rc = cobol_serde_keep_err(rc, cobol_serde_sql_quote_ident(
                                        f->sql_name,
                                        (cobol_serde_u32_t)strlen(f->sql_name),
                                        dialect, qc, 128u, &qcl));
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "t."));
      rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qc, (size_t)qcl));
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " = s."));
      rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qc, (size_t)qcl));
    }
    rc = cobol_serde_keep_err(
        rc, csrd_sb_puts(&sb, " WHEN NOT MATCHED THEN INSERT ("));
    rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, cols_sql, (size_t)cl));
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ") VALUES ("));
    rc = cobol_serde_keep_err(
        rc, cobol_serde_sql_rec_to_select_cols(type_hdl, "s", 1u, dialect,
                                               scols, sizeof(scols), &scl));
    rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, scols, (size_t)scl));
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ")"));
    if (rc != COBOL_SERDE_OK && pm) {
      rc = cobol_serde_keep_err(rc, cobol_serde_sql_params_free(pm));
      pm = NULL;
    }
    if (out_params) {
      *out_params = pm;
    }
    return csrd_sb_finish(&sb, rc, out_sql, sql_cap, out_len);
  }

  if (rc == COBOL_SERDE_OK) {
    rc = cobol_serde_sql_rec_to_insert(
        type_hdl, table_name, tlen, rec_buf, rec_len, ind_buf, ind_count,
        dialect, wire_opts, param_mode, base_ins, sizeof(base_ins), &blen,
        out_params ? &pm : NULL);
  }
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_sb_add(&sb, base_ins, (size_t)blen);
  if (dialect == COBOL_SERDE_SQL_MYSQL) {
    rc = cobol_serde_keep_err(rc,
                              csrd_sb_puts(&sb, " ON DUPLICATE KEY UPDATE "));
  } else {
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " ON CONFLICT ("));
    rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qpk, (size_t)qpkl));
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ") DO UPDATE SET "));
  }
  for (i = 0u; i < type_hdl->n_fields && rc == COBOL_SERDE_OK; i++) {
    const csrd_rec_field_t *f = &type_hdl->fields[i];
    char qc[128];
    cobol_serde_u32_t qcl = 0u;
    if (f->is_redefines || strcmp(f->sql_name, cpk) == 0) {
      continue;
    }
    if (!first) {
      rc = csrd_sb_puts(&sb, ", ");
    }
    first = 0;
    rc = cobol_serde_keep_err(
        rc, cobol_serde_sql_quote_ident(f->sql_name,
                                        (cobol_serde_u32_t)strlen(f->sql_name),
                                        dialect, qc, 128u, &qcl));
    rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qc, (size_t)qcl));
    if (dialect == COBOL_SERDE_SQL_MYSQL) {
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " = VALUES("));
      rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qc, (size_t)qcl));
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ")"));
    } else {
      rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " = EXCLUDED."));
      rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qc, (size_t)qcl));
    }
  }
  if (rc != COBOL_SERDE_OK && pm) {
    rc = cobol_serde_keep_err(rc, cobol_serde_sql_params_free(pm));
    pm = NULL;
  }
  if (out_params) {
    *out_params = pm;
  }
  return csrd_sb_finish(&sb, rc, out_sql, sql_cap, out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_to_update(
    const cobol_serde_type_t *type_hdl, const char *table_name,
    cobol_serde_u32_t tlen, const char *pk_col, cobol_serde_u32_t pk_len,
    const cobol_serde_u8_t *rec_buf, cobol_serde_u32_t rec_len,
    const cobol_serde_i16_t *ind_buf, cobol_serde_u32_t ind_count,
    cobol_serde_sql_dialect_t dialect, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_sql_param_mode_t param_mode, char *out_sql,
    cobol_serde_u32_t sql_cap, cobol_serde_u32_t *out_len,
    cobol_serde_sql_params_t **out_params) {
  csrd_sbuf_t sb = {NULL, 0u, 0u};
  cobol_serde_sql_params_t *pm = NULL;
  const cobol_serde_wire_opts_t *wo;
  char qtbl[128];
  char cpk[128];
  char qpk[128];
  cobol_serde_u32_t qtl = 0u;
  cobol_serde_u32_t cpkl = 0u;
  cobol_serde_u32_t qpkl = 0u;
  cobol_serde_u32_t seq = 0u;
  const csrd_rec_field_t *pk_fld = NULL;
  size_t pk_act = 0u;
  size_t i;
  size_t act = 0u;
  int first = 1;
  cobol_serde_error_t rc = csrd_sql_type_check(type_hdl);

  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!rec_buf || !pk_col || !out_len || (!out_sql && sql_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (pk_len == 0u) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  if (rec_len < type_hdl->record_byte_size) {
    return COBOL_SERDE_ERR_BUFFER_TOO_SMALL;
  }
  wo = wire_opts ? wire_opts : &type_hdl->default_wire;
  rc = cobol_serde_convert_case(pk_col, pk_len, COBOL_SERDE_CASE_SNAKE, cpk,
                                127u, &cpkl);
  cpk[cpkl] = '\0';
  rc = cobol_serde_keep_err(
      rc, cobol_serde_sql_quote_ident(cpk, cpkl, dialect, qpk, 128u, &qpkl));
  rc = cobol_serde_keep_err(
      rc, csrd_resolve_qtable(type_hdl, table_name, tlen, dialect, qtbl, &qtl));
  if (out_params) {
    *out_params = NULL;
    if (param_mode != COBOL_SERDE_SQL_PARAM_INLINE && rc == COBOL_SERDE_OK) {
      rc = csrd_sql_params_new(&pm);
    }
  }
  rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "UPDATE "));
  rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qtbl, (size_t)qtl));
  rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " SET "));

  for (i = 0u; i < type_hdl->n_fields && rc == COBOL_SERDE_OK; i++) {
    const csrd_rec_field_t *f = &type_hdl->fields[i];
    char qc[128];
    cobol_serde_u32_t qcl = 0u;
    csrd_sql_cell_t cell;
    int is_null =
        (ind_buf && act < (size_t)ind_count && ind_buf[act] < 0) ? 1 : 0;
    if (f->is_redefines) {
      continue;
    }
    if (strcmp(f->sql_name, cpk) == 0) {
      pk_fld = f;
      pk_act = act;
      act++;
      continue;
    }
    if (!first) {
      rc = csrd_sb_puts(&sb, ", ");
    }
    first = 0;
    rc = cobol_serde_keep_err(
        rc, cobol_serde_sql_quote_ident(f->sql_name,
                                        (cobol_serde_u32_t)strlen(f->sql_name),
                                        dialect, qc, 128u, &qcl));
    rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qc, (size_t)qcl));
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " = "));
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_rec_field_to_cell(f, rec_buf, is_null, wo, &cell);
      if (rc == COBOL_SERDE_OK) {
        rc = csrd_emit_sql_val(&cell, f->kind, dialect, param_mode, &seq, pm,
                               &sb);
        rc = cobol_serde_keep_err(rc, csrd_cell_cleanup(&cell));
      }
    }
    act++;
  }
  if (rc == COBOL_SERDE_OK && !pk_fld) {
    rc = COBOL_SERDE_ERR_NOT_FOUND;
  } else if (rc == COBOL_SERDE_OK) {
    csrd_sql_cell_t pk_cell;
    int pk_null =
        (ind_buf && pk_act < (size_t)ind_count && ind_buf[pk_act] < 0) ? 1 : 0;
    rc = csrd_sb_puts(&sb, " WHERE ");
    rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qpk, (size_t)qpkl));
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " = "));
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_rec_field_to_cell(pk_fld, rec_buf, pk_null, wo, &pk_cell);
      if (rc == COBOL_SERDE_OK) {
        rc = csrd_emit_sql_val(&pk_cell, pk_fld->kind, dialect, param_mode,
                               &seq, pm, &sb);
        rc = cobol_serde_keep_err(rc, csrd_cell_cleanup(&pk_cell));
      }
    }
  }
  if (rc != COBOL_SERDE_OK && pm) {
    rc = cobol_serde_keep_err(rc, cobol_serde_sql_params_free(pm));
    pm = NULL;
  }
  if (out_params) {
    *out_params = pm;
  }
  return csrd_sb_finish(&sb, rc, out_sql, sql_cap, out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_to_row(const cobol_serde_type_t *type_hdl,
                           const cobol_serde_u8_t *rec_buf,
                           cobol_serde_u32_t rec_len,
                           const cobol_serde_i16_t *ind_buf,
                           cobol_serde_u32_t ind_count,
                           const cobol_serde_wire_opts_t *wire_opts,
                           cobol_serde_sql_row_t **out_row) {
  cobol_serde_wire_opts_t snake_opts;
  cobol_serde_val_t *jv = NULL;
  cobol_serde_error_t rc = csrd_sql_type_check(type_hdl);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_row || !rec_buf) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  snake_opts = wire_opts ? *wire_opts : type_hdl->default_wire;
  snake_opts.naming_case = (cobol_serde_i32_t)COBOL_SERDE_CASE_SNAKE;
  rc = cobol_serde_rec_to_json_val(type_hdl, rec_buf, rec_len, ind_buf,
                                   ind_count, &snake_opts, &jv);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_sql_row_from_json_val(jv, out_row);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(jv));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_from_row(
    const cobol_serde_type_t *type_hdl, const cobol_serde_sql_row_t *row_hdl,
    const cobol_serde_wire_opts_t *wire_opts, cobol_serde_i32_t validate_88,
    cobol_serde_u8_t *out_rec_buf, cobol_serde_u32_t rec_cap,
    cobol_serde_i16_t *out_ind_buf, cobol_serde_u32_t ind_cap) {
  cobol_serde_val_t *jv = NULL;
  cobol_serde_error_t rc = cobol_serde_sql_row_to_json_val(row_hdl, &jv);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc =
      cobol_serde_rec_from_json_val(type_hdl, jv, wire_opts, validate_88,
                                    out_rec_buf, rec_cap, out_ind_buf, ind_cap);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(jv));
}

/**
 * @brief Locates `VALUES` keyword outside quotes in `sql[0..len)`.
 *
 * @param[in] sql SQL statement text.
 * @param[in] len Byte length of `sql`.
 * @param[out] out_pos Offset immediately after `VALUES`.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_SQL_SYNTAX`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_find_values_kw(const char *sql, size_t len, size_t *out_pos) {
  size_t i;
  int in_q = 0;
  for (i = 0u; i + 6u <= len; i++) {
    if (sql[i] == '\'') {
      in_q = !in_q;
      continue;
    }
    if (!in_q && (i == 0u ||
                  memchr(" )\t\r\n", (unsigned char)sql[i - 1u], 5u) != NULL)) {
      if (csrd_kw_match(sql + i, 6u, "values") == COBOL_SERDE_OK &&
          (i + 6u == len ||
           memchr(" (\t\r\n", (unsigned char)sql[i + 6u], 5u) != NULL)) {
        *out_pos = i + 6u;
        return COBOL_SERDE_OK;
      }
    }
  }
  return COBOL_SERDE_ERR_SQL_SYNTAX;
}

/**
 * @brief Hydrates a single record from a `(lit1, lit2, ...)` tuple substring.
 *
 * @param[in] th Parsed type handle.
 * @param[in] tuple_s Tuple body inside `(...)`.
 * @param[in] tuple_len Byte length of `tuple_s`.
 * @param[in] wire_opts Optional wire options.
 * @param[in] validate_88 Non-zero to validate level-88 rules.
 * @param[out] out_rec Destination wire record buffer.
 * @param[in] rec_cap Byte capacity of `out_rec`.
 * @param[out] out_ind Optional null indicator output.
 * @param[in] ind_cap Capacity of `out_ind`.
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_hydrate_sql_tuple(
    const cobol_serde_type_t *th, const char *tuple_s, size_t tuple_len,
    const cobol_serde_wire_opts_t *wire_opts, cobol_serde_i32_t validate_88,
    cobol_serde_u8_t *out_rec, cobol_serde_u32_t rec_cap,
    cobol_serde_i16_t *out_ind, cobol_serde_u32_t ind_cap) {
  const cobol_serde_wire_opts_t *wo = wire_opts ? wire_opts : &th->default_wire;
  char **items = NULL;
  size_t n = 0u;
  size_t i;
  size_t act = 0u;
  cobol_serde_error_t rc;

  if (rec_cap < th->record_byte_size) {
    return COBOL_SERDE_ERR_BUFFER_TOO_SMALL;
  }
  rc = csrd_init_wire_rec(th, wo, out_rec);
  if (out_ind && ind_cap > 0u) {
    memset(out_ind, 0, (size_t)ind_cap * sizeof(cobol_serde_i16_t));
  }
  rc = cobol_serde_keep_err(
      rc, csrd_split_sql_list(tuple_s, 0u, tuple_len, &items, &n));
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (n != th->cdd_ti.n_fields) {
    rc = COBOL_SERDE_ERR_SQL_SYNTAX;
  }
  for (i = 0u; i < th->n_fields && rc == COBOL_SERDE_OK; i++) {
    const csrd_rec_field_t *f = &th->fields[i];
    cobol_serde_i32_t is_null = 0;
    if (f->is_redefines) {
      continue;
    }
    if (f->is_varchar49) {
      cobol_serde_u32_t max_d = f->elem_byte_size - 2u;
      rc = cobol_serde_sql_scalar_from_literal(
          items[act], (cobol_serde_u32_t)strlen(items[act]), f->kind, 0u, 0u, 0,
          wo, out_rec + f->byte_offset + 2u, max_d, out_ind ? &is_null : NULL);
      if (rc == COBOL_SERDE_OK && !is_null) {
        size_t sl = max_d;
        while (sl > 0u && out_rec[f->byte_offset + 2u + sl - 1u] == 0x20u) {
          sl--;
        }
        rc =
            cobol_serde_comp_pack_i64((cobol_serde_i64_t)sl, 2u, 1,
                                      wo->big_endian, out_rec + f->byte_offset);
      }
    } else {
      rc = cobol_serde_sql_scalar_from_literal(
          items[act], (cobol_serde_u32_t)strlen(items[act]), f->kind, f->digits,
          f->scale, f->is_signed, wo, out_rec + f->byte_offset,
          f->elem_byte_size, out_ind ? &is_null : NULL);
    }
    if (is_null && act < (size_t)ind_cap) {
      out_ind[act] = -1;
    }
    act++;
  }
  if (rc == COBOL_SERDE_OK && validate_88) {
    rc = cobol_serde_type_validate_88(th, out_rec, rec_cap, wo);
  }
  for (i = 0u; i < n; i++) {
    rc = cobol_serde_keep_err(rc, csrd_free(items[i]));
  }
  return cobol_serde_keep_err(rc, csrd_free(items));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_from_insert_sql(
    const cobol_serde_type_t *type_hdl, const char *insert_sql,
    cobol_serde_u32_t sql_len, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_i32_t validate_88, cobol_serde_u8_t *out_rec_buf,
    cobol_serde_u32_t rec_cap, cobol_serde_i16_t *out_ind_buf,
    cobol_serde_u32_t ind_cap) {
  size_t vp = 0u;
  size_t lp;
  size_t rp;
  int in_q = 0;
  cobol_serde_error_t rc = csrd_sql_type_check(type_hdl);

  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!insert_sql || !out_rec_buf) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = csrd_find_values_kw(insert_sql, (size_t)sql_len, &vp);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  lp = vp;
  while (lp < (size_t)sql_len &&
         memchr(" \t\r\n", (unsigned char)insert_sql[lp], 4u) != NULL) {
    lp++;
  }
  if (lp >= (size_t)sql_len || insert_sql[lp] != '(') {
    return COBOL_SERDE_ERR_SQL_SYNTAX;
  }
  rp = lp + 1u;
  while (rp < (size_t)sql_len) {
    if (insert_sql[rp] == '\'') {
      in_q = !in_q;
    } else if (!in_q && insert_sql[rp] == ')') {
      break;
    }
    rp++;
  }
  if (rp >= (size_t)sql_len) {
    return COBOL_SERDE_ERR_SQL_SYNTAX;
  }
  return csrd_hydrate_sql_tuple(type_hdl, insert_sql + lp + 1u, rp - (lp + 1u),
                                wire_opts, validate_88, out_rec_buf, rec_cap,
                                out_ind_buf, ind_cap);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_arr_to_insert(
    const cobol_serde_type_t *type_hdl, const char *table_name,
    cobol_serde_u32_t tlen, const cobol_serde_u8_t *rec_array,
    cobol_serde_u32_t row_count, cobol_serde_sql_dialect_t dialect,
    const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_sql_param_mode_t param_mode, char *out_sql,
    cobol_serde_u32_t sql_cap, cobol_serde_u32_t *out_len,
    cobol_serde_sql_params_t **out_params) {
  csrd_sbuf_t sb = {NULL, 0u, 0u};
  cobol_serde_sql_params_t *pm = NULL;
  const cobol_serde_wire_opts_t *wo;
  char qtbl[128];
  char cols_sql[1024];
  cobol_serde_u32_t qtl = 0u;
  cobol_serde_u32_t cl = 0u;
  cobol_serde_u32_t seq = 0u;
  cobol_serde_u32_t r;
  cobol_serde_error_t rc = csrd_sql_type_check(type_hdl);

  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!rec_array || !out_len || (!out_sql && sql_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (row_count == 0u) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  wo = wire_opts ? wire_opts : &type_hdl->default_wire;
  if (out_params) {
    *out_params = NULL;
    if (param_mode != COBOL_SERDE_SQL_PARAM_INLINE) {
      rc = csrd_sql_params_new(&pm);
      if (rc != COBOL_SERDE_OK) {
        return rc;
      }
    }
  }
  rc = csrd_resolve_qtable(type_hdl, table_name, tlen, dialect, qtbl, &qtl);
  rc = cobol_serde_keep_err(
      rc, cobol_serde_sql_rec_to_select_cols(type_hdl, NULL, 0u, dialect,
                                             cols_sql, sizeof(cols_sql), &cl));
  rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "INSERT INTO "));
  rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, qtbl, (size_t)qtl));
  rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, " ("));
  rc = cobol_serde_keep_err(rc, csrd_sb_add(&sb, cols_sql, (size_t)cl));
  rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ") VALUES "));

  for (r = 0u; r < row_count && rc == COBOL_SERDE_OK; r++) {
    const cobol_serde_u8_t *row_ptr =
        rec_array + r * type_hdl->record_byte_size;
    size_t i;
    int first = 1;
    if (r > 0u) {
      rc = csrd_sb_puts(&sb, ", ");
    }
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, "("));
    for (i = 0u; i < type_hdl->n_fields && rc == COBOL_SERDE_OK; i++) {
      const csrd_rec_field_t *f = &type_hdl->fields[i];
      csrd_sql_cell_t cell;
      if (f->is_redefines) {
        continue;
      }
      if (!first) {
        rc = csrd_sb_puts(&sb, ", ");
      }
      first = 0;
      if (rc == COBOL_SERDE_OK) {
        rc = csrd_rec_field_to_cell(f, row_ptr, 0, wo, &cell);
        if (rc == COBOL_SERDE_OK) {
          rc = csrd_emit_sql_val(&cell, f->kind, dialect, param_mode, &seq, pm,
                                 &sb);
          rc = cobol_serde_keep_err(rc, csrd_cell_cleanup(&cell));
        }
      }
    }
    rc = cobol_serde_keep_err(rc, csrd_sb_puts(&sb, ")"));
  }
  if (rc != COBOL_SERDE_OK && pm) {
    rc = cobol_serde_keep_err(rc, cobol_serde_sql_params_free(pm));
    pm = NULL;
  }
  if (out_params) {
    *out_params = pm;
  }
  return csrd_sb_finish(&sb, rc, out_sql, sql_cap, out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_arr_to_rowset(const cobol_serde_type_t *type_hdl,
                                  const cobol_serde_u8_t *rec_array,
                                  cobol_serde_u32_t row_count,
                                  const cobol_serde_wire_opts_t *wire_opts,
                                  cobol_serde_sql_rowset_t **out_rowset) {
  cobol_serde_sql_rowset_t *rs = NULL;
  cobol_serde_u32_t r;
  cobol_serde_error_t rc = csrd_sql_type_check(type_hdl);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_rowset || (!rec_array && row_count > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_rowset = NULL;
  rc = cobol_serde_sql_rowset_new(&rs);
  for (r = 0u; r < row_count && rc == COBOL_SERDE_OK; r++) {
    cobol_serde_sql_row_t *row = NULL;
    rc = cobol_serde_sql_rec_to_row(
        type_hdl, rec_array + r * type_hdl->record_byte_size,
        type_hdl->record_byte_size, NULL, 0u, wire_opts, &row);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rowset_append(rs, row);
      rc = cobol_serde_keep_err(rc, cobol_serde_sql_row_free(row));
    }
  }
  if (rc != COBOL_SERDE_OK && rs) {
    return cobol_serde_keep_err(rc, cobol_serde_sql_rowset_free(rs));
  }
  *out_rowset = rs;
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_arr_from_rowset(const cobol_serde_type_t *type_hdl,
                                    const cobol_serde_sql_rowset_t *rowset_hdl,
                                    const cobol_serde_wire_opts_t *wire_opts,
                                    cobol_serde_i32_t validate_88,
                                    cobol_serde_u8_t *out_rec_array,
                                    cobol_serde_u32_t max_rows,
                                    cobol_serde_u32_t *out_row_count) {
  size_t r;
  cobol_serde_error_t rc = csrd_rowset_check(rowset_hdl);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_sql_type_check(type_hdl);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_row_count || (!out_rec_array && max_rows > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_row_count = (cobol_serde_u32_t)rowset_hdl->n_rows;
  for (r = 0u;
       r < rowset_hdl->n_rows && r < (size_t)max_rows && rc == COBOL_SERDE_OK;
       r++) {
    rc = cobol_serde_sql_rec_from_row(
        type_hdl, rowset_hdl->rows[r], wire_opts, validate_88,
        out_rec_array + (cobol_serde_u32_t)r * type_hdl->record_byte_size,
        type_hdl->record_byte_size, NULL, 0u);
  }
  if (rc == COBOL_SERDE_OK && rowset_hdl->n_rows > (size_t)max_rows) {
    rc = COBOL_SERDE_ERR_TRUNCATION;
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_arr_from_values_sql(
    const cobol_serde_type_t *type_hdl, const char *sql_text,
    cobol_serde_u32_t sql_len, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_i32_t validate_88, cobol_serde_u8_t *out_rec_array,
    cobol_serde_u32_t max_rows, cobol_serde_u32_t *out_row_count) {
  size_t p = 0u;
  cobol_serde_u32_t rows = 0u;
  cobol_serde_error_t rc = csrd_sql_type_check(type_hdl);

  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!sql_text || !out_row_count || (!out_rec_array && max_rows > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = csrd_find_values_kw(sql_text, (size_t)sql_len, &p);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  while (p < (size_t)sql_len && rc == COBOL_SERDE_OK) {
    size_t rp;
    int in_q = 0;
    while (p < (size_t)sql_len &&
           memchr(" \t\r\n,;\0", (unsigned char)sql_text[p], 7u) != NULL) {
      p++;
    }
    if (p >= (size_t)sql_len) {
      break;
    }
    if (sql_text[p] != '(') {
      rc = COBOL_SERDE_ERR_SQL_SYNTAX;
      break;
    }
    rp = p + 1u;
    while (rp < (size_t)sql_len) {
      if (sql_text[rp] == '\'') {
        in_q = !in_q;
      } else if (!in_q && sql_text[rp] == ')') {
        break;
      }
      rp++;
    }
    if (rp >= (size_t)sql_len) {
      rc = COBOL_SERDE_ERR_SQL_SYNTAX;
      break;
    }
    if (rows < max_rows) {
      rc = csrd_hydrate_sql_tuple(
          type_hdl, sql_text + p + 1u, rp - (p + 1u), wire_opts, validate_88,
          out_rec_array + rows * type_hdl->record_byte_size,
          type_hdl->record_byte_size, NULL, 0u);
    }
    rows++;
    p = rp + 1u;
  }
  *out_row_count = rows;
  if (rc == COBOL_SERDE_OK && rows == 0u) {
    return COBOL_SERDE_ERR_SQL_SYNTAX;
  }
  if (rc == COBOL_SERDE_OK && rows > max_rows) {
    return COBOL_SERDE_ERR_TRUNCATION;
  }
  return rc;
}

/**
 * @file cobol_serde_legacy.c
 * @brief Module M — 256-slot generation-counted handle registry and legacy
 * `COMMAREA`, pure ASCII `USAGE DISPLAY`, and `COBOL-60`..`COBOL-65` `COMMON`
 * `PERFORM` dispatchers.
 * @ingroup cobol_serde_ffi
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <string.h>
/* clang-format on */

/** @brief Number of distinct handle kind tables (`HDL_VAL`..`HDL_SQL_PARAMS`).
 */
#define CSRD_NUM_HDL_KINDS 9

/**
 * @brief Single entry inside one of the 9 256-slot legacy handle tables.
 */
typedef struct csrd_slot_entry {
  /** @brief Live opaque handle pointer (`NULL` when slot is free/vacated). */
  void *ptr;
  /** @brief Last generation counter bound to this slot (`0` if never used). */
  cobol_serde_u32_t gen;
} csrd_slot_entry_t;

/** @brief 256-slot generation-counted registry across all 9 handle kinds. */
static csrd_slot_entry_t g_slots[CSRD_NUM_HDL_KINDS]
                                [COBOL_SERDE_LEGACY_MAX_SLOTS];

/** @brief Dynamic input staging buffer for `OP_SLICE_APPEND` (>512B inputs). */
static char *g_stage_in = NULL;

/** @brief Active byte length in `g_stage_in`. */
static cobol_serde_u32_t g_stage_in_len = 0u;

/** @brief Allocated capacity of `g_stage_in`. */
static cobol_serde_u32_t g_stage_in_cap = 0u;

/** @brief Dynamic output staging buffer for `OP_SLICE_READ` (>512B outputs). */
static char *g_stage_out = NULL;

/** @brief Total unpadded byte length stored in `g_stage_out`. */
static cobol_serde_u32_t g_stage_out_len = 0u;

/** @brief Bound `COBOL-60`..`COBOL-65` `COMMON` `USAGE DISPLAY` buffer. */
static char *g_comm60_buf = NULL;

/**
 * @brief Validates `kind`, inspects `handle`'s magic/generation/slot fields
 * via its concrete struct type, and optionally updates `handle->slot`.
 *
 * @param[in] kind Handle kind tag (`1..9`).
 * @param[in,out] handle Opaque handle pointer.
 * @param[in] set_slot Non-zero to write `new_slot` into `handle->slot`.
 * @param[in] new_slot Slot value to store when `set_slot != 0`.
 * @param[out] out_cur_slot Receives current `slot` on `handle`.
 * @param[out] out_gen Receives `generation` on `handle`.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_ARG`, `INVALID_HANDLE`,
 * or `STALE_HANDLE`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_inspect_handle(cobol_serde_handle_kind_t kind, void *handle, int set_slot,
                    cobol_serde_u32_t new_slot, cobol_serde_u32_t *out_cur_slot,
                    cobol_serde_u32_t *out_gen) {
  cobol_serde_u32_t magic = 0u;
  cobol_serde_u32_t expected = 0u;
  cobol_serde_u32_t *slot_ptr = NULL;
  cobol_serde_u32_t gen = 0u;

  if (!handle) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }

  switch (kind) {
  case COBOL_SERDE_HDL_VAL: {
    cobol_serde_val_t *h = (cobol_serde_val_t *)handle;
    magic = h->magic;
    expected = COBOL_SERDE_MAGIC_VAL;
    slot_ptr = &h->slot;
    gen = h->generation;
    break;
  }
  case COBOL_SERDE_HDL_OBJ: {
    cobol_serde_obj_t *h = (cobol_serde_obj_t *)handle;
    magic = h->magic;
    expected = COBOL_SERDE_MAGIC_OBJ;
    slot_ptr = &h->slot;
    gen = h->generation;
    break;
  }
  case COBOL_SERDE_HDL_ARR: {
    cobol_serde_arr_t *h = (cobol_serde_arr_t *)handle;
    magic = h->magic;
    expected = COBOL_SERDE_MAGIC_ARR;
    slot_ptr = &h->slot;
    gen = h->generation;
    break;
  }
  case COBOL_SERDE_HDL_PUSH: {
    cobol_serde_push_t *h = (cobol_serde_push_t *)handle;
    magic = h->magic;
    expected = COBOL_SERDE_MAGIC_PUSH;
    slot_ptr = &h->slot;
    gen = h->generation;
    break;
  }
  case COBOL_SERDE_HDL_TYPE: {
    cobol_serde_type_t *h = (cobol_serde_type_t *)handle;
    magic = h->magic;
    expected = COBOL_SERDE_MAGIC_TYPE;
    slot_ptr = &h->slot;
    gen = h->generation;
    break;
  }
  case COBOL_SERDE_HDL_ENUM: {
    cobol_serde_enum_t *h = (cobol_serde_enum_t *)handle;
    magic = h->magic;
    expected = COBOL_SERDE_MAGIC_ENUM;
    slot_ptr = &h->slot;
    gen = h->generation;
    break;
  }
  case COBOL_SERDE_HDL_SQL_ROW: {
    cobol_serde_sql_row_t *h = (cobol_serde_sql_row_t *)handle;
    magic = h->magic;
    expected = COBOL_SERDE_MAGIC_SQL_ROW;
    slot_ptr = &h->slot;
    gen = h->generation;
    break;
  }
  case COBOL_SERDE_HDL_SQL_ROWSET: {
    cobol_serde_sql_rowset_t *h = (cobol_serde_sql_rowset_t *)handle;
    magic = h->magic;
    expected = COBOL_SERDE_MAGIC_SQL_ROWSET;
    slot_ptr = &h->slot;
    gen = h->generation;
    break;
  }
  case COBOL_SERDE_HDL_SQL_PARAMS: {
    cobol_serde_sql_params_t *h = (cobol_serde_sql_params_t *)handle;
    magic = h->magic;
    expected = COBOL_SERDE_MAGIC_SQL_PARAMS;
    slot_ptr = &h->slot;
    gen = h->generation;
    break;
  }
  default:
    return COBOL_SERDE_ERR_INVALID_ARG;
  }

  if (magic == CSRD_FREED_MAGIC) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  if (magic != expected) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (set_slot) {
    *slot_ptr = new_slot;
  }
  *out_cur_slot = *slot_ptr;
  *out_gen = gen;
  return COBOL_SERDE_OK;
}

/**
 * @brief Destroys an active handle of `kind` via its typed destructor.
 *
 * @param[in] kind Handle kind (`1..9`).
 * @param[in] ptr Live handle pointer.
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_destroy_by_kind(cobol_serde_handle_kind_t kind, void *ptr) {
  switch (kind) {
  case COBOL_SERDE_HDL_VAL:
    return cobol_serde_val_free((cobol_serde_val_t *)ptr);
  case COBOL_SERDE_HDL_OBJ:
    return cobol_serde_obj_free((cobol_serde_obj_t *)ptr);
  case COBOL_SERDE_HDL_ARR:
    return cobol_serde_arr_free((cobol_serde_arr_t *)ptr);
  case COBOL_SERDE_HDL_PUSH:
    return cobol_serde_push_free((cobol_serde_push_t *)ptr);
  case COBOL_SERDE_HDL_TYPE:
    return cobol_serde_type_free((cobol_serde_type_t *)ptr);
  case COBOL_SERDE_HDL_ENUM:
    return cobol_serde_enum_free((cobol_serde_enum_t *)ptr);
  case COBOL_SERDE_HDL_SQL_ROW:
    return cobol_serde_sql_row_free((cobol_serde_sql_row_t *)ptr);
  case COBOL_SERDE_HDL_SQL_ROWSET:
    return cobol_serde_sql_rowset_free((cobol_serde_sql_rowset_t *)ptr);
  default:
    return cobol_serde_sql_params_free((cobol_serde_sql_params_t *)ptr);
  }
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_legacy_vacate_slot(
    cobol_serde_handle_kind_t kind, cobol_serde_u32_t slot) {
  int kidx = (int)kind - 1;
  if (kidx >= 0 && kidx < CSRD_NUM_HDL_KINDS && slot >= 1u &&
      slot <= (cobol_serde_u32_t)COBOL_SERDE_LEGACY_MAX_SLOTS) {
    g_slots[kidx][slot - 1u].ptr = NULL;
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_legacy_slot_register(
    cobol_serde_handle_kind_t kind, void *handle, cobol_serde_u32_t *out_slot,
    cobol_serde_u32_t *out_gen) {
  cobol_serde_u32_t cur_slot = 0u;
  cobol_serde_u32_t gen = 0u;
  cobol_serde_u32_t i;
  int kidx;
  cobol_serde_error_t rc;

  if (!out_slot || !out_gen) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_slot = 0u;
  *out_gen = 0u;

  rc = csrd_inspect_handle(kind, handle, 0, 0u, &cur_slot, &gen);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  kidx = (int)kind - 1;

  if (cur_slot >= 1u &&
      cur_slot <= (cobol_serde_u32_t)COBOL_SERDE_LEGACY_MAX_SLOTS &&
      g_slots[kidx][cur_slot - 1u].ptr == handle) {
    *out_slot = cur_slot;
    *out_gen = gen;
    return COBOL_SERDE_OK;
  }

  for (i = 0u; i < (cobol_serde_u32_t)COBOL_SERDE_LEGACY_MAX_SLOTS; i++) {
    if (g_slots[kidx][i].ptr == NULL) {
      cobol_serde_u32_t s = i + 1u;
      g_slots[kidx][i].ptr = handle;
      g_slots[kidx][i].gen = gen;
      rc = csrd_inspect_handle(kind, handle, 1, s, &cur_slot, &gen);
      *out_slot = s;
      *out_gen = gen;
      return rc;
    }
  }
  return COBOL_SERDE_ERR_REGISTRY_FULL;
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_legacy_slot_lookup(cobol_serde_handle_kind_t kind, cobol_serde_u32_t slot,
                        cobol_serde_u32_t gen, void **out_handle) {
  int kidx = (int)kind - 1;
  csrd_slot_entry_t *ent;

  if (!out_handle) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_handle = NULL;

  if (kidx < 0 || kidx >= CSRD_NUM_HDL_KINDS) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  if (slot < 1u || slot > (cobol_serde_u32_t)COBOL_SERDE_LEGACY_MAX_SLOTS ||
      gen == 0u) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }

  ent = &g_slots[kidx][slot - 1u];
  if (ent->gen == 0u) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (ent->ptr == NULL || ent->gen != gen) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  *out_handle = ent->ptr;
  return COBOL_SERDE_OK;
}

/* ========================================================================= *
 * Staging & Text Helpers for Legacy COMMAREA                                *
 * ========================================================================= */

/**
 * @brief Computes space-trimmed length of a fixed-width COBOL buffer.
 *
 * @param[in] buf Character buffer.
 * @param[in] cap Maximum byte length to scan.
 * @param[out] out_len Receives trimmed length (`0..cap`).
 * @return Always `COBOL_SERDE_OK`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_trim_len(
    const char *buf, cobol_serde_u32_t cap, cobol_serde_u32_t *out_len) {
  cobol_serde_u32_t n = cap;
  while (n > 0u && (buf[n - 1u] == ' ' || buf[n - 1u] == '\0')) {
    n--;
  }
  *out_len = n;
  return COBOL_SERDE_OK;
}

/**
 * @brief Selects staged input (`g_stage_in`) if populated, otherwise
 * `ca->in_buf`.
 *
 * @param[in] ca COMMAREA block.
 * @param[in] trim_if_zero Non-zero to space-trim `in_buf` when `in_len == 0`.
 * @param[out] out_ptr Receives active input pointer.
 * @param[out] out_len Receives active input byte length.
 * @return Always `COBOL_SERDE_OK`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_select_input(const cobol_serde_commarea_t *ca, int trim_if_zero,
                  const char **out_ptr, cobol_serde_u32_t *out_len) {
  if (g_stage_in_len > 0u) {
    *out_ptr = g_stage_in;
    *out_len = g_stage_in_len;
    g_stage_in_len = 0u;
    return COBOL_SERDE_OK;
  }
  *out_ptr = ca->in_buf;
  if (ca->in_len > 0u) {
    *out_len = (ca->in_len <= (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP)
                   ? ca->in_len
                   : (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP;
    return COBOL_SERDE_OK;
  }
  if (trim_if_zero) {
    return csrd_trim_len(
        ca->in_buf, (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP, out_len);
  }
  *out_len = (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP;
  return COBOL_SERDE_OK;
}

/**
 * @brief Stores an unpadded text result in `ca->out_buf` (space-padded) and
 * stages the full payload in `g_stage_out` for `OP_SLICE_READ` access.
 *
 * @param[in,out] ca Target COMMAREA block.
 * @param[in] data Result bytes.
 * @param[in] len Exact unpadded byte length of `data`.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_MEMORY`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_store_text_out(
    cobol_serde_commarea_t *ca, const char *data, cobol_serde_u32_t len) {
  cobol_serde_u32_t first_n =
      (len <= (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP)
          ? len
          : (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP;
  cobol_serde_error_t rc = csrd_free(g_stage_out);
  g_stage_out = NULL;
  g_stage_out_len = 0u;

  rc = cobol_serde_keep_err(rc, csrd_strndup(data, (size_t)len, &g_stage_out));
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  g_stage_out_len = len;
  memset(ca->out_buf, ' ', (size_t)COBOL_SERDE_COMMAREA_BUF_CAP);
  if (first_n > 0u) {
    memcpy(ca->out_buf, data, (size_t)first_n);
  }
  ca->out_len = first_n;
  ca->total_len = len;
  return COBOL_SERDE_OK;
}

/**
 * @brief Serializes a `cobol_serde_val_t` as string (if `JSONString`) or
 * compact JSON text into `ca->out_buf` / `g_stage_out`.
 *
 * @param[in,out] ca Target COMMAREA block.
 * @param[in] v JSON value handle to extract.
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_val_to_commarea_str(
    cobol_serde_commarea_t *ca, const cobol_serde_val_t *v) {
  cobol_serde_json_type_t jkind = COBOL_SERDE_JSON_ERROR;
  cobol_serde_u32_t req_len = 0u;
  char *tmp = NULL;
  cobol_serde_error_t rc = cobol_serde_val_get_type(v, &jkind);

  if (jkind == COBOL_SERDE_JSON_STRING) {
    rc = cobol_serde_val_get_str_len(v, &req_len);
    rc = cobol_serde_keep_err(rc,
                              csrd_malloc((size_t)req_len + 1u, (void **)&tmp));
    if (rc != COBOL_SERDE_OK) {
      return cobol_serde_keep_err(rc, csrd_free(tmp));
    }
    rc = cobol_serde_val_get_str(v, tmp, req_len, &req_len);
  } else {
    rc = cobol_serde_json_serialized_size(v, COBOL_SERDE_SER_COMPACT, &req_len);
    rc = cobol_serde_keep_err(rc,
                              csrd_malloc((size_t)req_len + 1u, (void **)&tmp));
    if (rc != COBOL_SERDE_OK) {
      return cobol_serde_keep_err(rc, csrd_free(tmp));
    }
    rc = cobol_serde_json_serialize(v, COBOL_SERDE_SER_COMPACT, tmp, req_len,
                                    &req_len);
  }
  if (rc == COBOL_SERDE_OK) {
    rc = csrd_store_text_out(ca, tmp, req_len);
  }
  return cobol_serde_keep_err(rc, csrd_free(tmp));
}

/* ========================================================================= *
 * Native Binary COMMAREA Dispatcher                                         *
 * ========================================================================= */

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_commarea_dispatch(cobol_serde_commarea_t *commarea) {
  const char *in_ptr = NULL;
  cobol_serde_u32_t in_len = 0u;
  cobol_serde_error_t rc = COBOL_SERDE_OK;

  if (!commarea) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }

  switch ((cobol_serde_legacy_op_t)commarea->opcode) {
  case COBOL_SERDE_OP_VERSION: {
    rc = cobol_serde_version(commarea->out_buf,
                             (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP,
                             &commarea->out_len);
    commarea->total_len = commarea->out_len;
    break;
  }

  case COBOL_SERDE_OP_JSON_PARSE: {
    cobol_serde_val_t *v = NULL;
    cobol_serde_diag_t diag;
    rc = csrd_select_input(commarea, 1, &in_ptr, &in_len);
    rc = cobol_serde_keep_err(
        rc, cobol_serde_json_parse(in_ptr, in_len, 1, &v, &diag));
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_legacy_slot_register(COBOL_SERDE_HDL_VAL, v,
                                     &commarea->out_slot, &commarea->out_gen);
      if (rc != COBOL_SERDE_OK) {
        rc = cobol_serde_keep_err(rc, cobol_serde_val_free(v));
      }
    }
    break;
  }

  case COBOL_SERDE_OP_JSON_SERIALIZE: {
    cobol_serde_val_t *v = NULL;
    cobol_serde_u32_t req = 0u;
    char *tmp = NULL;
    cobol_serde_ser_mode_t mode = (cobol_serde_ser_mode_t)commarea->arg_i32;
    rc = csrd_legacy_slot_lookup(COBOL_SERDE_HDL_VAL, commarea->handle_slot,
                                 commarea->handle_gen, (void **)&v);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_json_serialized_size(v, mode, &req);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_malloc((size_t)req + 1u, (void **)&tmp);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_json_serialize(v, mode, tmp, req, &req);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_store_text_out(commarea, tmp, req);
    }
    rc = cobol_serde_keep_err(rc, csrd_free(tmp));
    break;
  }

  case COBOL_SERDE_OP_HANDLE_FREE: {
    void *ptr = NULL;
    cobol_serde_handle_kind_t k = (cobol_serde_handle_kind_t)commarea->arg_i32;
    rc = csrd_legacy_slot_lookup(k, commarea->handle_slot, commarea->handle_gen,
                                 &ptr);
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_destroy_by_kind(k, ptr);
    }
    break;
  }

  case COBOL_SERDE_OP_JSONPATH_GET_STR: {
    cobol_serde_val_t *v = NULL;
    cobol_serde_val_t *child = NULL;
    rc = csrd_legacy_slot_lookup(COBOL_SERDE_HDL_VAL, commarea->handle_slot,
                                 commarea->handle_gen, (void **)&v);
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_select_input(commarea, 1, &in_ptr, &in_len);
      rc = cobol_serde_keep_err(
          rc, cobol_serde_path_get(v, in_ptr, in_len, &child));
    }
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_val_to_commarea_str(commarea, child);
      rc = cobol_serde_keep_err(rc, cobol_serde_val_free(child));
    }
    break;
  }

  case COBOL_SERDE_OP_PTR_GET_STR: {
    cobol_serde_val_t *v = NULL;
    cobol_serde_val_t *child = NULL;
    rc = csrd_legacy_slot_lookup(COBOL_SERDE_HDL_VAL, commarea->handle_slot,
                                 commarea->handle_gen, (void **)&v);
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_select_input(commarea, 1, &in_ptr, &in_len);
      rc = cobol_serde_keep_err(rc,
                                cobol_serde_ptr_get(v, in_ptr, in_len, &child));
    }
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_val_to_commarea_str(commarea, child);
      rc = cobol_serde_keep_err(rc, cobol_serde_val_free(child));
    }
    break;
  }

  case COBOL_SERDE_OP_TYPE_PARSE: {
    cobol_serde_type_t *th = NULL;
    cobol_serde_type_info_t ti;
    rc = csrd_select_input(commarea, 1, &in_ptr, &in_len);
    rc = cobol_serde_keep_err(
        rc, cobol_serde_type_parse_cpy(
                in_ptr, in_len, (cobol_serde_cpy_format_t)commarea->arg_i32,
                NULL, &th));
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_type_info(th, &ti);
      commarea->arg2_i32 = (cobol_serde_i32_t)ti.record_byte_size;
      rc = cobol_serde_keep_err(
          rc,
          csrd_legacy_slot_register(COBOL_SERDE_HDL_TYPE, th,
                                    &commarea->out_slot, &commarea->out_gen));
      if (rc != COBOL_SERDE_OK) {
        rc = cobol_serde_keep_err(rc, cobol_serde_type_free(th));
      }
    }
    break;
  }

  case COBOL_SERDE_OP_REC_TO_JSON: {
    cobol_serde_type_t *th = NULL;
    cobol_serde_type_info_t ti;
    cobol_serde_val_t *jv = NULL;
    cobol_serde_u32_t req = 0u;
    char *tmp = NULL;
    cobol_serde_ser_mode_t mode = (cobol_serde_ser_mode_t)commarea->arg_i32;
    rc = csrd_legacy_slot_lookup(COBOL_SERDE_HDL_TYPE, commarea->handle_slot,
                                 commarea->handle_gen, (void **)&th);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_type_info(th, &ti);
      rc = cobol_serde_keep_err(
          rc, csrd_select_input(commarea, 0, &in_ptr, &in_len));
      if (commarea->in_len == 0u && ti.record_byte_size <= in_len) {
        in_len = ti.record_byte_size;
      }
      rc = cobol_serde_keep_err(
          rc, cobol_serde_rec_to_json_val(th, (const cobol_serde_u8_t *)in_ptr,
                                          in_len, NULL, 0u, NULL, &jv));
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_json_serialized_size(jv, mode, &req);
      if (rc == COBOL_SERDE_OK) {
        rc = csrd_malloc((size_t)req + 1u, (void **)&tmp);
      }
      if (rc == COBOL_SERDE_OK) {
        rc = cobol_serde_json_serialize(jv, mode, tmp, req, &req);
      }
      if (rc == COBOL_SERDE_OK) {
        rc = csrd_store_text_out(commarea, tmp, req);
      }
      rc = cobol_serde_keep_err(rc, csrd_free(tmp));
      rc = cobol_serde_keep_err(rc, cobol_serde_val_free(jv));
    }
    break;
  }

  case COBOL_SERDE_OP_REC_FROM_JSON: {
    cobol_serde_type_t *th = NULL;
    cobol_serde_type_info_t ti;
    rc = csrd_legacy_slot_lookup(COBOL_SERDE_HDL_TYPE, commarea->handle_slot,
                                 commarea->handle_gen, (void **)&th);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_type_info(th, &ti);
      rc = cobol_serde_keep_err(
          rc, csrd_select_input(commarea, 1, &in_ptr, &in_len));
      memset(commarea->out_buf, ' ', (size_t)COBOL_SERDE_COMMAREA_BUF_CAP);
      rc = cobol_serde_keep_err(
          rc, cobol_serde_rec_from_json_str(
                  th, in_ptr, in_len, NULL, commarea->arg_i32,
                  (cobol_serde_u8_t *)commarea->out_buf,
                  (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP, NULL, 0u));
      if (rc == COBOL_SERDE_OK) {
        commarea->out_len = ti.record_byte_size;
        commarea->total_len = ti.record_byte_size;
      }
    }
    break;
  }

  case COBOL_SERDE_OP_ENUM_FROM_CPY: {
    cobol_serde_enum_t *enm = NULL;
    cobol_serde_u32_t flen = 0u;
    rc = csrd_select_input(commarea, 1, &in_ptr, &in_len);
    rc = cobol_serde_keep_err(
        rc,
        csrd_trim_len(commarea->out_buf,
                      (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP, &flen));
    rc = cobol_serde_keep_err(
        rc, cobol_serde_enum_from_copybook(
                in_ptr, in_len, commarea->out_buf, flen, COBOL_SERDE_CPY_AUTO,
                (cobol_serde_case_style_t)commarea->arg_i32, &enm));
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_legacy_slot_register(COBOL_SERDE_HDL_ENUM, enm,
                                     &commarea->out_slot, &commarea->out_gen);
      if (rc != COBOL_SERDE_OK) {
        rc = cobol_serde_keep_err(rc, cobol_serde_enum_free(enm));
      }
    }
    break;
  }

  case COBOL_SERDE_OP_ENUM_TO_STR: {
    cobol_serde_enum_t *enm = NULL;
    rc = csrd_legacy_slot_lookup(COBOL_SERDE_HDL_ENUM, commarea->handle_slot,
                                 commarea->handle_gen, (void **)&enm);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_enum_to_str(
          enm, commarea->arg_i32, commarea->out_buf,
          (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP, &commarea->out_len);
      commarea->total_len = commarea->out_len;
    }
    break;
  }

  case COBOL_SERDE_OP_ENUM_FROM_STR: {
    cobol_serde_enum_t *enm = NULL;
    rc = csrd_legacy_slot_lookup(COBOL_SERDE_HDL_ENUM, commarea->handle_slot,
                                 commarea->handle_gen, (void **)&enm);
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_select_input(commarea, 1, &in_ptr, &in_len);
      rc = cobol_serde_keep_err(
          rc, cobol_serde_enum_from_str(enm, in_ptr, in_len, 1,
                                        &commarea->arg_i32));
      commarea->val_i64 = (cobol_serde_i64_t)commarea->arg_i32;
    }
    break;
  }

  case COBOL_SERDE_OP_SQL_SCALAR_TO_LIT: {
    cobol_serde_scalar_kind_t sk = (cobol_serde_scalar_kind_t)commarea->arg_i32;
    cobol_serde_u8_t dig =
        (cobol_serde_u8_t)(((cobol_serde_u32_t)commarea->arg2_i32 >> 16) &
                           0xFFu);
    cobol_serde_u8_t scl =
        (cobol_serde_u8_t)(((cobol_serde_u32_t)commarea->arg2_i32 >> 8) &
                           0xFFu);
    cobol_serde_i32_t sgn = (commarea->arg2_i32 & 1) ? 1 : 0;
    cobol_serde_i32_t is_null = (commarea->arg2_i32 & 2) ? 1 : 0;
    cobol_serde_sql_dialect_t dial =
        (cobol_serde_sql_dialect_t)commarea->val_i64;
    rc = csrd_select_input(commarea, (sk == COBOL_SERDE_SCALAR_STR) ? 1 : 0,
                           &in_ptr, &in_len);
    rc = cobol_serde_keep_err(
        rc, cobol_serde_sql_scalar_to_literal(
                sk, (const cobol_serde_u8_t *)in_ptr, in_len, dig, scl, sgn,
                is_null, dial, NULL, commarea->out_buf,
                (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP,
                &commarea->out_len));
    commarea->total_len = commarea->out_len;
    break;
  }

  case COBOL_SERDE_OP_SQL_SCALAR_FROM_LIT: {
    cobol_serde_scalar_kind_t sk = (cobol_serde_scalar_kind_t)commarea->arg_i32;
    cobol_serde_u8_t dig =
        (cobol_serde_u8_t)(((cobol_serde_u32_t)commarea->arg2_i32 >> 16) &
                           0xFFu);
    cobol_serde_u8_t scl =
        (cobol_serde_u8_t)(((cobol_serde_u32_t)commarea->arg2_i32 >> 8) &
                           0xFFu);
    cobol_serde_i32_t sgn = (commarea->arg2_i32 & 1) ? 1 : 0;
    cobol_serde_i32_t is_null = 0;
    cobol_serde_u32_t cap =
        (commarea->out_len > 0u &&
         commarea->out_len <= (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP)
            ? commarea->out_len
            : (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP;
    rc = csrd_select_input(commarea, 1, &in_ptr, &in_len);
    memset(commarea->out_buf, ' ', (size_t)COBOL_SERDE_COMMAREA_BUF_CAP);
    rc = cobol_serde_keep_err(rc, cobol_serde_sql_scalar_from_literal(
                                      in_ptr, in_len, sk, dig, scl, sgn, NULL,
                                      (cobol_serde_u8_t *)commarea->out_buf,
                                      cap, &is_null));
    commarea->val_i64 = (cobol_serde_i64_t)is_null;
    commarea->out_len = cap;
    commarea->total_len = cap;
    break;
  }

  case COBOL_SERDE_OP_SQL_REC_TO_INSERT: {
    cobol_serde_type_t *th = NULL;
    cobol_serde_type_info_t ti;
    char tbl[64];
    cobol_serde_u32_t tlen = 0u;
    char sql_tmp[2048];
    cobol_serde_u32_t slen = 0u;
    rc = csrd_legacy_slot_lookup(COBOL_SERDE_HDL_TYPE, commarea->handle_slot,
                                 commarea->handle_gen, (void **)&th);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_type_info(th, &ti);
      rc = cobol_serde_keep_err(rc,
                                csrd_trim_len(commarea->out_buf, 60u, &tlen));
      if (tlen == 0u) {
        memcpy(tbl, "TBL", 4u);
        tlen = 3u;
      } else {
        memcpy(tbl, commarea->out_buf, (size_t)tlen);
        tbl[tlen] = '\0';
      }
      rc = cobol_serde_keep_err(
          rc, csrd_select_input(commarea, 0, &in_ptr, &in_len));
      if (commarea->in_len == 0u && ti.record_byte_size <= in_len) {
        in_len = ti.record_byte_size;
      }
      rc = cobol_serde_keep_err(
          rc, cobol_serde_sql_rec_to_insert(
                  th, tbl, tlen, (const cobol_serde_u8_t *)in_ptr, in_len, NULL,
                  0u, (cobol_serde_sql_dialect_t)commarea->arg_i32, NULL,
                  COBOL_SERDE_SQL_PARAM_INLINE, sql_tmp,
                  (cobol_serde_u32_t)sizeof(sql_tmp), &slen, NULL));
      if (rc == COBOL_SERDE_OK) {
        rc = csrd_store_text_out(commarea, sql_tmp, slen);
      }
    }
    break;
  }

  case COBOL_SERDE_OP_SQL_REC_FROM_INSERT: {
    cobol_serde_type_t *th = NULL;
    cobol_serde_type_info_t ti;
    rc = csrd_legacy_slot_lookup(COBOL_SERDE_HDL_TYPE, commarea->handle_slot,
                                 commarea->handle_gen, (void **)&th);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_type_info(th, &ti);
      rc = cobol_serde_keep_err(
          rc, csrd_select_input(commarea, 1, &in_ptr, &in_len));
      memset(commarea->out_buf, ' ', (size_t)COBOL_SERDE_COMMAREA_BUF_CAP);
      rc = cobol_serde_keep_err(
          rc, cobol_serde_sql_rec_from_insert_sql(
                  th, in_ptr, in_len, NULL, commarea->arg_i32,
                  (cobol_serde_u8_t *)commarea->out_buf,
                  (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP, NULL, 0u));
      if (rc == COBOL_SERDE_OK) {
        commarea->out_len = ti.record_byte_size;
        commarea->total_len = ti.record_byte_size;
      }
    }
    break;
  }

  case COBOL_SERDE_OP_SQL_SARR_TO_IN: {
    cobol_serde_scalar_kind_t sk = (cobol_serde_scalar_kind_t)commarea->arg_i32;
    cobol_serde_u32_t stride =
        ((cobol_serde_u32_t)commarea->arg2_i32 >> 16) & 0xFFFFu;
    cobol_serde_u32_t count = (cobol_serde_u32_t)commarea->arg2_i32 & 0xFFFFu;
    cobol_serde_sql_dialect_t dial =
        (cobol_serde_sql_dialect_t)commarea->val_i64;
    char sql_tmp[2048];
    cobol_serde_u32_t slen = 0u;
    rc = csrd_select_input(commarea, 0, &in_ptr, &in_len);
    rc = cobol_serde_keep_err(
        rc, cobol_serde_sql_scalar_arr_to_in_list(
                sk, (const cobol_serde_u8_t *)in_ptr, stride, count,
                (cobol_serde_u8_t)stride, 0u, 0, dial, NULL,
                COBOL_SERDE_SQL_PARAM_INLINE, sql_tmp,
                (cobol_serde_u32_t)sizeof(sql_tmp), &slen, NULL));
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_store_text_out(commarea, sql_tmp, slen);
    }
    break;
  }

  case COBOL_SERDE_OP_SQL_RARR_TO_INSERT: {
    cobol_serde_type_t *th = NULL;
    char tbl[64];
    cobol_serde_u32_t tlen = 0u;
    char sql_tmp[4096];
    cobol_serde_u32_t slen = 0u;
    rc = csrd_legacy_slot_lookup(COBOL_SERDE_HDL_TYPE, commarea->handle_slot,
                                 commarea->handle_gen, (void **)&th);
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_trim_len(commarea->out_buf, 60u, &tlen);
      if (tlen == 0u) {
        memcpy(tbl, "TBL", 4u);
        tlen = 3u;
      } else {
        memcpy(tbl, commarea->out_buf, (size_t)tlen);
        tbl[tlen] = '\0';
      }
      rc = cobol_serde_keep_err(
          rc, csrd_select_input(commarea, 0, &in_ptr, &in_len));
      rc = cobol_serde_keep_err(
          rc, cobol_serde_sql_rec_arr_to_insert(
                  th, tbl, tlen, (const cobol_serde_u8_t *)in_ptr,
                  (cobol_serde_u32_t)commarea->arg2_i32,
                  (cobol_serde_sql_dialect_t)commarea->arg_i32, NULL,
                  COBOL_SERDE_SQL_PARAM_INLINE, sql_tmp,
                  (cobol_serde_u32_t)sizeof(sql_tmp), &slen, NULL));
      if (rc == COBOL_SERDE_OK) {
        rc = csrd_store_text_out(commarea, sql_tmp, slen);
      }
    }
    break;
  }

  case COBOL_SERDE_OP_SLICE_APPEND: {
    cobol_serde_u32_t clen = 0u;
    if (commarea->in_len > 0u) {
      clen =
          (commarea->in_len <= (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP)
              ? commarea->in_len
              : (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP;
    } else {
      rc =
          csrd_trim_len(commarea->in_buf,
                        (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP, &clen);
    }
    if (g_stage_in_len + clen + 1u > g_stage_in_cap) {
      cobol_serde_u32_t ncap =
          (g_stage_in_cap == 0u) ? 1024u : (g_stage_in_cap * 2u);
      char *nbuf = NULL;
      rc = cobol_serde_keep_err(
          rc, csrd_realloc(g_stage_in, (size_t)ncap, (void **)&nbuf));
      if (rc == COBOL_SERDE_OK) {
        g_stage_in = nbuf;
        g_stage_in_cap = ncap;
      }
    }
    if (rc == COBOL_SERDE_OK && clen > 0u) {
      memcpy(g_stage_in + g_stage_in_len, commarea->in_buf, (size_t)clen);
      g_stage_in_len += clen;
      g_stage_in[g_stage_in_len] = '\0';
    }
    commarea->total_len = g_stage_in_len;
    break;
  }

  case COBOL_SERDE_OP_SLICE_READ: {
    if (commarea->slice_offset > g_stage_out_len) {
      rc = COBOL_SERDE_ERR_OUT_OF_BOUNDS;
    } else {
      cobol_serde_u32_t rem = g_stage_out_len - commarea->slice_offset;
      cobol_serde_u32_t chunk =
          (rem <= (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP)
              ? rem
              : (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP;
      memset(commarea->out_buf, ' ', (size_t)COBOL_SERDE_COMMAREA_BUF_CAP);
      if (chunk > 0u) {
        memcpy(commarea->out_buf, g_stage_out + commarea->slice_offset,
               (size_t)chunk);
      }
      commarea->out_len = chunk;
      commarea->total_len = g_stage_out_len;
    }
    break;
  }

  case COBOL_SERDE_OP_RESET: {
    rc = cobol_serde_legacy_reset();
    break;
  }

  case COBOL_SERDE_OP_MERGE_PATCH: {
    cobol_serde_val_t *target = NULL;
    cobol_serde_val_t *patch = NULL;
    cobol_serde_val_t *merged = NULL;
    rc = csrd_legacy_slot_lookup(COBOL_SERDE_HDL_VAL, commarea->handle_slot,
                                 commarea->handle_gen, (void **)&target);
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_select_input(commarea, 1, &in_ptr, &in_len);
      rc = cobol_serde_keep_err(
          rc, cobol_serde_json_parse(in_ptr, in_len, 1, &patch, NULL));
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_merge_patch(target, patch, &merged);
      rc = cobol_serde_keep_err(rc, cobol_serde_val_free(patch));
    }
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_val_to_commarea_str(commarea, merged);
      if (rc == COBOL_SERDE_OK) {
        rc = csrd_legacy_slot_register(COBOL_SERDE_HDL_VAL, merged,
                                       &commarea->out_slot, &commarea->out_gen);
      }
      if (rc != COBOL_SERDE_OK) {
        rc = cobol_serde_keep_err(rc, cobol_serde_val_free(merged));
      }
    }
    break;
  }

  case COBOL_SERDE_OP_SCHEMA_VALIDATE: {
    cobol_serde_val_t *inst = NULL;
    cobol_serde_val_t *schema = NULL;
    rc = csrd_legacy_slot_lookup(COBOL_SERDE_HDL_VAL, commarea->handle_slot,
                                 commarea->handle_gen, (void **)&inst);
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_legacy_slot_lookup(COBOL_SERDE_HDL_VAL, commarea->aux_slot,
                                   commarea->aux_gen, (void **)&schema);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_schema_validate(schema, inst);
    }
    break;
  }

  case COBOL_SERDE_OP_SQL_RARR_ROWSET: {
    cobol_serde_type_t *th = NULL;
    cobol_serde_type_info_t ti;
    cobol_serde_sql_rowset_t *rset = NULL;
    cobol_serde_u32_t rcnt = (cobol_serde_u32_t)commarea->arg2_i32;
    cobol_serde_u32_t hydrated = 0u;
    cobol_serde_u32_t max_rows;
    rc = csrd_legacy_slot_lookup(COBOL_SERDE_HDL_TYPE, commarea->handle_slot,
                                 commarea->handle_gen, (void **)&th);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_type_info(th, &ti);
      rc = cobol_serde_keep_err(
          rc, csrd_select_input(commarea, 0, &in_ptr, &in_len));
      rc = cobol_serde_keep_err(
          rc, cobol_serde_sql_rec_arr_to_rowset(
                  th, (const cobol_serde_u8_t *)in_ptr, rcnt, NULL, &rset));
    }
    if (rc == COBOL_SERDE_OK) {
      max_rows =
          (cobol_serde_u32_t)COBOL_SERDE_COMMAREA_BUF_CAP / ti.record_byte_size;
      memset(commarea->out_buf, ' ', (size_t)COBOL_SERDE_COMMAREA_BUF_CAP);
      rc = cobol_serde_sql_rec_arr_from_rowset(
          th, rset, NULL, commarea->arg_i32,
          (cobol_serde_u8_t *)commarea->out_buf, max_rows, &hydrated);
      rc = cobol_serde_keep_err(rc, cobol_serde_sql_rowset_free(rset));
      if (rc == COBOL_SERDE_OK) {
        commarea->arg_i32 = (cobol_serde_i32_t)hydrated;
        commarea->out_len = hydrated * ti.record_byte_size;
        commarea->total_len = commarea->out_len;
      }
    }
    break;
  }

  default:
    rc = COBOL_SERDE_ERR_INVALID_OPCODE;
    break;
  }

  commarea->status = (cobol_serde_i32_t)rc;
  return rc;
}

/* ========================================================================= *
 * Pure ASCII USAGE DISPLAY (`1152`-Byte) & COBOL-60 COMMON Dispatchers      *
 * ========================================================================= */

/**
 * @brief Parses an unsigned `PIC 9(width)` ASCII decimal field (spaces -> `0`).
 *
 * @param[in] p Field characters.
 * @param[in] width Number of ASCII digit positions.
 * @param[out] out_val Receives parsed unsigned 64-bit integer.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_DECIMAL_SYNTAX`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_disp_read_u64(const char *p, size_t width, cobol_serde_u64_t *out_val) {
  cobol_serde_u64_t v = 0u;
  size_t i;
  for (i = 0u; i < width; i++) {
    char c = p[i];
    if (c == ' ') {
      v = v * 10u;
    } else if (c >= '0' && c <= '9') {
      v = v * 10u + (cobol_serde_u64_t)(c - '0');
    } else {
      return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
    }
  }
  *out_val = v;
  return COBOL_SERDE_OK;
}

/**
 * @brief Formats an unsigned 64-bit value into zero-padded `PIC 9(width)`.
 *
 * @param[out] p Destination character slice.
 * @param[in] width Exact digit count.
 * @param[in] val Unsigned integer value.
 * @return Always `COBOL_SERDE_OK`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_disp_write_u64(char *p, size_t width, cobol_serde_u64_t val) {
  size_t i = width;
  while (i > 0u) {
    i--;
    p[i] = (char)('0' + (int)(val % 10u));
    val /= 10u;
  }
  return COBOL_SERDE_OK;
}

/**
 * @brief Parses a signed `PIC X(1)` + `PIC 9(width)` ASCII pair.
 *
 * @param[in] p Pointer to 1-byte sign followed by `width` digits.
 * @param[in] width Number of digit characters after sign byte.
 * @param[out] out_val Receives signed 64-bit value.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_DECIMAL_SYNTAX`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_disp_read_s64(const char *p, size_t width, cobol_serde_i64_t *out_val) {
  cobol_serde_u64_t mag = 0u;
  int neg = (p[0] == '-') ? 1 : 0;
  cobol_serde_error_t rc;
  if (p[0] != '+' && p[0] != '-' && p[0] != ' ' && p[0] != '0') {
    return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
  }
  rc = csrd_disp_read_u64(p + 1, width, &mag);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  *out_val = neg ? -(cobol_serde_i64_t)mag : (cobol_serde_i64_t)mag;
  return COBOL_SERDE_OK;
}

/**
 * @brief Formats a signed 64-bit integer into `PIC X(1)` + `PIC 9(width)`.
 *
 * @param[out] p Pointer to 1-byte sign + `width` digits.
 * @param[in] width Number of digit characters after sign byte.
 * @param[in] val Signed 64-bit integer.
 * @return Always `COBOL_SERDE_OK`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_disp_write_s64(char *p, size_t width, cobol_serde_i64_t val) {
  cobol_serde_u64_t mag;
  if (val < 0) {
    p[0] = '-';
    mag = (cobol_serde_u64_t)(-(val + 1)) + 1u;
  } else {
    p[0] = '+';
    mag = (cobol_serde_u64_t)val;
  }
  return csrd_disp_write_u64(p + 1, width, mag);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_display_dispatch(char *display_buf) {
  cobol_serde_commarea_t ca;
  cobol_serde_u64_t u = 0u;
  cobol_serde_i64_t s = 0;
  cobol_serde_error_t rc;
  cobol_serde_error_t wrc;

  if (!display_buf) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (memcmp(display_buf, "CSRDCA01", 8u) != 0) {
    wrc =
        csrd_disp_write_u64(display_buf + 12, 4u,
                            (cobol_serde_u64_t)COBOL_SERDE_ERR_INVALID_HANDLE);
    return cobol_serde_keep_err(COBOL_SERDE_ERR_INVALID_HANDLE, wrc);
  }

  memset(&ca, 0, sizeof(ca));
  rc = csrd_disp_read_u64(display_buf + 8, 4u, &u);
  ca.opcode = (cobol_serde_i32_t)u;
  rc = cobol_serde_keep_err(rc, csrd_disp_read_u64(display_buf + 16, 4u, &u));
  ca.handle_slot = (cobol_serde_u32_t)u;
  rc = cobol_serde_keep_err(rc, csrd_disp_read_u64(display_buf + 20, 10u, &u));
  ca.handle_gen = (cobol_serde_u32_t)u;
  rc = cobol_serde_keep_err(rc, csrd_disp_read_u64(display_buf + 30, 4u, &u));
  ca.aux_slot = (cobol_serde_u32_t)u;
  rc = cobol_serde_keep_err(rc, csrd_disp_read_u64(display_buf + 34, 10u, &u));
  ca.aux_gen = (cobol_serde_u32_t)u;
  rc = cobol_serde_keep_err(rc, csrd_disp_read_s64(display_buf + 44, 10u, &s));
  ca.arg_i32 = (cobol_serde_i32_t)s;
  rc = cobol_serde_keep_err(rc, csrd_disp_read_s64(display_buf + 55, 10u, &s));
  ca.arg2_i32 = (cobol_serde_i32_t)s;
  rc = cobol_serde_keep_err(rc, csrd_disp_read_u64(display_buf + 80, 8u, &u));
  ca.in_len = (cobol_serde_u32_t)u;
  rc = cobol_serde_keep_err(rc, csrd_disp_read_u64(display_buf + 88, 8u, &u));
  ca.out_len = (cobol_serde_u32_t)u;
  rc = cobol_serde_keep_err(rc, csrd_disp_read_s64(display_buf + 96, 19u, &s));
  ca.val_i64 = s;
  rc = cobol_serde_keep_err(rc, csrd_disp_read_u64(display_buf + 116, 6u, &u));
  ca.slice_offset = (cobol_serde_u32_t)u;
  rc = cobol_serde_keep_err(rc, csrd_disp_read_u64(display_buf + 122, 6u, &u));
  ca.total_len = (cobol_serde_u32_t)u;

  if (rc != COBOL_SERDE_OK) {
    wrc = csrd_disp_write_u64(display_buf + 12, 4u, (cobol_serde_u64_t)rc);
    return cobol_serde_keep_err(rc, wrc);
  }

  memcpy(ca.in_buf, display_buf + 128, (size_t)COBOL_SERDE_COMMAREA_BUF_CAP);
  memcpy(ca.out_buf, display_buf + 640, (size_t)COBOL_SERDE_COMMAREA_BUF_CAP);

  rc = cobol_serde_commarea_dispatch(&ca);

  wrc = csrd_disp_write_u64(display_buf + 12, 4u, (cobol_serde_u64_t)ca.status);
  wrc = cobol_serde_keep_err(
      wrc, csrd_disp_write_s64(display_buf + 44, 10u,
                               (cobol_serde_i64_t)ca.arg_i32));
  wrc = cobol_serde_keep_err(
      wrc, csrd_disp_write_s64(display_buf + 55, 10u,
                               (cobol_serde_i64_t)ca.arg2_i32));
  wrc = cobol_serde_keep_err(
      wrc, csrd_disp_write_u64(display_buf + 66, 4u,
                               (cobol_serde_u64_t)ca.out_slot));
  wrc = cobol_serde_keep_err(
      wrc, csrd_disp_write_u64(display_buf + 70, 10u,
                               (cobol_serde_u64_t)ca.out_gen));
  wrc = cobol_serde_keep_err(
      wrc,
      csrd_disp_write_u64(display_buf + 88, 8u, (cobol_serde_u64_t)ca.out_len));
  wrc = cobol_serde_keep_err(
      wrc, csrd_disp_write_s64(display_buf + 96, 19u, ca.val_i64));
  wrc = cobol_serde_keep_err(
      wrc, csrd_disp_write_u64(display_buf + 122, 6u,
                               (cobol_serde_u64_t)ca.total_len));
  memcpy(display_buf + 640, ca.out_buf, (size_t)COBOL_SERDE_COMMAREA_BUF_CAP);

  return cobol_serde_keep_err(rc, wrc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_comm60_bind(char *buf, cobol_serde_u32_t cap) {
  if (!buf) {
    g_comm60_buf = NULL;
    return COBOL_SERDE_OK;
  }
  if (cap < (cobol_serde_u32_t)COBOL_SERDE_DISPLAY_CA_BYTE_SIZE) {
    return COBOL_SERDE_ERR_BUFFER_TOO_SMALL;
  }
  g_comm60_buf = buf;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_comm60_exec(void) {
  if (!g_comm60_buf) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  return cobol_serde_display_dispatch(g_comm60_buf);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_legacy_reset(void) {
  int k;
  size_t i;
  cobol_serde_error_t rc = COBOL_SERDE_OK;

  for (k = 0; k < CSRD_NUM_HDL_KINDS; k++) {
    for (i = 0u; i < (size_t)COBOL_SERDE_LEGACY_MAX_SLOTS; i++) {
      void *ptr = g_slots[k][i].ptr;
      if (ptr) {
        g_slots[k][i].ptr = NULL;
        rc = cobol_serde_keep_err(
            rc, csrd_destroy_by_kind((cobol_serde_handle_kind_t)(k + 1), ptr));
      }
      g_slots[k][i].gen = 0u;
    }
  }

  rc = cobol_serde_keep_err(rc, csrd_free(g_stage_in));
  g_stage_in = NULL;
  g_stage_in_len = 0u;
  g_stage_in_cap = 0u;

  rc = cobol_serde_keep_err(rc, csrd_free(g_stage_out));
  g_stage_out = NULL;
  g_stage_out_len = 0u;

  g_comm60_buf = NULL;
  return rc;
}

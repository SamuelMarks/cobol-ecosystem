/**
 * @file cobol_serde_internal.h
 * @brief Internal C89 handle structures, Copybook/SQL AST nodes, allocator
 * wrappers, and cross-module helpers for cobol-serde.
 * @defgroup cobol_serde_internal Internal Engine Structures & Helpers
 * @{
 */

#ifndef COBOL_SERDE_INTERNAL_H
/** @brief Header guard for cobol_serde_internal.h. */
#define COBOL_SERDE_INTERNAL_H

/* clang-format off */
#include "cobol_serde_ffi.h"
#include "c_cdd/json_dom.h"
#include "c_cdd/memory.h"
#include "c_cdd/reflect.h"
#include "cdd_c_error.h"
#include <stddef.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/** @brief Scrubbed magic marker written to freed handles (`0xDEADBEEF`). */
#define CSRD_FREED_MAGIC 0xDEADBEEFu

/* ========================================================================= *
 * Concrete Definitions of the 9 Magic-Tagged Opaque Handle Types            *
 * ========================================================================= */

/**
 * @brief Concrete JSON DOM value handle (`magic = COBOL_SERDE_MAGIC_VAL`).
 */
struct cobol_serde_val {
  /** @brief Handle magic tag (`COBOL_SERDE_MAGIC_VAL` or `CSRD_FREED_MAGIC`).
   */
  cobol_serde_u32_t magic;
  /** @brief Generation counter assigned at creation (`>= 1`). */
  cobol_serde_u32_t generation;
  /** @brief Legacy registry slot (`1..256`, or `0` if unregistered). */
  cobol_serde_u32_t slot;
  /** @brief Non-zero if this handle owns `raw` and must free it on destroy. */
  cobol_serde_i32_t is_owned;
  /** @brief Underlying `c_cdd` `JSON_Value *` node. */
  JSON_Value *raw;
};

/**
 * @brief Concrete JSON DOM object view handle (`magic =
 * COBOL_SERDE_MAGIC_OBJ`).
 */
struct cobol_serde_obj {
  /** @brief Handle magic tag (`COBOL_SERDE_MAGIC_OBJ` or `CSRD_FREED_MAGIC`).
   */
  cobol_serde_u32_t magic;
  /** @brief Generation counter assigned at creation (`>= 1`). */
  cobol_serde_u32_t generation;
  /** @brief Legacy registry slot (`1..256`, or `0` if unregistered). */
  cobol_serde_u32_t slot;
  /** @brief Underlying `c_cdd` `JSON_Object *` container. */
  JSON_Object *raw;
};

/**
 * @brief Concrete JSON DOM array view handle (`magic = COBOL_SERDE_MAGIC_ARR`).
 */
struct cobol_serde_arr {
  /** @brief Handle magic tag (`COBOL_SERDE_MAGIC_ARR` or `CSRD_FREED_MAGIC`).
   */
  cobol_serde_u32_t magic;
  /** @brief Generation counter assigned at creation (`>= 1`). */
  cobol_serde_u32_t generation;
  /** @brief Legacy registry slot (`1..256`, or `0` if unregistered). */
  cobol_serde_u32_t slot;
  /** @brief Underlying `c_cdd` `JSON_Array *` container. */
  JSON_Array *raw;
};

/**
 * @brief Concrete incremental push parser handle (`COBOL_SERDE_MAGIC_PUSH`).
 */
struct cobol_serde_push {
  /** @brief Handle magic tag (`COBOL_SERDE_MAGIC_PUSH` or `CSRD_FREED_MAGIC`).
   */
  cobol_serde_u32_t magic;
  /** @brief Generation counter assigned at creation (`>= 1`). */
  cobol_serde_u32_t generation;
  /** @brief Legacy registry slot (`1..256`, or `0` if unregistered). */
  cobol_serde_u32_t slot;
  /** @brief Non-zero once `cdd_json_push_parser_init` is active. */
  cobol_serde_i32_t active;
  /** @brief Embedded `c_cdd` non-blocking push parser state. */
  struct cdd_json_push_parser parser;
};

/**
 * @brief Single COBOL level-`88` condition value or `THRU` inclusive range.
 */
typedef struct csrd_cond88_range {
  /** @brief COBOL condition-88 identifier (e.g. `"STATUS-OPEN"`). */
  char *cond_name;
  /** @brief Canonical serialized wire name (e.g. `"open"` or `"OPEN"`). */
  char *wire_name;
  /** @brief Lower/single literal string (or numeric string). */
  char *low_lit;
  /** @brief Upper `THRU` literal string (`NULL` when single value). */
  char *high_lit;
  /** @brief Non-zero if condition compares numerically rather than textually.
   */
  cobol_serde_i32_t is_numeric;
  /** @brief Parsed lower decimal bound when `is_numeric != 0`. */
  cobol_serde_decimal_t low_dec;
  /** @brief Parsed upper decimal bound when `is_numeric != 0` and `high_lit`.
   */
  cobol_serde_decimal_t high_dec;
} csrd_cond88_range_t;

/**
 * @brief Mutable variant storage backing `cobol_serde_enum_t`.
 */
typedef struct csrd_enum_entry {
  /** @brief Owned COBOL or C variant identifier. */
  char *cobol_name;
  /** @brief Owned canonical wire string. */
  char *wire_name;
  /** @brief Owned upper/range bound string if extracted from level-88 `THRU`.
   */
  char *thru_high;
  /** @brief Integer discriminant value. */
  cobol_serde_i32_t int_val;
  /** @brief Non-zero if `@cdd(other)` catch-all variant. */
  cobol_serde_i32_t is_other;
  /** @brief Non-zero if backed by a numeric level-88 literal/range. */
  cobol_serde_i32_t is_numeric;
  /** @brief Lower numeric bound for level-88 range checks. */
  cobol_serde_decimal_t low_dec;
  /** @brief Upper numeric bound for level-88 `THRU` checks. */
  cobol_serde_decimal_t high_dec;
  /** @brief Dynamic array of owned deserialization alias strings. */
  char **aliases;
  /** @brief Count of `aliases`. */
  size_t n_aliases;
} csrd_enum_entry_t;

/**
 * @brief Concrete Enum / Level-`88` descriptor (`magic =
 * COBOL_SERDE_MAGIC_ENUM`).
 */
struct cobol_serde_enum {
  /** @brief Handle magic tag (`COBOL_SERDE_MAGIC_ENUM` or `CSRD_FREED_MAGIC`).
   */
  cobol_serde_u32_t magic;
  /** @brief Generation counter assigned at creation (`>= 1`). */
  cobol_serde_u32_t generation;
  /** @brief Legacy registry slot (`1..256`, or `0` if unregistered). */
  cobol_serde_u32_t slot;
  /** @brief Owned enum or Copybook field name. */
  char *name;
  /** @brief Non-zero for case-sensitive wire matching, `0` for ASCII-casecmp.
   */
  cobol_serde_i32_t case_sensitive;
  /** @brief Wire scalar storage kind if parsed from a Copybook field. */
  cobol_serde_scalar_kind_t field_kind;
  /** @brief Wire byte width of the Copybook field (`0` if pure integer enum).
   */
  cobol_serde_u32_t field_byte_len;
  /** @brief Total digits for numeric Copybook enum fields. */
  cobol_serde_u8_t field_digits;
  /** @brief Fractional scale for numeric Copybook enum fields. */
  cobol_serde_u8_t field_scale;
  /** @brief Non-zero if numeric Copybook enum field is signed. */
  cobol_serde_i32_t field_signed;
  /** @brief Dynamic array of variant entries. */
  csrd_enum_entry_t *entries;
  /** @brief Number of entries in `entries`. */
  size_t n_entries;
  /** @brief Capacity of `entries`. */
  size_t cap_entries;
  /** @brief Synchronized `c_cdd` variant descriptor mirror array. */
  struct cdd_enum_variant_info *cdd_variants;
  /** @brief Synchronized `c_cdd` enum reflection descriptor. */
  struct cdd_enum_info cdd_ei;
};

/**
 * @brief Elementary or fixed-array Copybook field wire descriptor.
 */
typedef struct csrd_rec_field {
  /** @brief Original COBOL field identifier (e.g. `"ACCT-BAL"`). */
  char *cobol_name;
  /** @brief Transformed JSON/Form wire key (e.g. `"acctBal"` or `"acct_bal"`).
   */
  char *wire_name;
  /** @brief SQL column name (`snake_case` or DCLGEN column name). */
  char *sql_name;
  /** @brief 0-based byte offset within a single `01` wire record. */
  cobol_serde_u32_t byte_offset;
  /** @brief Wire byte size of a single element of this field. */
  cobol_serde_u32_t elem_byte_size;
  /** @brief Stride in bytes between consecutive `OCCURS` elements. */
  cobol_serde_u32_t occurs_stride;
  /** @brief Maximum `OCCURS` element count (`1` when non-array). */
  cobol_serde_u32_t occurs_count;
  /** @brief Index of companion `DEPENDING ON` field (`-1` if fixed). */
  cobol_serde_i32_t depending_on_idx;
  /** @brief Underlying COBOL scalar wire storage kind. */
  cobol_serde_scalar_kind_t kind;
  /** @brief Total decimal/integer precision digits. */
  cobol_serde_u32_t digits;
  /** @brief Implied fractional digits after `V`. */
  cobol_serde_u32_t scale;
  /** @brief Non-zero if `PIC S9`. */
  cobol_serde_i32_t is_signed;
  /** @brief Zoned sign mode (`0`=trail overpunch, `1`=lead, `2`=trail sep,
   * `3`=lead sep). */
  cobol_serde_i32_t sign_mode;
  /** @brief Non-zero if DCLGEN `49`-level length-prefixed
   * `VARCHAR`/`VARGRAPHIC`. */
  cobol_serde_i32_t is_varchar49;
  /** @brief Non-zero if secondary `REDEFINES` overlay skipped in default serde.
   */
  cobol_serde_i32_t is_redefines;
  /** @brief Non-zero if marked primary key / `NOT NULL` in DCLGEN. */
  cobol_serde_i32_t is_pk;
  /** @brief Attached level-`88` condition ranges on this field. */
  csrd_cond88_range_t *conds;
  /** @brief Number of attached level-`88` conditions. */
  size_t n_conds;
} csrd_rec_field_t;

/**
 * @brief Concrete Copybook / Record / Typedef / Class descriptor (`'CSTY'`).
 */
struct cobol_serde_type {
  /** @brief Handle magic tag (`COBOL_SERDE_MAGIC_TYPE` or `CSRD_FREED_MAGIC`).
   */
  cobol_serde_u32_t magic;
  /** @brief Generation counter assigned at creation (`>= 1`). */
  cobol_serde_u32_t generation;
  /** @brief Legacy registry slot (`1..256`, or `0` if unregistered). */
  cobol_serde_u32_t slot;
  /** @brief Owned `01` record, `TYPEDEF`, or `CLASS-ID` name. */
  char *name;
  /** @brief Owned SQL table name if DCLGEN `EXEC SQL DECLARE` was present. */
  char *dclgen_table;
  /** @brief Default wire options captured at parse time. */
  cobol_serde_wire_opts_t default_wire;
  /** @brief Total static byte length of a single wire record. */
  cobol_serde_u32_t record_byte_size;
  /** @brief Maximum `OCCURS` cardinality among fields (`1` if flat). */
  cobol_serde_u32_t occurs_max;
  /** @brief Metadata bit-flags (`1`=DCLGEN, `2`=TYPEDEF, `4`=CLASS-ID). */
  cobol_serde_u32_t flags;
  /** @brief Flattened array of active elementary/array fields. */
  csrd_rec_field_t *fields;
  /** @brief Number of fields in `fields`. */
  size_t n_fields;
  /** @brief Synchronized `c_cdd` field reflection table (for Schema & RTTI). */
  struct cdd_field_info *cdd_fields;
  /** @brief Owned format strings referenced by `cdd_fields`. */
  char **cdd_formats;
  /** @brief Synchronized `c_cdd` struct reflection descriptor. */
  struct cdd_type_info cdd_ti;
};

/**
 * @brief Single typed SQL value cell used in `sql_row_t` and `sql_params_t`.
 */
typedef struct csrd_sql_cell {
  /** @brief Optional owned column name (`NULL` for positional bind params). */
  char *col_name;
  /** @brief Active SQL value kind (`NULL`, `I64`, `F64`, `DECIMAL`, `STR`,
   * `BLOB`). */
  cobol_serde_sql_val_kind_t kind;
  /** @brief 64-bit integer payload when `kind == SQL_VAL_I64`. */
  cobol_serde_i64_t i64_val;
  /** @brief IEEE double payload when `kind == SQL_VAL_F64`. */
  double f64_val;
  /** @brief Lossless 38-digit decimal when `kind == SQL_VAL_DECIMAL`. */
  cobol_serde_decimal_t dec_val;
  /** @brief Owned UTF-8 string or raw BLOB bytes (`STR` / `BLOB`). */
  char *bytes;
  /** @brief Explicit byte length of `bytes`. */
  cobol_serde_u32_t byte_len;
} csrd_sql_cell_t;

/**
 * @brief Concrete driver-agnostic SQL row map (`COBOL_SERDE_MAGIC_SQL_ROW`).
 */
struct cobol_serde_sql_row {
  /** @brief Handle magic tag (`COBOL_SERDE_MAGIC_SQL_ROW` or
   * `CSRD_FREED_MAGIC`). */
  cobol_serde_u32_t magic;
  /** @brief Generation counter assigned at creation (`>= 1`). */
  cobol_serde_u32_t generation;
  /** @brief Legacy registry slot (`1..256`, or `0` if unregistered). */
  cobol_serde_u32_t slot;
  /** @brief Dynamic array of column cells. */
  csrd_sql_cell_t *cols;
  /** @brief Number of populated columns. */
  size_t n_cols;
  /** @brief Allocated capacity of `cols`. */
  size_t cap_cols;
};

/**
 * @brief Concrete ordered SQL rowset (`COBOL_SERDE_MAGIC_SQL_ROWSET`).
 */
struct cobol_serde_sql_rowset {
  /** @brief Handle magic tag (`COBOL_SERDE_MAGIC_SQL_ROWSET`). */
  cobol_serde_u32_t magic;
  /** @brief Generation counter assigned at creation (`>= 1`). */
  cobol_serde_u32_t generation;
  /** @brief Legacy registry slot (`1..256`, or `0` if unregistered). */
  cobol_serde_u32_t slot;
  /** @brief Dynamic array of owned `cobol_serde_sql_row_t *` rows. */
  cobol_serde_sql_row_t **rows;
  /** @brief Number of rows in `rows`. */
  size_t n_rows;
  /** @brief Allocated capacity of `rows`. */
  size_t cap_rows;
};

/**
 * @brief Concrete ordered SQL bind-parameter vector
 * (`COBOL_SERDE_MAGIC_SQL_PARAMS`).
 */
struct cobol_serde_sql_params {
  /** @brief Handle magic tag (`COBOL_SERDE_MAGIC_SQL_PARAMS`). */
  cobol_serde_u32_t magic;
  /** @brief Generation counter assigned at creation (`>= 1`). */
  cobol_serde_u32_t generation;
  /** @brief Legacy registry slot (`1..256`, or `0` if unregistered). */
  cobol_serde_u32_t slot;
  /** @brief Dynamic array of typed parameter cells. */
  csrd_sql_cell_t *items;
  /** @brief Number of bound parameters. */
  size_t n_items;
  /** @brief Allocated capacity of `items`. */
  size_t cap_items;
};

/* ========================================================================= *
 * Internal Cross-Module Helper Prototypes (100% Enum-Returning)             *
 * ========================================================================= */

/**
 * @brief Maps a `cdd_c_error_t` status code to `cobol_serde_error_t`.
 *
 * @param[in] rc Upstream `c_cdd` status code.
 * @return Corresponding `cobol_serde_error_t` value.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_error_from_cdd(cdd_c_error_t rc);

/**
 * @brief Ensures `c_cdd` JSON DOM allocation hooks are bound to `csrd_*`.
 *
 * @return Always `COBOL_SERDE_OK`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_ensure_alloc_hooks(void);

/**
 * @brief Allocates `sz` bytes through the unified fault-injectable allocator.
 *
 * @param[in] sz Number of bytes to allocate (`>= 1`).
 * @param[out] out_ptr Receives allocated memory block on success.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_MEMORY`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_malloc(size_t sz,
                                                       void **out_ptr);

/**
 * @brief Zero-allocates `count * sz` bytes via the unified allocator.
 *
 * @param[in] count Element count (`>= 1`).
 * @param[in] sz Element byte size (`>= 1`).
 * @param[out] out_ptr Receives zeroed memory block on success.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_MEMORY`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_calloc(size_t count, size_t sz,
                                                       void **out_ptr);

/**
 * @brief Resizes an allocated block `ptr` to `new_sz` bytes.
 *
 * @param[in,out] ptr Existing pointer (or `NULL`).
 * @param[in] new_sz New byte size (`>= 1`).
 * @param[out] out_ptr Receives resized pointer on success.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_MEMORY`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_realloc(void *ptr,
                                                        size_t new_sz,
                                                        void **out_ptr);

/**
 * @brief Duplicates `len` bytes from `src` into a NUL-terminated heap string.
 *
 * @param[in] src Source character bytes (may be `NULL` when `len == 0`).
 * @param[in] len Number of bytes to copy.
 * @param[out] out_str Receives newly allocated NUL-terminated string.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_MEMORY`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_strndup(const char *src,
                                                        size_t len,
                                                        char **out_str);

/**
 * @brief Duplicates a NUL-terminated C string via `csrd_strndup`.
 *
 * @param[in] src NUL-terminated C string.
 * @param[out] out_str Receives newly allocated NUL-terminated copy.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_MEMORY`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_strdup(const char *src,
                                                       char **out_str);

/**
 * @brief Frees a heap pointer allocated by `csrd_*` (no-op if `NULL`).
 *
 * @param[in] ptr Heap block to release.
 * @return Always `COBOL_SERDE_OK`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_free(void *ptr);

/**
 * @brief Generates the next monotonically increasing handle generation ID.
 *
 * @param[out] out_gen Receives non-zero 32-bit generation counter.
 * @return Always `COBOL_SERDE_OK`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_next_generation(cobol_serde_u32_t *out_gen);

/**
 * @brief Wraps a `JSON_Value *` into a newly allocated `cobol_serde_val_t`.
 *
 * @param[in] raw Underlying `JSON_Value *` pointer.
 * @param[in] is_owned Non-zero if `val_free` should call `cdd_json_value_free`.
 * @param[out] out_val Receives allocated handle (if OOM and `is_owned`, frees
 * `raw`).
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_val_wrap(
    JSON_Value *raw, cobol_serde_i32_t is_owned, cobol_serde_val_t **out_val);

/**
 * @brief Validates a `cobol_serde_val_t` handle's pointer and magic tag.
 *
 * @param[in] val Handle to validate.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_HANDLE`, or
 * `STALE_HANDLE`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_val_check(const cobol_serde_val_t *val);

/**
 * @brief Validates a `cobol_serde_obj_t` handle's pointer and magic tag.
 *
 * @param[in] obj Handle to validate.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_HANDLE`, or
 * `STALE_HANDLE`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_obj_check(const cobol_serde_obj_t *obj);

/**
 * @brief Validates a `cobol_serde_arr_t` handle's pointer and magic tag.
 *
 * @param[in] arr Handle to validate.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_HANDLE`, or
 * `STALE_HANDLE`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_arr_check(const cobol_serde_arr_t *arr);

/**
 * @brief Allocates a new `cobol_serde_sql_params_t` handle.
 *
 * @param[out] out_params Receives newly allocated empty bind-parameter vector.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_MEMORY`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_sql_params_new(cobol_serde_sql_params_t **out_params);

/**
 * @brief Unpacks a COBOL wire scalar buffer into a `JSON_Value *` DOM node.
 *
 * @param[in] kind Scalar storage kind.
 * @param[in] bytes Raw COBOL field bytes.
 * @param[in] byte_len Byte length of `bytes`.
 * @param[in] digits Total numeric precision digits.
 * @param[in] scale Fractional scale digits.
 * @param[in] is_signed Non-zero if signed numeric.
 * @param[in] sign_mode Zoned sign mode.
 * @param[in] wire_opts Wire options (codepage, endianness, rounding).
 * @param[out] out_jval Receives newly allocated `JSON_Value *`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_wire_scalar_to_jval(
    cobol_serde_scalar_kind_t kind, const cobol_serde_u8_t *bytes,
    cobol_serde_u32_t byte_len, cobol_serde_u32_t digits,
    cobol_serde_u32_t scale, cobol_serde_i32_t is_signed,
    cobol_serde_i32_t sign_mode, const cobol_serde_wire_opts_t *wire_opts,
    JSON_Value **out_jval);

/**
 * @brief Packs a `JSON_Value *` DOM node into a COBOL wire scalar buffer.
 *
 * @param[in] jval Source `JSON_Value *` node.
 * @param[in] kind Target COBOL scalar storage kind.
 * @param[in] digits Total numeric precision digits.
 * @param[in] scale Fractional scale digits.
 * @param[in] is_signed Non-zero if signed numeric.
 * @param[in] sign_mode Zoned sign mode.
 * @param[in] wire_opts Wire options (codepage, endianness, rounding).
 * @param[out] out_bytes Destination wire field buffer.
 * @param[in] byte_cap Byte length/capacity of `out_bytes`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_wire_scalar_from_jval(
    const JSON_Value *jval, cobol_serde_scalar_kind_t kind,
    cobol_serde_u32_t digits, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, cobol_serde_i32_t sign_mode,
    const cobol_serde_wire_opts_t *wire_opts, cobol_serde_u8_t *out_bytes,
    cobol_serde_u32_t byte_cap);

/**
 * @brief Validates a single raw COBOL field against an array of level-88
 * ranges.
 *
 * @param[in] conds Array of level-88 condition descriptors.
 * @param[in] n_conds Number of descriptors in `conds`.
 * @param[in] kind Scalar wire kind of the field.
 * @param[in] bytes Raw field bytes.
 * @param[in] byte_len Byte length of `bytes`.
 * @param[in] scale Numeric fractional scale.
 * @param[in] is_signed Non-zero if signed numeric.
 * @param[in] sign_mode Zoned sign mode.
 * @param[in] wire_opts Effective wire encoding options.
 * @param[out] out_matched_idx Optional pointer receiving matched index.
 * @return `COBOL_SERDE_OK` if matched, or `COBOL_SERDE_ERR_ENUM_UNKNOWN`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_match_cond88(
    const csrd_cond88_range_t *conds, size_t n_conds,
    cobol_serde_scalar_kind_t kind, const cobol_serde_u8_t *bytes,
    cobol_serde_u32_t byte_len, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, cobol_serde_i32_t sign_mode,
    const cobol_serde_wire_opts_t *wire_opts, size_t *out_matched_idx);

/**
 * @brief Initializes a wire record buffer with codepage-appropriate spaces and
 * numeric zero representations (`COMP-3`, Zoned, `COMP`/`COMP-5`, `PIC N`).
 *
 * @param[in] th Parsed type handle.
 * @param[in] wo Effective wire options.
 * @param[out] buf Destination record buffer (`>= th->record_byte_size` bytes).
 * @return Always `COBOL_SERDE_OK`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_init_wire_rec(const cobol_serde_type_t *th,
                   const cobol_serde_wire_opts_t *wo, cobol_serde_u8_t *buf);

/**
 * @brief Notifies the legacy registry when a handle with `slot != 0` is freed
 * directly via `cobol_serde_*_free` so its slot is marked vacated.
 *
 * @param[in] kind Handle kind.
 * @param[in] slot Legacy slot (`1..256`).
 * @return Always `COBOL_SERDE_OK`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_legacy_vacate_slot(cobol_serde_handle_kind_t kind, cobol_serde_u32_t slot);

/**
 * @brief Internal implementation of `cobol_serde_slot_from_handle`.
 *
 * @param[in] kind Handle kind tag.
 * @param[in] handle Active opaque handle pointer.
 * @param[out] out_slot Receives 1-based slot index (`1..256`).
 * @param[out] out_gen Receives 32-bit generation counter.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_legacy_slot_register(
    cobol_serde_handle_kind_t kind, void *handle, cobol_serde_u32_t *out_slot,
    cobol_serde_u32_t *out_gen);

/**
 * @brief Internal implementation of `cobol_serde_handle_from_slot`.
 *
 * @param[in] kind Handle kind tag.
 * @param[in] slot 1-based slot index (`1..256`).
 * @param[in] gen Expected 32-bit generation counter.
 * @param[out] out_handle Receives validated opaque handle pointer.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_HANDLE`, or
 * `STALE_HANDLE`.
 */
COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_legacy_slot_lookup(cobol_serde_handle_kind_t kind, cobol_serde_u32_t slot,
                        cobol_serde_u32_t gen, void **out_handle);

#ifdef __cplusplus
}
#endif /* __cplusplus */

/** @} */

#endif /* COBOL_SERDE_INTERNAL_H */

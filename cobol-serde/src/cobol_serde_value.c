/**
 * @file cobol_serde_value.c
 * @brief Module B — `JSON_Value` constructors, handle lifecycle, magic+gen
 * guards, introspection, and lossless scalar/container extractors.
 * @ingroup cobol_serde_ffi
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <stdio.h>
#include <string.h>
/* clang-format on */

COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_val_check(const cobol_serde_val_t *val) {
  if (!val) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (val->magic == CSRD_FREED_MAGIC) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  if (val->magic != COBOL_SERDE_MAGIC_VAL || !val->raw) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_obj_check(const cobol_serde_obj_t *obj) {
  if (!obj) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (obj->magic == CSRD_FREED_MAGIC) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  if (obj->magic != COBOL_SERDE_MAGIC_OBJ || !obj->raw) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_arr_check(const cobol_serde_arr_t *arr) {
  if (!arr) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (arr->magic == CSRD_FREED_MAGIC) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  if (arr->magic != COBOL_SERDE_MAGIC_ARR || !arr->raw) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_val_wrap(
    JSON_Value *raw, cobol_serde_i32_t is_owned, cobol_serde_val_t **out_val) {
  cobol_serde_val_t *h = NULL;
  cobol_serde_error_t rc = csrd_calloc(1u, sizeof(*h), (void **)&h);
  if (rc != COBOL_SERDE_OK) {
    if (is_owned) {
      cdd_c_error_t frc = cdd_json_value_free(raw);
      rc = cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(frc));
    }
    return rc;
  }
  h->magic = COBOL_SERDE_MAGIC_VAL;
  rc = csrd_next_generation(&h->generation);
  h->slot = 0u;
  h->is_owned = is_owned;
  h->raw = raw;
  *out_val = h;
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_object(cobol_serde_val_t **out_val) {
  JSON_Value *raw = NULL;
  cdd_c_error_t crc;
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  crc = cdd_json_value_init_object(&raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_val_wrap(raw, 1, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_array(cobol_serde_val_t **out_val) {
  JSON_Value *raw = NULL;
  cdd_c_error_t crc;
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  crc = cdd_json_value_init_array(&raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_val_wrap(raw, 1, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_null(cobol_serde_val_t **out_val) {
  JSON_Value *raw = NULL;
  cdd_c_error_t crc;
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  crc = cdd_json_value_init_null(&raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_val_wrap(raw, 1, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_bool(cobol_serde_i32_t flag, cobol_serde_val_t **out_val) {
  JSON_Value *raw = NULL;
  cdd_c_error_t crc;
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  crc = cdd_json_value_init_boolean(flag ? 1 : 0, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_val_wrap(raw, 1, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_f64(double num, cobol_serde_val_t **out_val) {
  JSON_Value *raw = NULL;
  cdd_c_error_t crc;
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  crc = cdd_json_value_init_number(num, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_val_wrap(raw, 1, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_i64(cobol_serde_i64_t num, cobol_serde_val_t **out_val) {
  JSON_Value *raw = NULL;
  cdd_c_error_t crc;
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  crc = cdd_json_value_init_int64((int64_t)num, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_val_wrap(raw, 1, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_u64(cobol_serde_u64_t num, cobol_serde_val_t **out_val) {
  JSON_Value *raw = NULL;
  cdd_c_error_t crc;
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  crc = cdd_json_value_init_uint64((uint64_t)num, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_val_wrap(raw, 1, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_i128(const cobol_serde_i128_t *num,
                         cobol_serde_val_t **out_val) {
  JSON_Value *raw = NULL;
  cdd_int128_t cval;
  cdd_c_error_t crc;
  if (!num || !out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  cval.low = (uint64_t)num->low;
  cval.high = (int64_t)num->high;
  crc = cdd_json_value_init_int128(cval, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_val_wrap(raw, 1, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_u128(const cobol_serde_i128_t *num,
                         cobol_serde_val_t **out_val) {
  JSON_Value *raw = NULL;
  cdd_uint128_t cval;
  cdd_c_error_t crc;
  if (!num || !out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  cval.low = (uint64_t)num->low;
  cval.high = (uint64_t)num->high;
  crc = cdd_json_value_init_uint128(cval, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_val_wrap(raw, 1, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_decimal(const cobol_serde_decimal_t *dec,
                            cobol_serde_val_t **out_val) {
  char num_txt[48];
  cobol_serde_u32_t nlen = 0u;
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc;
  cdd_c_error_t crc;

  if (!dec || !out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  rc = cobol_serde_decimal_to_str(dec, num_txt, 47u, &nlen);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  num_txt[nlen] = '\0';
  rc = csrd_ensure_alloc_hooks();
  crc = cdd_json_parse_string(num_txt, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_keep_err(cobol_serde_error_from_cdd(crc), rc);
  }
  if (!raw->raw_num_str) {
    rc = csrd_strndup(num_txt, (size_t)nlen, &raw->raw_num_str);
    if (rc != COBOL_SERDE_OK) {
      cdd_c_error_t frc = cdd_json_value_free(raw);
      return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(frc));
    }
  }
  return csrd_val_wrap(raw, 1, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_bytes_str(const char *raw_bytes, cobol_serde_u32_t byte_len,
                              cobol_serde_val_t **out_val) {
  JSON_Value *raw = NULL;
  const char *src = raw_bytes ? raw_bytes : "";
  cdd_c_error_t crc;

  if (!out_val || (!raw_bytes && byte_len > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  crc = cdd_json_value_init_string_with_len(src, (size_t)byte_len, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_val_wrap(raw, 1, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_str(const char *str_buf, cobol_serde_u32_t str_len,
                        cobol_serde_i32_t trim_spaces,
                        cobol_serde_val_t **out_val) {
  size_t eff = (size_t)str_len;
  if (!out_val || (!str_buf && str_len > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (trim_spaces) {
    eff = 0u;
    while (eff < (size_t)str_len && str_buf[eff] != '\0') {
      eff++;
    }
    while (eff > 0u && str_buf[eff - 1u] == ' ') {
      eff--;
    }
  }
  return cobol_serde_val_new_bytes_str(str_buf, (cobol_serde_u32_t)eff,
                                       out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_free(cobol_serde_val_t *val) {
  cobol_serde_error_t rc = csrd_val_check(val);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (val->slot != 0u) {
    rc = csrd_legacy_vacate_slot(COBOL_SERDE_HDL_VAL, val->slot);
  }
  if (val->is_owned) {
    cdd_c_error_t frc = cdd_json_value_free(val->raw);
    rc = cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(frc));
  }
  val->magic = CSRD_FREED_MAGIC;
  val->raw = NULL;
  return cobol_serde_keep_err(rc, csrd_free(val));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_free(cobol_serde_obj_t *obj) {
  cobol_serde_error_t rc = csrd_obj_check(obj);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (obj->slot != 0u) {
    rc = csrd_legacy_vacate_slot(COBOL_SERDE_HDL_OBJ, obj->slot);
  }
  obj->magic = CSRD_FREED_MAGIC;
  obj->raw = NULL;
  return cobol_serde_keep_err(rc, csrd_free(obj));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_free(cobol_serde_arr_t *arr) {
  cobol_serde_error_t rc = csrd_arr_check(arr);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (arr->slot != 0u) {
    rc = csrd_legacy_vacate_slot(COBOL_SERDE_HDL_ARR, arr->slot);
  }
  arr->magic = CSRD_FREED_MAGIC;
  arr->raw = NULL;
  return cobol_serde_keep_err(rc, csrd_free(arr));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_deep_copy(const cobol_serde_val_t *val,
                          cobol_serde_val_t **out_copy) {
  JSON_Value *cloned = NULL;
  cobol_serde_error_t rc = csrd_val_check(val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_copy) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_copy = NULL;
  crc = cdd_json_value_deep_copy(val->raw, &cloned);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_val_wrap(cloned, 1, out_copy);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_equals(const cobol_serde_val_t *a, const cobol_serde_val_t *b,
                       cobol_serde_i32_t *out_eq) {
  int eq = 0;
  cobol_serde_error_t rc = csrd_val_check(a);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_val_check(b);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_eq) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  crc = cdd_json_value_equals(a->raw, b->raw, &eq);
  *out_eq = (cobol_serde_i32_t)eq;
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_type(const cobol_serde_val_t *val,
                         cobol_serde_json_type_t *out_type) {
  JSON_Value_Type jt = JSONError;
  cobol_serde_error_t rc = csrd_val_check(val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_type) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  crc = cdd_json_value_get_type(val->raw, &jt);
  *out_type = (cobol_serde_json_type_t)jt;
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_location(const cobol_serde_val_t *val,
                             cobol_serde_u32_t *out_line,
                             cobol_serde_u32_t *out_col,
                             cobol_serde_u32_t *out_offset) {
  size_t ln = 0u;
  size_t cl = 0u;
  size_t off = 0u;
  cobol_serde_error_t rc = csrd_val_check(val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_value_get_location(val->raw, &ln, &cl, &off);
  if (out_line) {
    *out_line = (cobol_serde_u32_t)ln;
  }
  if (out_col) {
    *out_col = (cobol_serde_u32_t)cl;
  }
  if (out_offset) {
    *out_offset = (cobol_serde_u32_t)off;
  }
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_bool(const cobol_serde_val_t *val,
                         cobol_serde_i32_t *out_bool) {
  int b = 0;
  cobol_serde_error_t rc = csrd_val_check(val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_bool) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (val->raw->type != JSONBoolean) {
    return COBOL_SERDE_ERR_TYPE_MISMATCH;
  }
  crc = cdd_json_value_get_boolean(val->raw, &b);
  *out_bool = (cobol_serde_i32_t)b;
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_f64(const cobol_serde_val_t *val, double *out_num) {
  cobol_serde_error_t rc = csrd_val_check(val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_num) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (val->raw->type != JSONNumber) {
    return COBOL_SERDE_ERR_TYPE_MISMATCH;
  }
  crc = cdd_json_value_get_number(val->raw, out_num);
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_i64(const cobol_serde_val_t *val,
                        cobol_serde_i64_t *out_num) {
  int64_t v = 0;
  cobol_serde_error_t rc = csrd_val_check(val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_num) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (val->raw->type != JSONNumber) {
    return COBOL_SERDE_ERR_TYPE_MISMATCH;
  }
  crc = cdd_json_value_get_int64(val->raw, &v);
  if (crc != CDD_C_SUCCESS) {
    return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
  }
  *out_num = (cobol_serde_i64_t)v;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_u64(const cobol_serde_val_t *val,
                        cobol_serde_u64_t *out_num) {
  uint64_t v = 0u;
  cobol_serde_error_t rc = csrd_val_check(val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_num) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (val->raw->type != JSONNumber) {
    return COBOL_SERDE_ERR_TYPE_MISMATCH;
  }
  crc = cdd_json_value_get_uint64(val->raw, &v);
  if (crc != CDD_C_SUCCESS) {
    return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
  }
  *out_num = (cobol_serde_u64_t)v;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_i128(const cobol_serde_val_t *val,
                         cobol_serde_i128_t *out_num) {
  cdd_int128_t v;
  cobol_serde_error_t rc = csrd_val_check(val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_num) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (val->raw->type != JSONNumber) {
    return COBOL_SERDE_ERR_TYPE_MISMATCH;
  }
  crc = cdd_json_value_get_int128(val->raw, &v);
  if (crc != CDD_C_SUCCESS) {
    return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
  }
  out_num->low = (cobol_serde_u64_t)v.low;
  out_num->high = (cobol_serde_i64_t)v.high;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_u128(const cobol_serde_val_t *val,
                         cobol_serde_i128_t *out_num) {
  cdd_uint128_t v;
  cobol_serde_error_t rc = csrd_val_check(val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_num) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (val->raw->type != JSONNumber) {
    return COBOL_SERDE_ERR_TYPE_MISMATCH;
  }
  crc = cdd_json_value_get_uint128(val->raw, &v);
  if (crc != CDD_C_SUCCESS) {
    return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
  }
  out_num->low = (cobol_serde_u64_t)v.low;
  out_num->high = (cobol_serde_i64_t)v.high;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_raw_num_str(const cobol_serde_val_t *val, char *out_buf,
                                cobol_serde_u32_t buf_cap,
                                cobol_serde_u32_t *out_len) {
  char *ser = NULL;
  cobol_serde_error_t rc = csrd_val_check(val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_len || (!out_buf && buf_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (val->raw->type != JSONNumber) {
    return COBOL_SERDE_ERR_TYPE_MISMATCH;
  }
  if (val->raw->raw_num_str) {
    return cobol_serde_cstr_to_picx(val->raw->raw_num_str, out_buf, buf_cap,
                                    out_len);
  }
  crc = cdd_json_serialize_to_string(val->raw, &ser);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  rc = cobol_serde_cstr_to_picx(ser, out_buf, buf_cap, out_len);
  crc = cdd_json_free_serialized_string(ser);
  return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(crc));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_decimal(const cobol_serde_val_t *val,
                            cobol_serde_decimal_t *out_dec) {
  char num_buf[64];
  cobol_serde_u32_t nlen = 0u;
  cobol_serde_error_t rc = csrd_val_check(val);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_dec) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (val->raw->type == JSONString) {
    return cobol_serde_decimal_from_str(
        val->raw->string_val, (cobol_serde_u32_t)val->raw->string_len, out_dec);
  }
  rc = cobol_serde_val_get_raw_num_str(
      val, num_buf, (cobol_serde_u32_t)sizeof(num_buf), &nlen);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  return cobol_serde_decimal_from_str(num_buf, nlen, out_dec);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_str(const cobol_serde_val_t *val, char *out_buf,
                        cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len) {
  cobol_serde_error_t rc = csrd_val_check(val);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_len || (!out_buf && buf_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (val->raw->type != JSONString) {
    return COBOL_SERDE_ERR_TYPE_MISMATCH;
  }
  return cobol_serde_bytes_to_picx(val->raw->string_val,
                                   (cobol_serde_u32_t)val->raw->string_len,
                                   out_buf, buf_cap, out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_str_len(const cobol_serde_val_t *val,
                            cobol_serde_u32_t *out_len) {
  size_t slen = 0u;
  cobol_serde_error_t rc = csrd_val_check(val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_len) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (val->raw->type != JSONString) {
    return COBOL_SERDE_ERR_TYPE_MISMATCH;
  }
  crc = cdd_json_value_get_string_len(val->raw, &slen);
  *out_len = (cobol_serde_u32_t)slen;
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_as_object(const cobol_serde_val_t *val,
                          cobol_serde_obj_t **out_obj) {
  JSON_Object *raw_obj = NULL;
  cobol_serde_obj_t *h = NULL;
  cobol_serde_error_t rc = csrd_val_check(val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_obj) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_obj = NULL;
  if (val->raw->type != JSONObject) {
    return COBOL_SERDE_ERR_TYPE_MISMATCH;
  }
  crc = cdd_json_value_get_object(val->raw, &raw_obj);
  rc = cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                            csrd_calloc(1u, sizeof(*h), (void **)&h));
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  h->magic = COBOL_SERDE_MAGIC_OBJ;
  rc = csrd_next_generation(&h->generation);
  h->slot = 0u;
  h->raw = raw_obj;
  *out_obj = h;
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_as_array(const cobol_serde_val_t *val,
                         cobol_serde_arr_t **out_arr) {
  JSON_Array *raw_arr = NULL;
  cobol_serde_arr_t *h = NULL;
  cobol_serde_error_t rc = csrd_val_check(val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_arr) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_arr = NULL;
  if (val->raw->type != JSONArray) {
    return COBOL_SERDE_ERR_TYPE_MISMATCH;
  }
  crc = cdd_json_value_get_array(val->raw, &raw_arr);
  rc = cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                            csrd_calloc(1u, sizeof(*h), (void **)&h));
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  h->magic = COBOL_SERDE_MAGIC_ARR;
  rc = csrd_next_generation(&h->generation);
  h->slot = 0u;
  h->raw = raw_arr;
  *out_arr = h;
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_to_val(const cobol_serde_obj_t *obj,
                       cobol_serde_val_t **out_val) {
  cobol_serde_error_t rc = csrd_obj_check(obj);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  return csrd_val_wrap(obj->raw->wrapping_value, 0, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_to_val(const cobol_serde_arr_t *arr,
                       cobol_serde_val_t **out_val) {
  cobol_serde_error_t rc = csrd_arr_check(arr);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  return csrd_val_wrap(arr->raw->wrapping_value, 0, out_val);
}

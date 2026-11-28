/**
 * @file cobol_serde_array.c
 * @brief Module D — `JSON_Array` ordered dynamic collection accessors and
 * mutators.
 * @ingroup cobol_serde_ffi
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <string.h>
/* clang-format on */

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_count(const cobol_serde_arr_t *arr,
                      cobol_serde_u32_t *out_count) {
  size_t cnt = 0u;
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_count) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  crc = cdd_json_array_get_count(arr->raw, &cnt);
  *out_count = (cobol_serde_u32_t)cnt;
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_val(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                        cobol_serde_val_t **out_val) {
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  if ((size_t)idx >= arr->raw->count) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  crc = cdd_json_array_get_value(arr->raw, (size_t)idx, &raw);
  return cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                              csrd_val_wrap(raw, 0, out_val));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_obj(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                        cobol_serde_obj_t **out_obj) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc;
  if (!out_obj) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_obj = NULL;
  rc = cobol_serde_arr_get_val(arr, idx, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_as_object(v, out_obj);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_arr(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                        cobol_serde_arr_t **out_child) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc;
  if (!out_child) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_child = NULL;
  rc = cobol_serde_arr_get_val(arr, idx, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_as_array(v, out_child);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_str(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                        char *out_buf, cobol_serde_u32_t buf_cap,
                        cobol_serde_u32_t *out_len) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_arr_get_val(arr, idx, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_str(v, out_buf, buf_cap, out_len);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_bool(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                         cobol_serde_i32_t *out_bool) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_arr_get_val(arr, idx, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_bool(v, out_bool);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_f64(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                        double *out_num) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_arr_get_val(arr, idx, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_f64(v, out_num);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_i64(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                        cobol_serde_i64_t *out_num) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_arr_get_val(arr, idx, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_i64(v, out_num);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_u64(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                        cobol_serde_u64_t *out_num) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_arr_get_val(arr, idx, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_u64(v, out_num);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_i128(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                         cobol_serde_i128_t *out_num) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_arr_get_val(arr, idx, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_i128(v, out_num);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_u128(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                         cobol_serde_i128_t *out_num) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_arr_get_val(arr, idx, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_u128(v, out_num);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_decimal(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                            cobol_serde_decimal_t *out_dec) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_arr_get_val(arr, idx, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_decimal(v, out_dec);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_val(cobol_serde_arr_t *arr,
                           const cobol_serde_val_t *val) {
  JSON_Value *cloned = NULL;
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_val_check(val);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_value_deep_copy(val->raw, &cloned);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  crc = cdd_json_array_append_value(arr->raw, cloned);
  if (crc != CDD_C_SUCCESS) {
    cdd_c_error_t frc = cdd_json_value_free(cloned);
    return cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                                cobol_serde_error_from_cdd(frc));
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_null(cobol_serde_arr_t *arr) {
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_array_append_null(arr->raw);
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_bool(cobol_serde_arr_t *arr, cobol_serde_i32_t flag) {
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_array_append_boolean(arr->raw, flag ? 1 : 0);
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_str(cobol_serde_arr_t *arr, const char *str_buf,
                           cobol_serde_u32_t str_len,
                           cobol_serde_i32_t trim_spaces) {
  cobol_serde_val_t *tmp = NULL;
  cobol_serde_error_t rc = csrd_arr_check(arr);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_new_str(str_buf, str_len, trim_spaces, &tmp);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_arr_append_val(arr, tmp);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(tmp));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_f64(cobol_serde_arr_t *arr, double num) {
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_array_append_number(arr->raw, num);
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_i64(cobol_serde_arr_t *arr, cobol_serde_i64_t num) {
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_array_append_int64(arr->raw, (int64_t)num);
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_u64(cobol_serde_arr_t *arr, cobol_serde_u64_t num) {
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_array_append_uint64(arr->raw, (uint64_t)num);
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_i128(cobol_serde_arr_t *arr,
                            const cobol_serde_i128_t *num) {
  cdd_int128_t cv;
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!num) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  cv.low = (uint64_t)num->low;
  cv.high = (int64_t)num->high;
  crc = cdd_json_array_append_int128(arr->raw, cv);
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_u128(cobol_serde_arr_t *arr,
                            const cobol_serde_i128_t *num) {
  cdd_uint128_t cv;
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!num) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  cv.low = (uint64_t)num->low;
  cv.high = (uint64_t)num->high;
  crc = cdd_json_array_append_uint128(arr->raw, cv);
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_decimal(cobol_serde_arr_t *arr,
                               const cobol_serde_decimal_t *dec) {
  cobol_serde_val_t *tmp = NULL;
  cobol_serde_error_t rc = csrd_arr_check(arr);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_new_decimal(dec, &tmp);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_arr_append_val(arr, tmp);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(tmp));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_insert_val(cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                           const cobol_serde_val_t *val) {
  JSON_Value *cloned = NULL;
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_val_check(val);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if ((size_t)idx > arr->raw->count) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  crc = cdd_json_value_deep_copy(val->raw, &cloned);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  crc = cdd_json_array_insert_value(arr->raw, (size_t)idx, cloned);
  if (crc != CDD_C_SUCCESS) {
    cdd_c_error_t frc = cdd_json_value_free(cloned);
    return cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                                cobol_serde_error_from_cdd(frc));
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_replace_val(cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                            const cobol_serde_val_t *val) {
  JSON_Value *cloned = NULL;
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_val_check(val);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if ((size_t)idx >= arr->raw->count) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  crc = cdd_json_value_deep_copy(val->raw, &cloned);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  crc = cdd_json_array_replace_value(arr->raw, (size_t)idx, cloned);
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_replace_null(cobol_serde_arr_t *arr, cobol_serde_u32_t idx) {
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if ((size_t)idx >= arr->raw->count) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  crc = cdd_json_array_replace_null(arr->raw, (size_t)idx);
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_replace_bool(cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                             cobol_serde_i32_t flag) {
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if ((size_t)idx >= arr->raw->count) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  crc = cdd_json_array_replace_boolean(arr->raw, (size_t)idx, flag ? 1 : 0);
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_replace_str(cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                            const char *str_buf, cobol_serde_u32_t str_len,
                            cobol_serde_i32_t trim_spaces) {
  cobol_serde_val_t *tmp = NULL;
  cobol_serde_error_t rc = csrd_arr_check(arr);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_new_str(str_buf, str_len, trim_spaces, &tmp);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_arr_replace_val(arr, idx, tmp);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(tmp));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_replace_f64(cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                            double num) {
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if ((size_t)idx >= arr->raw->count) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  crc = cdd_json_array_replace_number(arr->raw, (size_t)idx, num);
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_replace_i64(cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                            cobol_serde_i64_t num) {
  cobol_serde_val_t *tmp = NULL;
  cobol_serde_error_t rc = csrd_arr_check(arr);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_new_i64(num, &tmp);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_arr_replace_val(arr, idx, tmp);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(tmp));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_replace_decimal(cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                                const cobol_serde_decimal_t *dec) {
  cobol_serde_val_t *tmp = NULL;
  cobol_serde_error_t rc = csrd_arr_check(arr);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_new_decimal(dec, &tmp);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_arr_replace_val(arr, idx, tmp);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(tmp));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_remove(cobol_serde_arr_t *arr, cobol_serde_u32_t idx) {
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if ((size_t)idx >= arr->raw->count) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  crc = cdd_json_array_remove(arr->raw, (size_t)idx);
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_clear(cobol_serde_arr_t *arr) {
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_array_clear(arr->raw);
  return cobol_serde_error_from_cdd(crc);
}

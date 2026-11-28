/**
 * @file cobol_serde_object.c
 * @brief Module C — `JSON_Object` key-value inspection, mutation, and dot-path
 * operations.
 * @ingroup cobol_serde_ffi
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <string.h>
/* clang-format on */

/**
 * @brief Extracts a NUL-terminated key string from `(key, key_len)`.
 *
 * @param[in] key Space-padded or exact key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[out] out_cstr Receives newly allocated NUL-terminated key string.
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_key_dup(const char *key, cobol_serde_u32_t key_len, char **out_cstr) {
  if (!key) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  return cobol_serde_picx_to_cstr(key, key_len, 1, out_cstr);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_count(const cobol_serde_obj_t *obj,
                      cobol_serde_u32_t *out_count) {
  size_t cnt = 0u;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_count) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  crc = cdd_json_object_get_count(obj->raw, &cnt);
  *out_count = (cobol_serde_u32_t)cnt;
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_name_at(const cobol_serde_obj_t *obj, cobol_serde_u32_t idx,
                        char *out_buf, cobol_serde_u32_t buf_cap,
                        cobol_serde_u32_t *out_len) {
  const char *name = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_len || (!out_buf && buf_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if ((size_t)idx >= obj->raw->count) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  crc = cdd_json_object_get_name(obj->raw, (size_t)idx, &name);
  return cobol_serde_keep_err(
      cobol_serde_error_from_cdd(crc),
      cobol_serde_cstr_to_picx(name, out_buf, buf_cap, out_len));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_val_at(const cobol_serde_obj_t *obj, cobol_serde_u32_t idx,
                       cobol_serde_val_t **out_val) {
  JSON_Value *raw_val = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  if ((size_t)idx >= obj->raw->count) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  crc = cdd_json_object_get_value_at(obj->raw, (size_t)idx, &raw_val);
  return cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                              csrd_val_wrap(raw_val, 0, out_val));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_has(const cobol_serde_obj_t *obj, const char *key,
                    cobol_serde_u32_t key_len, cobol_serde_i32_t *out_has) {
  char *ckey = NULL;
  int has = 0;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_has) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = csrd_key_dup(key, key_len, &ckey);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_object_has_value(obj->raw, ckey, &has);
  *out_has = (cobol_serde_i32_t)has;
  return cobol_serde_keep_err(cobol_serde_error_from_cdd(crc), csrd_free(ckey));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_has_type(const cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len,
                         cobol_serde_json_type_t expected_type,
                         cobol_serde_i32_t *out_has) {
  char *ckey = NULL;
  int has = 0;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_has) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = csrd_key_dup(key, key_len, &ckey);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_object_has_value_of_type(obj->raw, ckey,
                                          (JSON_Value_Type)expected_type, &has);
  *out_has = (cobol_serde_i32_t)has;
  return cobol_serde_keep_err(cobol_serde_error_from_cdd(crc), csrd_free(ckey));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dothas(const cobol_serde_obj_t *obj, const char *path,
                       cobol_serde_u32_t path_len, cobol_serde_i32_t *out_has) {
  char *cpath = NULL;
  int has = 0;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_has) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = csrd_key_dup(path, path_len, &cpath);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_object_dothas_value(obj->raw, cpath, &has);
  *out_has = (cobol_serde_i32_t)has;
  return cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                              csrd_free(cpath));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_val(const cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len,
                        cobol_serde_val_t **out_val) {
  char *ckey = NULL;
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  rc = csrd_key_dup(key, key_len, &ckey);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_object_get_value(obj->raw, ckey, &raw);
  rc = cobol_serde_keep_err((crc == CDD_C_SUCCESS) ? COBOL_SERDE_OK
                                                   : COBOL_SERDE_ERR_NOT_FOUND,
                            csrd_free(ckey));
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  return csrd_val_wrap(raw, 0, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_obj(const cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len,
                        cobol_serde_obj_t **out_child) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc;
  if (!out_child) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_child = NULL;
  rc = cobol_serde_obj_get_val(obj, key, key_len, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_as_object(v, out_child);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_arr(const cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len,
                        cobol_serde_arr_t **out_arr) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc;
  if (!out_arr) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_arr = NULL;
  rc = cobol_serde_obj_get_val(obj, key, key_len, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_as_array(v, out_arr);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_str(const cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, char *out_buf,
                        cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_obj_get_val(obj, key, key_len, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_str(v, out_buf, buf_cap, out_len);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_bool(const cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len,
                         cobol_serde_i32_t *out_bool) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_obj_get_val(obj, key, key_len, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_bool(v, out_bool);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_f64(const cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, double *out_num) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_obj_get_val(obj, key, key_len, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_f64(v, out_num);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_i64(const cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, cobol_serde_i64_t *out_num) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_obj_get_val(obj, key, key_len, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_i64(v, out_num);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_u64(const cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, cobol_serde_u64_t *out_num) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_obj_get_val(obj, key, key_len, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_u64(v, out_num);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_i128(const cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len,
                         cobol_serde_i128_t *out_num) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_obj_get_val(obj, key, key_len, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_i128(v, out_num);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_u128(const cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len,
                         cobol_serde_i128_t *out_num) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_obj_get_val(obj, key, key_len, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_u128(v, out_num);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_decimal(const cobol_serde_obj_t *obj, const char *key,
                            cobol_serde_u32_t key_len,
                            cobol_serde_decimal_t *out_dec) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_obj_get_val(obj, key, key_len, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_decimal(v, out_dec);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

/**
 * @brief Transfers ownership of newly allocated `raw_val` into `obj[key]`.
 *
 * @param[in,out] obj Validated JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[in] raw_val Newly created `JSON_Value *` (freed on failure).
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_obj_put_raw(cobol_serde_obj_t *obj, const char *key,
                 cobol_serde_u32_t key_len, JSON_Value *raw_val) {
  char *ckey = NULL;
  cobol_serde_error_t rc = csrd_key_dup(key, key_len, &ckey);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    cdd_c_error_t frc = cdd_json_value_free(raw_val);
    return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(frc));
  }
  crc = cdd_json_object_set_value(obj->raw, ckey, raw_val);
  if (crc != CDD_C_SUCCESS) {
    cdd_c_error_t frc = cdd_json_value_free(raw_val);
    rc = cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                              cobol_serde_error_from_cdd(frc));
  }
  return cobol_serde_keep_err(rc, csrd_free(ckey));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_val(cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len,
                        const cobol_serde_val_t *val) {
  JSON_Value *cloned = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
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
  return csrd_obj_put_raw(obj, key, key_len, cloned);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_null(cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len) {
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_value_init_null(&raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_obj_put_raw(obj, key, key_len, raw);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_bool(cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len, cobol_serde_i32_t flag) {
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_value_init_boolean(flag ? 1 : 0, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_obj_put_raw(obj, key, key_len, raw);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_str(cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, const char *val_buf,
                        cobol_serde_u32_t val_len,
                        cobol_serde_i32_t trim_spaces) {
  cobol_serde_val_t *tmp = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_new_str(val_buf, val_len, trim_spaces, &tmp);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_obj_set_val(obj, key, key_len, tmp);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(tmp));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_str_raw(cobol_serde_obj_t *obj, const char *key,
                            cobol_serde_u32_t key_len, const char *raw_bytes,
                            cobol_serde_u32_t byte_len) {
  cobol_serde_val_t *tmp = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_new_bytes_str(raw_bytes, byte_len, &tmp);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_obj_set_val(obj, key, key_len, tmp);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(tmp));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_f64(cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, double num) {
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_value_init_number(num, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_obj_put_raw(obj, key, key_len, raw);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_i64(cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, cobol_serde_i64_t num) {
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_value_init_int64((int64_t)num, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_obj_put_raw(obj, key, key_len, raw);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_u64(cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, cobol_serde_u64_t num) {
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_value_init_uint64((uint64_t)num, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_obj_put_raw(obj, key, key_len, raw);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_i128(cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len,
                         const cobol_serde_i128_t *num) {
  cobol_serde_val_t *tmp = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_new_i128(num, &tmp);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_obj_set_val(obj, key, key_len, tmp);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(tmp));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_u128(cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len,
                         const cobol_serde_i128_t *num) {
  cobol_serde_val_t *tmp = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_new_u128(num, &tmp);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_obj_set_val(obj, key, key_len, tmp);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(tmp));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_decimal(cobol_serde_obj_t *obj, const char *key,
                            cobol_serde_u32_t key_len,
                            const cobol_serde_decimal_t *dec) {
  cobol_serde_val_t *tmp = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_new_decimal(dec, &tmp);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_obj_set_val(obj, key, key_len, tmp);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(tmp));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotget_val(const cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len,
                           cobol_serde_val_t **out_val) {
  char *cpath = NULL;
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  rc = csrd_key_dup(path, path_len, &cpath);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_object_dotget_value(obj->raw, cpath, &raw);
  rc = cobol_serde_keep_err((crc == CDD_C_SUCCESS) ? COBOL_SERDE_OK
                                                   : COBOL_SERDE_ERR_NOT_FOUND,
                            csrd_free(cpath));
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  return csrd_val_wrap(raw, 0, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotget_str(const cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len, char *out_buf,
                           cobol_serde_u32_t buf_cap,
                           cobol_serde_u32_t *out_len) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_obj_dotget_val(obj, path, path_len, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_str(v, out_buf, buf_cap, out_len);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotget_i64(const cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len,
                           cobol_serde_i64_t *out_num) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_obj_dotget_val(obj, path, path_len, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_i64(v, out_num);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotget_f64(const cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len, double *out_num) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_obj_dotget_val(obj, path, path_len, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_f64(v, out_num);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotget_bool(const cobol_serde_obj_t *obj, const char *path,
                            cobol_serde_u32_t path_len,
                            cobol_serde_i32_t *out_bool) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_obj_dotget_val(obj, path, path_len, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_bool(v, out_bool);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotget_decimal(const cobol_serde_obj_t *obj, const char *path,
                               cobol_serde_u32_t path_len,
                               cobol_serde_decimal_t *out_dec) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_obj_dotget_val(obj, path, path_len, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_get_decimal(v, out_dec);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

/**
 * @brief Transfers ownership of `raw_val` along dot-separated `path` in `obj`.
 *
 * @param[in,out] obj Validated JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @param[in] raw_val Newly created `JSON_Value *` (freed on failure).
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_obj_dotput_raw(cobol_serde_obj_t *obj, const char *path,
                    cobol_serde_u32_t path_len, JSON_Value *raw_val) {
  char *cpath = NULL;
  cobol_serde_error_t rc = csrd_key_dup(path, path_len, &cpath);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    cdd_c_error_t frc = cdd_json_value_free(raw_val);
    return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(frc));
  }
  crc = cdd_json_object_dotset_value(obj->raw, cpath, raw_val);
  if (crc != CDD_C_SUCCESS) {
    cdd_c_error_t frc = cdd_json_value_free(raw_val);
    rc = cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                              cobol_serde_error_from_cdd(frc));
  }
  return cobol_serde_keep_err(rc, csrd_free(cpath));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotset_val(cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len,
                           const cobol_serde_val_t *val) {
  JSON_Value *cloned = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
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
  return csrd_obj_dotput_raw(obj, path, path_len, cloned);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotset_null(cobol_serde_obj_t *obj, const char *path,
                            cobol_serde_u32_t path_len) {
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_value_init_null(&raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_obj_dotput_raw(obj, path, path_len, raw);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotset_bool(cobol_serde_obj_t *obj, const char *path,
                            cobol_serde_u32_t path_len,
                            cobol_serde_i32_t flag) {
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_value_init_boolean(flag ? 1 : 0, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_obj_dotput_raw(obj, path, path_len, raw);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotset_str(cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len, const char *val_buf,
                           cobol_serde_u32_t val_len,
                           cobol_serde_i32_t trim_spaces) {
  cobol_serde_val_t *tmp = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_new_str(val_buf, val_len, trim_spaces, &tmp);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_obj_dotset_val(obj, path, path_len, tmp);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(tmp));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotset_f64(cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len, double num) {
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_value_init_number(num, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_obj_dotput_raw(obj, path, path_len, raw);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotset_i64(cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len, cobol_serde_i64_t num) {
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_value_init_int64((int64_t)num, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_obj_dotput_raw(obj, path, path_len, raw);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotset_decimal(cobol_serde_obj_t *obj, const char *path,
                               cobol_serde_u32_t path_len,
                               const cobol_serde_decimal_t *dec) {
  cobol_serde_val_t *tmp = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_new_decimal(dec, &tmp);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_obj_dotset_val(obj, path, path_len, tmp);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(tmp));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_remove(cobol_serde_obj_t *obj, const char *key,
                       cobol_serde_u32_t key_len) {
  char *ckey = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_key_dup(key, key_len, &ckey);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_object_remove(obj->raw, ckey);
  rc = (crc == CDD_C_SUCCESS) ? COBOL_SERDE_OK : COBOL_SERDE_ERR_NOT_FOUND;
  return cobol_serde_keep_err(rc, csrd_free(ckey));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotremove(cobol_serde_obj_t *obj, const char *path,
                          cobol_serde_u32_t path_len) {
  char *cpath = NULL;
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_key_dup(path, path_len, &cpath);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_object_dotremove(obj->raw, cpath);
  rc = (crc == CDD_C_SUCCESS) ? COBOL_SERDE_OK : COBOL_SERDE_ERR_NOT_FOUND;
  return cobol_serde_keep_err(rc, csrd_free(cpath));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_clear(cobol_serde_obj_t *obj) {
  cobol_serde_error_t rc = csrd_obj_check(obj);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_object_clear(obj->raw);
  return cobol_serde_error_from_cdd(crc);
}

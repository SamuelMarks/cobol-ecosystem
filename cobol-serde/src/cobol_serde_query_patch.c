/**
 * @file cobol_serde_query_patch.c
 * @brief Module F — RFC 6901 JSON Pointer, RFC 9535 JSONPath, RFC 7396 Merge
 * Patch, and RFC 6902 JSON Patch (`apply` & `diff`).
 * @ingroup cobol_serde_ffi
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <string.h>
/* clang-format on */

/**
 * @brief Validates RFC 6901 JSON Pointer syntax (`""`, `"/..."`, or `"#/..."`).
 *
 * @param[in] ptr NUL-terminated JSON Pointer string.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_POINTER_SYNTAX`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_check_ptr_syntax(const char *ptr) {
  const char *p = ptr;
  if (p[0] == '#') {
    p++;
  }
  if (p[0] != '\0' && p[0] != '/') {
    return COBOL_SERDE_ERR_POINTER_SYNTAX;
  }
  while (*p != '\0') {
    if (*p == '~' && p[1] != '0' && p[1] != '1') {
      return COBOL_SERDE_ERR_POINTER_SYNTAX;
    }
    p++;
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ptr_escape(const char *tok_buf, cobol_serde_u32_t tok_len,
                       cobol_serde_i32_t trim_spaces, char *out_buf,
                       cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len) {
  char *ctok = NULL;
  char *ebuf = NULL;
  size_t esc_cap;
  cobol_serde_error_t rc;
  cdd_c_error_t crc;

  if (!out_len) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (!out_buf && buf_cap > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (!tok_buf && tok_len > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = cobol_serde_picx_to_cstr(tok_buf, tok_len, trim_spaces, &ctok);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  esc_cap = strlen(ctok) * 2u + 2u;
  rc = csrd_malloc(esc_cap, (void **)&ebuf);
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, csrd_free(ctok));
  }
  crc = cdd_json_pointer_escape(ctok, ebuf, esc_cap);
  rc = cobol_serde_keep_err(
      cobol_serde_error_from_cdd(crc),
      cobol_serde_cstr_to_picx(ebuf, out_buf, buf_cap, out_len));
  rc = cobol_serde_keep_err(rc, csrd_free(ebuf));
  return cobol_serde_keep_err(rc, csrd_free(ctok));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ptr_unescape(const char *tok_buf, cobol_serde_u32_t tok_len,
                         cobol_serde_i32_t trim_spaces, char *out_buf,
                         cobol_serde_u32_t buf_cap,
                         cobol_serde_u32_t *out_len) {
  char *ctok = NULL;
  char *unesc = NULL;
  size_t i;
  cobol_serde_error_t rc;
  cdd_c_error_t crc;

  if (!out_len) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (!out_buf && buf_cap > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (!tok_buf && tok_len > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = cobol_serde_picx_to_cstr(tok_buf, tok_len, trim_spaces, &ctok);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  for (i = 0u; ctok[i] != '\0'; i++) {
    if (ctok[i] == '~' && ctok[i + 1u] != '0' && ctok[i + 1u] != '1') {
      return cobol_serde_keep_err(COBOL_SERDE_ERR_POINTER_SYNTAX,
                                  csrd_free(ctok));
    }
  }
  crc = cdd_json_pointer_unescape(ctok, strlen(ctok), &unesc);
  rc = cobol_serde_error_from_cdd(crc);
  if (rc == COBOL_SERDE_OK) {
    rc = cobol_serde_cstr_to_picx(unesc, out_buf, buf_cap, out_len);
    crc = cdd_json_free_serialized_string(unesc);
    rc = cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(crc));
  }
  return cobol_serde_keep_err(rc, csrd_free(ctok));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ptr_get(const cobol_serde_val_t *root, const char *ptr_buf,
                    cobol_serde_u32_t ptr_len, cobol_serde_val_t **out_val) {
  char *cptr = NULL;
  const JSON_Value *found = NULL;
  cobol_serde_error_t rc = csrd_val_check(root);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_val || (!ptr_buf && ptr_len > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  rc = cobol_serde_picx_to_cstr(ptr_buf, ptr_len, 1, &cptr);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_check_ptr_syntax(cptr);
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, csrd_free(cptr));
  }
  crc = cdd_json_pointer_get(root->raw, cptr, &found);
  rc = cobol_serde_keep_err(cobol_serde_error_from_cdd(crc), csrd_free(cptr));
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  {
    JSON_Value *mut_view = NULL;
    memcpy(&mut_view, &found, sizeof(mut_view));
    return csrd_val_wrap(mut_view, 0, out_val);
  }
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ptr_set(cobol_serde_val_t *root, const char *ptr_buf,
                    cobol_serde_u32_t ptr_len, const cobol_serde_val_t *val) {
  char *cptr = NULL;
  JSON_Value *cloned = NULL;
  cobol_serde_error_t rc = csrd_val_check(root);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_val_check(val);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!ptr_buf || ptr_len == 0u) {
    return !ptr_buf ? COBOL_SERDE_ERR_NULL_POINTER
                    : COBOL_SERDE_ERR_POINTER_SYNTAX;
  }
  rc = cobol_serde_picx_to_cstr(ptr_buf, ptr_len, 1, &cptr);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_check_ptr_syntax(cptr);
  if (rc != COBOL_SERDE_OK || cptr[0] == '\0') {
    return cobol_serde_keep_err(COBOL_SERDE_ERR_POINTER_SYNTAX,
                                csrd_free(cptr));
  }
  crc = cdd_json_value_deep_copy(val->raw, &cloned);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                                csrd_free(cptr));
  }
  crc = cdd_json_pointer_set(root->raw, cptr, cloned);
  if (crc != CDD_C_SUCCESS) {
    cdd_c_error_t frc = cdd_json_value_free(cloned);
    rc = cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                              cobol_serde_error_from_cdd(frc));
  }
  return cobol_serde_keep_err(rc, csrd_free(cptr));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ptr_remove(cobol_serde_val_t *root, const char *ptr_buf,
                       cobol_serde_u32_t ptr_len) {
  char *cptr = NULL;
  cobol_serde_error_t rc = csrd_val_check(root);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!ptr_buf || ptr_len == 0u) {
    return !ptr_buf ? COBOL_SERDE_ERR_NULL_POINTER
                    : COBOL_SERDE_ERR_POINTER_SYNTAX;
  }
  rc = cobol_serde_picx_to_cstr(ptr_buf, ptr_len, 1, &cptr);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_check_ptr_syntax(cptr);
  if (rc != COBOL_SERDE_OK || cptr[0] == '\0') {
    return cobol_serde_keep_err(COBOL_SERDE_ERR_POINTER_SYNTAX,
                                csrd_free(cptr));
  }
  crc = cdd_json_pointer_remove(root->raw, cptr);
  rc = cobol_serde_error_from_cdd(crc);
  return cobol_serde_keep_err(rc, csrd_free(cptr));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_path_get(const cobol_serde_val_t *root, const char *path_buf,
                     cobol_serde_u32_t path_len, cobol_serde_val_t **out_val) {
  char *cpath = NULL;
  const JSON_Value *found = NULL;
  JSON_Value *mut_view = NULL;
  cobol_serde_error_t rc = csrd_val_check(root);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_val || !path_buf) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  rc = cobol_serde_picx_to_cstr(path_buf, path_len, 1, &cpath);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (cpath[0] != '$') {
    return cobol_serde_keep_err(COBOL_SERDE_ERR_JSONPATH_SYNTAX,
                                csrd_free(cpath));
  }
  crc = cdd_json_jsonpath_get(root->raw, cpath, &found);
  if (crc == CDD_C_ERROR_INVALID_ARGUMENT) {
    rc = COBOL_SERDE_ERR_JSONPATH_SYNTAX;
  } else {
    rc = cobol_serde_error_from_cdd(crc);
  }
  rc = cobol_serde_keep_err(rc, csrd_free(cpath));
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  memcpy(&mut_view, &found, sizeof(mut_view));
  return csrd_val_wrap(mut_view, 0, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_path_query(const cobol_serde_val_t *root, const char *path_buf,
                       cobol_serde_u32_t path_len,
                       cobol_serde_val_t **out_arr_val) {
  char *cpath = NULL;
  JSON_Value *arr = NULL;
  cobol_serde_error_t rc = csrd_val_check(root);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_arr_val || !path_buf) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_arr_val = NULL;
  rc = cobol_serde_picx_to_cstr(path_buf, path_len, 1, &cpath);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (cpath[0] != '$') {
    return cobol_serde_keep_err(COBOL_SERDE_ERR_JSONPATH_SYNTAX,
                                csrd_free(cpath));
  }
  crc = cdd_json_jsonpath_query(root->raw, cpath, &arr);
  if (crc == CDD_C_ERROR_INVALID_ARGUMENT) {
    rc = COBOL_SERDE_ERR_JSONPATH_SYNTAX;
  } else {
    rc = cobol_serde_error_from_cdd(crc);
  }
  rc = cobol_serde_keep_err(rc, csrd_free(cpath));
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  return csrd_val_wrap(arr, 1, out_arr_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_merge_patch(const cobol_serde_val_t *target,
                        const cobol_serde_val_t *patch,
                        cobol_serde_val_t **out_patched) {
  JSON_Value *res = NULL;
  cobol_serde_error_t rc = csrd_val_check(target);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_val_check(patch);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_patched) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_patched = NULL;
  crc = cdd_json_merge_patch(target->raw, patch->raw, &res);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_val_wrap(res, 1, out_patched);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_apply_patch(const cobol_serde_val_t *doc,
                        const cobol_serde_val_t *patch_arr,
                        cobol_serde_val_t **out_patched) {
  JSON_Value *res = NULL;
  cobol_serde_error_t rc = csrd_val_check(doc);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_val_check(patch_arr);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_patched) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_patched = NULL;
  if (patch_arr->raw->type != JSONArray) {
    return COBOL_SERDE_ERR_TYPE_MISMATCH;
  }
  crc = cdd_json_apply_patch(doc->raw, patch_arr->raw, &res);
  if (crc != CDD_C_SUCCESS) {
    return (crc == CDD_C_ERROR_MEMORY) ? COBOL_SERDE_ERR_MEMORY
                                       : COBOL_SERDE_ERR_PATCH_FAILED;
  }
  return csrd_val_wrap(res, 1, out_patched);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_diff_patch(const cobol_serde_val_t *src,
                       const cobol_serde_val_t *dst,
                       cobol_serde_val_t **out_patch_arr) {
  JSON_Value *res = NULL;
  cobol_serde_error_t rc = csrd_val_check(src);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_val_check(dst);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_patch_arr) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_patch_arr = NULL;
  crc = cdd_json_diff_patch(src->raw, dst->raw, &res);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_val_wrap(res, 1, out_patch_arr);
}

/**
 * @file cobol_serde_schema.c
 * @brief Module G — JSON Schema Draft 2020-12 / OpenAPI 3.2 runtime validation
 * and schema emission from Copybook type descriptors.
 * @ingroup cobol_serde_ffi
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <string.h>
/* clang-format on */

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_schema_validate(const cobol_serde_val_t *schema_val,
                            const cobol_serde_val_t *instance_val) {
  cobol_serde_error_t rc = csrd_val_check(schema_val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_val_check(instance_val);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_schema_validate(schema_val->raw, instance_val->raw);
  return (crc == CDD_C_SUCCESS) ? COBOL_SERDE_OK
                                : COBOL_SERDE_ERR_SCHEMA_INVALID;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_schema_validate_str(const char *schema_json,
                                cobol_serde_u32_t schema_len,
                                const char *instance_json,
                                cobol_serde_u32_t instance_len) {
  cobol_serde_val_t *sval = NULL;
  cobol_serde_val_t *ival = NULL;
  cobol_serde_error_t rc;
  if (!schema_json || !instance_json) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = cobol_serde_json_parse(schema_json, schema_len, 1, &sval, NULL);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_json_parse(instance_json, instance_len, 1, &ival, NULL);
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, cobol_serde_val_free(sval));
  }
  rc = cobol_serde_schema_validate(sval, ival);
  rc = cobol_serde_keep_err(rc, cobol_serde_val_free(ival));
  return cobol_serde_keep_err(rc, cobol_serde_val_free(sval));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_type_to_json_schema(const cobol_serde_type_t *type_hdl,
                                char *out_buf, cobol_serde_u32_t buf_cap,
                                cobol_serde_u32_t *out_len) {
  char *schema_txt = NULL;
  cdd_c_error_t crc;
  cobol_serde_error_t rc;
  if (!type_hdl) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (type_hdl->magic == CSRD_FREED_MAGIC) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  if (type_hdl->magic != COBOL_SERDE_MAGIC_TYPE) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (!out_len || (!out_buf && buf_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  crc = cdd_reflect_to_json_schema(&type_hdl->cdd_ti, &schema_txt);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  rc = cobol_serde_cstr_to_picx(schema_txt, out_buf, buf_cap, out_len);
  crc = c_cdd_do_free(schema_txt);
  return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(crc));
}

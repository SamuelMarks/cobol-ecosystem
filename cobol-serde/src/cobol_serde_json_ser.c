/**
 * @file cobol_serde_json_ser.c
 * @brief Module E — JSON serialization (Compact, Pretty, RFC 8785 JCS
 * Canonical) and NDJSON (JSON Lines) codecs.
 * @ingroup cobol_serde_ffi
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <stdio.h>
#include <string.h>
/* clang-format on */

/**
 * @brief Serializes a validated `JSON_Value *` into a heap string per `mode`.
 *
 * @param[in] raw Validated `JSON_Value *` tree.
 * @param[in] mode Formatting mode (`COMPACT`, `PRETTY`, `CANONICAL_JCS`).
 * @param[out] out_str Receives heap string (free via
 * `cdd_json_free_serialized_string`).
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_serialize_raw(
    const JSON_Value *raw, cobol_serde_ser_mode_t mode, char **out_str) {
  cdd_c_error_t crc;
  if (mode == COBOL_SERDE_SER_COMPACT) {
    crc = cdd_json_serialize_to_string(raw, out_str);
  } else if (mode == COBOL_SERDE_SER_PRETTY) {
    crc = cdd_json_serialize_to_string_pretty(raw, out_str);
  } else if (mode == COBOL_SERDE_SER_CANONICAL_JCS) {
    crc = cdd_json_serialize_to_string_canonical(raw, out_str);
  } else {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_json_serialized_size(const cobol_serde_val_t *val,
                                 cobol_serde_ser_mode_t mode,
                                 cobol_serde_u32_t *out_bytes) {
  char *ser = NULL;
  cobol_serde_error_t rc = csrd_val_check(val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_bytes) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = csrd_serialize_raw(val->raw, mode, &ser);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  *out_bytes = (cobol_serde_u32_t)strlen(ser);
  crc = cdd_json_free_serialized_string(ser);
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_json_serialize(const cobol_serde_val_t *val,
                           cobol_serde_ser_mode_t mode, char *out_buf,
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
  rc = csrd_serialize_raw(val->raw, mode, &ser);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_cstr_to_picx(ser, out_buf, buf_cap, out_len);
  crc = cdd_json_free_serialized_string(ser);
  return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(crc));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_json_serialize_file(const cobol_serde_val_t *val,
                                cobol_serde_i32_t pretty, const char *path_buf,
                                cobol_serde_u32_t path_len) {
  char *cpath = NULL;
  FILE *fp = NULL;
  cobol_serde_error_t rc = csrd_val_check(val);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!path_buf || path_len == 0u) {
    return !path_buf ? COBOL_SERDE_ERR_NULL_POINTER
                     : COBOL_SERDE_ERR_INVALID_ARG;
  }
  rc = cobol_serde_picx_to_cstr(path_buf, path_len, 1, &cpath);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  fp = fopen(cpath, "wb");
  if (!fp) {
    return cobol_serde_keep_err(COBOL_SERDE_ERR_IO, csrd_free(cpath));
  }
  crc = cdd_json_serialize_to_fp(val->raw, fp, pretty ? 1 : 0);
  fclose(fp);
  rc = cobol_serde_error_from_cdd(crc);
  return cobol_serde_keep_err(rc, csrd_free(cpath));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ndjson_parse_line(const char *line_buf, cobol_serde_u32_t line_len,
                              cobol_serde_val_t **out_val) {
  char *cline = NULL;
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc;
  cdd_c_error_t crc;
  if (!out_val || (!line_buf && line_len > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  rc = cobol_serde_picx_to_cstr(line_buf, line_len, 1, &cline);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_ndjson_parse_line(cline, &raw);
  rc = cobol_serde_keep_err(cobol_serde_error_from_cdd(crc), csrd_free(cline));
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  return csrd_val_wrap(raw, 1, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ndjson_parse_str(const char *ndjson_buf,
                             cobol_serde_u32_t ndjson_len,
                             cobol_serde_val_t **out_arr_val) {
  char *ctxt = NULL;
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc;
  cdd_c_error_t crc;
  if (!out_arr_val || (!ndjson_buf && ndjson_len > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_arr_val = NULL;
  rc = cobol_serde_picx_to_cstr(ndjson_buf, ndjson_len, 1, &ctxt);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_ndjson_parse_string(ctxt, &raw);
  rc = cobol_serde_keep_err(cobol_serde_error_from_cdd(crc), csrd_free(ctxt));
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  return csrd_val_wrap(raw, 1, out_arr_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ndjson_serialize(const cobol_serde_arr_t *arr, char *out_buf,
                             cobol_serde_u32_t buf_cap,
                             cobol_serde_u32_t *out_len) {
  char *ndj = NULL;
  cobol_serde_error_t rc = csrd_arr_check(arr);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_len || (!out_buf && buf_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  crc = cdd_json_ndjson_serialize_array(arr->raw, &ndj);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  rc = cobol_serde_cstr_to_picx(ndj, out_buf, buf_cap, out_len);
  crc = cdd_json_free_serialized_string(ndj);
  return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(crc));
}

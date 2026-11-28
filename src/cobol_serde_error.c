/**
 * @file cobol_serde_error.c
 * @brief Implementation of unified error mapping and diagnostic formatting.
 * @ingroup cobol_serde_error
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <string.h>
/* clang-format on */

/** @brief Canonical diagnostic descriptions indexed by `cobol_serde_error_t`.
 */
static const char *const k_csrd_err_msgs[] = {
    "COBOL_SERDE_OK: Success",
    "COBOL_SERDE_ERR_MEMORY: Out of memory",
    "COBOL_SERDE_ERR_INVALID_ARG: Invalid argument",
    "COBOL_SERDE_ERR_IO: File or stream I/O error",
    "COBOL_SERDE_ERR_SYSTEM: System error",
    "COBOL_SERDE_ERR_NOT_FOUND: Key, path, or element not found",
    "COBOL_SERDE_ERR_PARSE: Malformed input syntax",
    "COBOL_SERDE_ERR_NOT_SUPPORTED: Unsupported feature or selector",
    "COBOL_SERDE_ERR_TYPE_MISMATCH: Unexpected value type",
    "COBOL_SERDE_ERR_OUT_OF_BOUNDS: Index out of bounds",
    "COBOL_SERDE_ERR_DUP_KEY: Duplicate key or variant",
    "COBOL_SERDE_ERR_DEPTH_LIMIT: Maximum nesting depth exceeded",
    "COBOL_SERDE_ERR_SCHEMA_INVALID: Schema or validation constraint failed",
    "COBOL_SERDE_ERR_PATCH_FAILED: JSON Patch or Merge Patch failed",
    "COBOL_SERDE_ERR_POINTER_SYNTAX: Malformed RFC 6901 JSON Pointer",
    "COBOL_SERDE_ERR_JSONPATH_SYNTAX: Malformed RFC 9535 JSONPath expression",
    "COBOL_SERDE_ERR_PUSH_INCOMPLETE: Push parser input incomplete",
    "COBOL_SERDE_ERR_NUMERIC_OVERFLOW: Numeric range or precision overflow",
    "COBOL_SERDE_ERR_DECIMAL_SYNTAX: Invalid decimal, COMP-3, or Zoned byte",
    "COBOL_SERDE_ERR_DECIMAL_INEXACT: Rounding discarded non-zero digits",
    "COBOL_SERDE_ERR_CODEPAGE: Invalid UTF-8, UTF-16, or EBCDIC sequence",
    "COBOL_SERDE_ERR_TYPE_DEF_SYNTAX: Invalid Copybook or DDL syntax",
    "COBOL_SERDE_ERR_ENUM_UNKNOWN: Unknown enum variant or violated level-88",
    "COBOL_SERDE_ERR_SQL_SYNTAX: Invalid SQL literal, tuple, array, or DDL",
    "COBOL_SERDE_ERR_FORM_SYNTAX: Invalid x-www-form-urlencoded syntax",
    "COBOL_SERDE_ERR_NULL_VALUE: Non-nullable field received NULL",
    "COBOL_SERDE_ERR_NULL_POINTER: Required pointer argument is NULL",
    "COBOL_SERDE_ERR_INVALID_HANDLE: NULL or invalid handle magic tag",
    "COBOL_SERDE_ERR_STALE_HANDLE: Stale generation or borrowed handle free",
    "COBOL_SERDE_ERR_TRUNCATION: Output buffer truncated",
    "COBOL_SERDE_ERR_BUFFER_TOO_SMALL: Destination record buffer too small",
    "COBOL_SERDE_ERR_REGISTRY_FULL: Legacy handle slot table full",
    "COBOL_SERDE_ERR_INVALID_OPCODE: Unknown legacy dispatcher opcode"};

COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_error_from_cdd(cdd_c_error_t rc) {
  switch (rc) {
  case CDD_C_SUCCESS:
    return COBOL_SERDE_OK;
  case CDD_C_ERROR_MEMORY:
    return COBOL_SERDE_ERR_MEMORY;
  case CDD_C_ERROR_INVALID_ARGUMENT:
    return COBOL_SERDE_ERR_INVALID_ARG;
  case CDD_C_ERROR_IO:
    return COBOL_SERDE_ERR_IO;
  case CDD_C_ERROR_SYSTEM:
    return COBOL_SERDE_ERR_SYSTEM;
  case CDD_C_ERROR_NOT_FOUND:
    return COBOL_SERDE_ERR_NOT_FOUND;
  case CDD_C_ERROR_PARSE:
    return COBOL_SERDE_ERR_PARSE;
  default:
    return COBOL_SERDE_ERR_NOT_SUPPORTED;
  }
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_keep_err(cobol_serde_error_t primary, cobol_serde_error_t cleanup) {
  return (primary != COBOL_SERDE_OK) ? primary : cleanup;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_strerror(cobol_serde_error_t err, char *out_buf,
                     cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len) {
  int idx = (int)err;
  size_t count = sizeof(k_csrd_err_msgs) / sizeof(k_csrd_err_msgs[0]);
  const char *msg;

  if (idx < 0 || (size_t)idx >= count) {
    msg = "COBOL_SERDE_ERR_UNKNOWN: Unrecognized error code";
  } else {
    msg = k_csrd_err_msgs[idx];
  }
  return cobol_serde_cstr_to_picx(msg, out_buf, buf_cap, out_len);
}

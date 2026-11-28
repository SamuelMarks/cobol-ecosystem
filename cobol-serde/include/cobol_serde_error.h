/**
 * @file cobol_serde_error.h
 * @brief Single unified error enumeration and diagnostic formatting API for
 * cobol-serde across C89 and COBOL-60 through COBOL-2023.
 * @defgroup cobol_serde_error Unified Error Enum & Diagnostics
 * @{
 */

#ifndef COBOL_SERDE_ERROR_H
/** @brief Header guard for cobol_serde_error.h. */
#define COBOL_SERDE_ERROR_H

/* clang-format off */
#include "cobol_serde_export.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * @brief Single unified error enumeration for all cobol-serde operations.
 *
 * Codes `0..7` align 1:1 with `cdd_c_error_t`, followed by structured JSON,
 * decimal, codepage, Copybook, enum, SQL, form, handle, buffer, and legacy
 * dispatcher error discriminants (`8..32`).
 */
typedef enum cobol_serde_error {
  /** @brief Operation succeeded (`CDD_C_SUCCESS`). */
  COBOL_SERDE_OK = 0,
  /** @brief Out of memory (`CDD_C_ERROR_MEMORY`). */
  COBOL_SERDE_ERR_MEMORY = 1,
  /** @brief Invalid argument passed to function
     (`CDD_C_ERROR_INVALID_ARGUMENT`). */
  COBOL_SERDE_ERR_INVALID_ARG = 2,
  /** @brief File or stream I/O failure (`CDD_C_ERROR_IO`). */
  COBOL_SERDE_ERR_IO = 3,
  /** @brief System or OS-level failure (`CDD_C_ERROR_SYSTEM`). */
  COBOL_SERDE_ERR_SYSTEM = 4,
  /** @brief Requested key, path, element, or column not found
     (`CDD_C_ERROR_NOT_FOUND`). */
  COBOL_SERDE_ERR_NOT_FOUND = 5,
  /** @brief Malformed JSON or input syntax (`CDD_C_ERROR_PARSE`). */
  COBOL_SERDE_ERR_PARSE = 6,
  /** @brief Unsupported feature or selector (`CDD_C_ERROR_NOT_SUPPORTED`). */
  COBOL_SERDE_ERR_NOT_SUPPORTED = 7,
  /** @brief Unexpected JSON, SQL, or field value kind. */
  COBOL_SERDE_ERR_TYPE_MISMATCH = 8,
  /** @brief Array, object member, row, or column index `>= count`. */
  COBOL_SERDE_ERR_OUT_OF_BOUNDS = 9,
  /** @brief Duplicate JSON object key or duplicate column/enum variant. */
  COBOL_SERDE_ERR_DUP_KEY = 10,
  /** @brief Container nesting exceeds `max_depth`. */
  COBOL_SERDE_ERR_DEPTH_LIMIT = 11,
  /** @brief JSON Schema Draft 2020-12 or reflection constraint violation. */
  COBOL_SERDE_ERR_SCHEMA_INVALID = 12,
  /** @brief RFC 6902 `test` operation mismatch or invalid patch target. */
  COBOL_SERDE_ERR_PATCH_FAILED = 13,
  /** @brief Malformed RFC 6901 JSON Pointer syntax. */
  COBOL_SERDE_ERR_POINTER_SYNTAX = 14,
  /** @brief Malformed RFC 9535 JSONPath expression syntax. */
  COBOL_SERDE_ERR_JSONPATH_SYNTAX = 15,
  /** @brief Push parser finalized before a complete root JSON value arrived. */
  COBOL_SERDE_ERR_PUSH_INCOMPLETE = 16,
  /** @brief 64-bit, 128-bit, or 38-digit decimal range/precision overflow. */
  COBOL_SERDE_ERR_NUMERIC_OVERFLOW = 17,
  /** @brief Malformed decimal literal or invalid `COMP-3` BCD / Zoned byte. */
  COBOL_SERDE_ERR_DECIMAL_SYNTAX = 18,
  /** @brief Non-zero fractional digits discarded under `ERROR_IF_INEXACT`. */
  COBOL_SERDE_ERR_DECIMAL_INEXACT = 19,
  /** @brief Unmappable EBCDIC byte, unpaired UTF-16 surrogate, or bad UTF-8. */
  COBOL_SERDE_ERR_CODEPAGE = 20,
  /** @brief Invalid COBOL Copybook, TYPEDEF, CLASS-ID, or DDL descriptor
     syntax. */
  COBOL_SERDE_ERR_TYPE_DEF_SYNTAX = 21,
  /** @brief Unknown enum wire string/integer or violated level-88 condition. */
  COBOL_SERDE_ERR_ENUM_UNKNOWN = 22,
  /** @brief Malformed SQL literal, `VALUES` tuple, `ARRAY[...]` text, or DDL.
   */
  COBOL_SERDE_ERR_SQL_SYNTAX = 23,
  /** @brief Malformed `application/x-www-form-urlencoded` percent-encoding. */
  COBOL_SERDE_ERR_FORM_SYNTAX = 24,
  /** @brief Non-nullable COBOL scalar/field hydrated from JSON/SQL `NULL`. */
  COBOL_SERDE_ERR_NULL_VALUE = 25,
  /** @brief `NULL` passed for a required C pointer parameter. */
  COBOL_SERDE_ERR_NULL_POINTER = 26,
  /** @brief `NULL`, uninitialized, or wrong magic-tag opaque handle. */
  COBOL_SERDE_ERR_INVALID_HANDLE = 27,
  /** @brief Generation mismatch (use-after-free) or borrowed-handle free error.
   */
  COBOL_SERDE_ERR_STALE_HANDLE = 28,
  /** @brief Caller `PIC X` or `OCCURS` capacity smaller than output length. */
  COBOL_SERDE_ERR_TRUNCATION = 29,
  /** @brief Destination wire record buffer smaller than record byte length. */
  COBOL_SERDE_ERR_BUFFER_TOO_SMALL = 30,
  /** @brief Legacy 256-slot handle registry exhausted. */
  COBOL_SERDE_ERR_REGISTRY_FULL = 31,
  /** @brief Unknown `COMMAREA` or `DISPLAY` dispatcher operation code. */
  COBOL_SERDE_ERR_INVALID_OPCODE = 32
} cobol_serde_error_t;

/**
 * @brief Preserves the first non-OK error code across primary and cleanup
 * operations.
 *
 * @param[in] primary Primary operation status code.
 * @param[in] cleanup Cleanup operation status code.
 * @return `primary` when `primary != COBOL_SERDE_OK`, otherwise `cleanup`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_keep_err(cobol_serde_error_t primary, cobol_serde_error_t cleanup);

/**
 * @brief Copies a human-readable diagnostic name/description for `err` into a
 * space-padded COBOL `PIC X` buffer.
 *
 * @param[in] err Error code to describe.
 * @param[out] out_buf Destination character buffer space-padded to `buf_cap`.
 * @param[in] buf_cap Capacity of `out_buf` in bytes.
 * @param[out] out_len Receives exact unpadded byte length of the description.
 * @return `COBOL_SERDE_OK` on success, `COBOL_SERDE_ERR_TRUNCATION` if
 * `buf_cap` is smaller than `*out_len`, or `COBOL_SERDE_ERR_NULL_POINTER`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_strerror(cobol_serde_error_t err, char *out_buf,
                     cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len);

#ifdef __cplusplus
}
#endif /* __cplusplus */

/** @} */

#endif /* COBOL_SERDE_ERROR_H */

/**
 * @file test_abi_layout.c
 * @brief Verifies ABI byte sizes, field offsets, magic constants, and unified
 * error mapping across all 7 POD structs and 33 `cobol_serde_error_t` values.
 * @defgroup cobol_serde_tests_abi C89 ABI Layout & Error Enum Parity Suite
 * @{
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
/* clang-format on */

/** @brief Fails current test function if `cond` evaluates to zero. */
#define CSRD_CHECK(cond)                                                       \
  do {                                                                         \
    if (!(cond)) {                                                             \
      int io_rc =                                                              \
          fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);      \
      return (io_rc < 0) ? 2 : 1;                                              \
    }                                                                          \
  } while (0)

/**
 * @brief Verifies exact `sizeof` and `offsetof` of all 7 ABI-locked POD types.
 * @return `0` on success, non-zero on failure.
 */
static int test_pod_struct_layouts(void) {
  CSRD_CHECK(sizeof(cobol_serde_i8_t) == 1u);
  CSRD_CHECK(sizeof(cobol_serde_u8_t) == 1u);
  CSRD_CHECK(sizeof(cobol_serde_i16_t) == 2u);
  CSRD_CHECK(sizeof(cobol_serde_u16_t) == 2u);
  CSRD_CHECK(sizeof(cobol_serde_i32_t) == 4u);
  CSRD_CHECK(sizeof(cobol_serde_u32_t) == 4u);
  CSRD_CHECK(sizeof(cobol_serde_i64_t) == 8u);
  CSRD_CHECK(sizeof(cobol_serde_u64_t) == 8u);

  /* 1. cobol_serde_parse_opts_t (16 bytes) */
  CSRD_CHECK(sizeof(cobol_serde_parse_opts_t) == 16u);
  CSRD_CHECK(offsetof(cobol_serde_parse_opts_t, allow_comments) == 0u);
  CSRD_CHECK(offsetof(cobol_serde_parse_opts_t, allow_trailing_commas) == 4u);
  CSRD_CHECK(offsetof(cobol_serde_parse_opts_t, reject_duplicate_keys) == 8u);
  CSRD_CHECK(offsetof(cobol_serde_parse_opts_t, max_depth) == 12u);

  /* 2. cobol_serde_diag_t (24 bytes) */
  CSRD_CHECK(sizeof(cobol_serde_diag_t) == 24u);
  CSRD_CHECK(offsetof(cobol_serde_diag_t, err_code) == 0u);
  CSRD_CHECK(offsetof(cobol_serde_diag_t, line) == 4u);
  CSRD_CHECK(offsetof(cobol_serde_diag_t, column) == 8u);
  CSRD_CHECK(offsetof(cobol_serde_diag_t, byte_offset) == 12u);
  CSRD_CHECK(offsetof(cobol_serde_diag_t, detail_len) == 16u);
  CSRD_CHECK(offsetof(cobol_serde_diag_t, reserved) == 20u);

  /* 3. cobol_serde_i128_t (16 bytes) */
  CSRD_CHECK(sizeof(cobol_serde_i128_t) == 16u);
  CSRD_CHECK(offsetof(cobol_serde_i128_t, low) == 0u);
  CSRD_CHECK(offsetof(cobol_serde_i128_t, high) == 8u);

  /* 4. cobol_serde_decimal_t (44 bytes) */
  CSRD_CHECK(sizeof(cobol_serde_decimal_t) == 44u);
  CSRD_CHECK(offsetof(cobol_serde_decimal_t, sign) == 0u);
  CSRD_CHECK(offsetof(cobol_serde_decimal_t, precision) == 1u);
  CSRD_CHECK(offsetof(cobol_serde_decimal_t, scale) == 2u);
  CSRD_CHECK(offsetof(cobol_serde_decimal_t, flags) == 3u);
  CSRD_CHECK(offsetof(cobol_serde_decimal_t, digits) == 4u);
  CSRD_CHECK(offsetof(cobol_serde_decimal_t, reserved) == 42u);

  /* 5. cobol_serde_wire_opts_t (16 bytes) */
  CSRD_CHECK(sizeof(cobol_serde_wire_opts_t) == 16u);
  CSRD_CHECK(offsetof(cobol_serde_wire_opts_t, codepage) == 0u);
  CSRD_CHECK(offsetof(cobol_serde_wire_opts_t, big_endian) == 4u);
  CSRD_CHECK(offsetof(cobol_serde_wire_opts_t, round_mode) == 8u);
  CSRD_CHECK(offsetof(cobol_serde_wire_opts_t, naming_case) == 12u);

  /* 6. cobol_serde_type_info_t (16 bytes) */
  CSRD_CHECK(sizeof(cobol_serde_type_info_t) == 16u);
  CSRD_CHECK(offsetof(cobol_serde_type_info_t, record_byte_size) == 0u);
  CSRD_CHECK(offsetof(cobol_serde_type_info_t, field_count) == 4u);
  CSRD_CHECK(offsetof(cobol_serde_type_info_t, occurs_max) == 8u);
  CSRD_CHECK(offsetof(cobol_serde_type_info_t, flags) == 12u);

  /* 7. cobol_serde_commarea_t (1088 bytes) */
  CSRD_CHECK(sizeof(cobol_serde_commarea_t) ==
             (size_t)COBOL_SERDE_COMMAREA_BYTE_SIZE);
  CSRD_CHECK(COBOL_SERDE_COMMAREA_BYTE_SIZE == 1088);
  CSRD_CHECK(COBOL_SERDE_DISPLAY_CA_BYTE_SIZE == 1152);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, opcode) == 0u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, status) == 4u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, handle_slot) == 8u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, handle_gen) == 12u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, aux_slot) == 16u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, aux_gen) == 20u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, arg_i32) == 24u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, arg2_i32) == 28u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, out_slot) == 32u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, out_gen) == 36u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, in_len) == 40u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, out_len) == 44u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, val_i64) == 48u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, slice_offset) == 56u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, total_len) == 60u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, in_buf) == 64u);
  CSRD_CHECK(offsetof(cobol_serde_commarea_t, out_buf) == 576u);

  /* Magic constants */
  CSRD_CHECK(COBOL_SERDE_MAGIC_VAL == 0x4353564Cu);
  CSRD_CHECK(COBOL_SERDE_MAGIC_OBJ == 0x43534F42u);
  CSRD_CHECK(COBOL_SERDE_MAGIC_ARR == 0x43534152u);
  CSRD_CHECK(COBOL_SERDE_MAGIC_PUSH == 0x43535053u);
  CSRD_CHECK(COBOL_SERDE_MAGIC_TYPE == 0x43535459u);
  CSRD_CHECK(COBOL_SERDE_MAGIC_ENUM == 0x4353454Eu);
  CSRD_CHECK(COBOL_SERDE_MAGIC_SQL_ROW == 0x43535257u);
  CSRD_CHECK(COBOL_SERDE_MAGIC_SQL_ROWSET == 0x43535253u);
  CSRD_CHECK(COBOL_SERDE_MAGIC_SQL_PARAMS == 0x4353504Du);
  return 0;
}

/**
 * @brief Verifies all 33 `cobol_serde_error_t` constants, `error_from_cdd`,
 * `keep_err`, and `strerror` branches.
 * @return `0` on success, non-zero on failure.
 */
static int test_error_enum_and_diagnostics(void) {
  char buf[128];
  char tiny[8];
  cobol_serde_u32_t len = 0u;
  cobol_serde_error_t rc;
  int code;

  CSRD_CHECK((int)COBOL_SERDE_OK == 0);
  CSRD_CHECK((int)COBOL_SERDE_ERR_MEMORY == 1);
  CSRD_CHECK((int)COBOL_SERDE_ERR_INVALID_ARG == 2);
  CSRD_CHECK((int)COBOL_SERDE_ERR_IO == 3);
  CSRD_CHECK((int)COBOL_SERDE_ERR_SYSTEM == 4);
  CSRD_CHECK((int)COBOL_SERDE_ERR_NOT_FOUND == 5);
  CSRD_CHECK((int)COBOL_SERDE_ERR_PARSE == 6);
  CSRD_CHECK((int)COBOL_SERDE_ERR_NOT_SUPPORTED == 7);
  CSRD_CHECK((int)COBOL_SERDE_ERR_TYPE_MISMATCH == 8);
  CSRD_CHECK((int)COBOL_SERDE_ERR_OUT_OF_BOUNDS == 9);
  CSRD_CHECK((int)COBOL_SERDE_ERR_DUP_KEY == 10);
  CSRD_CHECK((int)COBOL_SERDE_ERR_DEPTH_LIMIT == 11);
  CSRD_CHECK((int)COBOL_SERDE_ERR_SCHEMA_INVALID == 12);
  CSRD_CHECK((int)COBOL_SERDE_ERR_PATCH_FAILED == 13);
  CSRD_CHECK((int)COBOL_SERDE_ERR_POINTER_SYNTAX == 14);
  CSRD_CHECK((int)COBOL_SERDE_ERR_JSONPATH_SYNTAX == 15);
  CSRD_CHECK((int)COBOL_SERDE_ERR_PUSH_INCOMPLETE == 16);
  CSRD_CHECK((int)COBOL_SERDE_ERR_NUMERIC_OVERFLOW == 17);
  CSRD_CHECK((int)COBOL_SERDE_ERR_DECIMAL_SYNTAX == 18);
  CSRD_CHECK((int)COBOL_SERDE_ERR_DECIMAL_INEXACT == 19);
  CSRD_CHECK((int)COBOL_SERDE_ERR_CODEPAGE == 20);
  CSRD_CHECK((int)COBOL_SERDE_ERR_TYPE_DEF_SYNTAX == 21);
  CSRD_CHECK((int)COBOL_SERDE_ERR_ENUM_UNKNOWN == 22);
  CSRD_CHECK((int)COBOL_SERDE_ERR_SQL_SYNTAX == 23);
  CSRD_CHECK((int)COBOL_SERDE_ERR_FORM_SYNTAX == 24);
  CSRD_CHECK((int)COBOL_SERDE_ERR_NULL_VALUE == 25);
  CSRD_CHECK((int)COBOL_SERDE_ERR_NULL_POINTER == 26);
  CSRD_CHECK((int)COBOL_SERDE_ERR_INVALID_HANDLE == 27);
  CSRD_CHECK((int)COBOL_SERDE_ERR_STALE_HANDLE == 28);
  CSRD_CHECK((int)COBOL_SERDE_ERR_TRUNCATION == 29);
  CSRD_CHECK((int)COBOL_SERDE_ERR_BUFFER_TOO_SMALL == 30);
  CSRD_CHECK((int)COBOL_SERDE_ERR_REGISTRY_FULL == 31);
  CSRD_CHECK((int)COBOL_SERDE_ERR_INVALID_OPCODE == 32);

  /* cobol_serde_error_from_cdd exhaustive switch coverage */
  CSRD_CHECK(cobol_serde_error_from_cdd(CDD_C_SUCCESS) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_error_from_cdd(CDD_C_ERROR_MEMORY) ==
             COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_error_from_cdd(CDD_C_ERROR_INVALID_ARGUMENT) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_error_from_cdd(CDD_C_ERROR_IO) == COBOL_SERDE_ERR_IO);
  CSRD_CHECK(cobol_serde_error_from_cdd(CDD_C_ERROR_SYSTEM) ==
             COBOL_SERDE_ERR_SYSTEM);
  CSRD_CHECK(cobol_serde_error_from_cdd(CDD_C_ERROR_NOT_FOUND) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_error_from_cdd(CDD_C_ERROR_PARSE) ==
             COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_error_from_cdd((cdd_c_error_t)999) ==
             COBOL_SERDE_ERR_NOT_SUPPORTED);

  /* cobol_serde_keep_err */
  CSRD_CHECK(cobol_serde_keep_err(COBOL_SERDE_OK, COBOL_SERDE_OK) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_keep_err(COBOL_SERDE_OK, COBOL_SERDE_ERR_IO) ==
             COBOL_SERDE_ERR_IO);
  CSRD_CHECK(cobol_serde_keep_err(COBOL_SERDE_ERR_PARSE, COBOL_SERDE_ERR_IO) ==
             COBOL_SERDE_ERR_PARSE);

  /* cobol_serde_strerror across 0..32 + negative + out-of-bounds + truncate */
  for (code = 0; code <= 32; code++) {
    rc = cobol_serde_strerror((cobol_serde_error_t)code, buf,
                              (cobol_serde_u32_t)sizeof(buf), &len);
    CSRD_CHECK(rc == COBOL_SERDE_OK);
    CSRD_CHECK(len > 10u && len < (cobol_serde_u32_t)sizeof(buf));
    CSRD_CHECK(buf[sizeof(buf) - 1u] == ' ');
  }

  rc = cobol_serde_strerror((cobol_serde_error_t)-5, buf,
                            (cobol_serde_u32_t)sizeof(buf), &len);
  CSRD_CHECK(rc == COBOL_SERDE_OK);
  CSRD_CHECK(memcmp(buf, "COBOL_SERDE_ERR_UNKNOWN:", 24u) == 0);

  rc = cobol_serde_strerror((cobol_serde_error_t)999, buf,
                            (cobol_serde_u32_t)sizeof(buf), &len);
  CSRD_CHECK(rc == COBOL_SERDE_OK);
  CSRD_CHECK(memcmp(buf, "COBOL_SERDE_ERR_UNKNOWN:", 24u) == 0);

  rc = cobol_serde_strerror(COBOL_SERDE_ERR_MEMORY, tiny,
                            (cobol_serde_u32_t)sizeof(tiny), &len);
  CSRD_CHECK(rc == COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(len > (cobol_serde_u32_t)sizeof(tiny));
  CSRD_CHECK(memcmp(tiny, "COBOL_SE", 8u) == 0);

  rc = cobol_serde_strerror(COBOL_SERDE_OK, NULL, 10u, &len);
  CSRD_CHECK(rc == COBOL_SERDE_ERR_NULL_POINTER);
  return 0;
}

/**
 * @brief Entry point for C89 ABI layout and error enum test suite.
 * @return `0` on full pass, non-zero on failure.
 */
int main(void) {
  int rc = test_pod_struct_layouts();
  if (rc != 0) {
    return rc;
  }
  rc = test_error_enum_and_diagnostics();
  if (rc != 0) {
    return rc;
  }
  rc = puts("PASS: test_abi_layout");
  return (rc < 0) ? 1 : 0;
}

/** @} */

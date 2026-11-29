/**
 * @file test_record_json_form_serde.c
 * @brief Unit tests for Module J: Fixed/Free/Auto Copybook, `TYPEDEF`,
 * `CLASS-ID`, and `DCLGEN` parsing; all wire scalar kinds; single `01` record
 * <-> JSON (`JSON_Value` & text with null indicators); `OCCURS` & ODO record
 * arrays <-> `JSONArray` & NDJSON; standalone scalar & scalar array <-> JSON;
 * in-place RFC 6902/7396 record patching; `type_to_json_schema`; form-urlenc
 * roundtrips; handle/buffer guards; and deterministic OOM countdown sweeps.
 * @defgroup cobol_serde_tests_record Record, Array, Scalar & Form Serde Suite
 * @{
 */

/* clang-format off */
#include "cobol_serde_internal.h"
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
 * @brief Exercises all 11 scalar wire kinds (`STR`, `NATIONAL`, `UTF8`, `BLOB`,
 * `BOOL`, `F64`, `I32`, `I64`, `COMP`, `COMP3`, `ZONED`) in both directions,
 * scalar arrays, `csrd_match_cond88`, error edges, and OOM sweeps.
 * @return `0` on success, non-zero on failure.
 */
static int test_all_wire_scalars_and_cond88(void) {
  cobol_serde_wire_opts_t wo;
  cobol_serde_u8_t sbuf[64];
  char jbuf[256];
  cobol_serde_u32_t jlen = 0u;
  cobol_serde_u32_t cnt = 0u;
  cobol_serde_i32_t step;
  size_t midx = 0u;

  /* Guard checks on scalar_to_json_str & scalar_from_json_str */
  CSRD_CHECK(cobol_serde_scalar_to_json_str(
                 COBOL_SERDE_SCALAR_STR, NULL, 2u, 0u, 0u, 0, NULL, jbuf, 64u,
                 &jlen) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_STR, sbuf, 2u,
                                            0u, 0u, 0, NULL, jbuf, 64u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_STR, sbuf, 2u,
                                            0u, 0u, 0, NULL, NULL, 4u, &jlen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  memcpy(sbuf, "HI", 2u);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_STR, sbuf, 2u,
                                            0u, 0u, 0, NULL, NULL, 0u, &jlen) ==
             COBOL_SERDE_ERR_TRUNCATION);

  CSRD_CHECK(cobol_serde_scalar_from_json_str(NULL, 4u, COBOL_SERDE_SCALAR_STR,
                                              0u, 0u, 0, NULL, sbuf, 4u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"A\"", 3u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, NULL,
                 4u) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "{bad", 4u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, sbuf,
                 4u) == COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "null", 4u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, sbuf,
                 4u) == COBOL_SERDE_ERR_NULL_VALUE);

  /* UTF-8 & NATIONAL (UTF16LE, UTF16BE, big_endian=0/1) & invalid UTF-8 */
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "123", 3u, COBOL_SERDE_SCALAR_UTF8, 0u, 0u, 0, NULL, sbuf,
                 4u) == COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"U8\"", 4u, COBOL_SERDE_SCALAR_UTF8, 0u, 0u, 0, NULL, sbuf,
                 4u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_UTF8, sbuf, 4u,
                                            0u, 0u, 0, NULL, jbuf, 64u,
                                            &jlen) == COBOL_SERDE_OK);
  sbuf[0] = 0xFFu;
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_UTF8, sbuf, 1u,
                                            0u, 0u, 0, NULL, jbuf, 64u,
                                            &jlen) == COBOL_SERDE_ERR_CODEPAGE);

  CSRD_CHECK(cobol_serde_wire_opts_default(&wo) == COBOL_SERDE_OK);
  wo.big_endian = 0;
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"AB\"", 4u, COBOL_SERDE_SCALAR_NATIONAL, 0u, 0u, 0, &wo,
                 sbuf, 4u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_NATIONAL, sbuf,
                                            4u, 0u, 0u, 0, &wo, jbuf, 64u,
                                            &jlen) == COBOL_SERDE_OK);
  wo.big_endian = 1;
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"AB\"", 4u, COBOL_SERDE_SCALAR_NATIONAL, 0u, 0u, 0, &wo,
                 sbuf, 4u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_NATIONAL, sbuf,
                                            4u, 0u, 0u, 0, &wo, jbuf, 64u,
                                            &jlen) == COBOL_SERDE_OK);
  wo.codepage = (cobol_serde_i32_t)COBOL_SERDE_CP_UTF16BE;
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"AB\"", 4u, COBOL_SERDE_SCALAR_NATIONAL, 0u, 0u, 0, &wo,
                 sbuf, 4u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_NATIONAL, sbuf,
                                            4u, 0u, 0u, 0, &wo, jbuf, 64u,
                                            &jlen) == COBOL_SERDE_OK);
  wo.codepage = (cobol_serde_i32_t)COBOL_SERDE_CP_UTF16LE;
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"AB\"", 4u, COBOL_SERDE_SCALAR_NATIONAL, 0u, 0u, 0, &wo,
                 sbuf, 4u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_NATIONAL, sbuf,
                                            4u, 0u, 0u, 0, &wo, jbuf, 64u,
                                            &jlen) == COBOL_SERDE_OK);

  /* SCALAR_BLOB: hex encode/decode + all hex digit & error branches */
  sbuf[0] = 0xABu;
  sbuf[1] = 0x09u;
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_BLOB, sbuf, 2u,
                                            0u, 0u, 0, NULL, jbuf, 64u,
                                            &jlen) == COBOL_SERDE_OK &&
             memcmp(jbuf, "\"ab09\"", 6u) == 0);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "123", 3u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, sbuf,
                 4u) == COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"abc\"", 5u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, sbuf,
                 4u) == COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"010203\"", 8u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL,
                 sbuf, 2u) == COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"09afAF\"", 8u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL,
                 sbuf, 3u) == COBOL_SERDE_OK);
  CSRD_CHECK(sbuf[0] == 0x09u && sbuf[1] == 0xAFu && sbuf[2] == 0xAFu);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"/0\"", 4u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, sbuf,
                 2u) == COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"G0\"", 4u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, sbuf,
                 2u) == COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"g0\"", 4u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, sbuf,
                 2u) == COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"0/\"", 4u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, sbuf,
                 2u) == COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"0G\"", 4u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, sbuf,
                 2u) == COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"0g\"", 4u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, sbuf,
                 2u) == COBOL_SERDE_ERR_PARSE);

  /* SCALAR_BOOL: all 8 false/true wire bytes & JSON boolean/string inputs */
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_BOOL, sbuf, 0u,
                                            0u, 0u, 0, NULL, jbuf, 64u,
                                            &jlen) == COBOL_SERDE_OK &&
             memcmp(jbuf, "false", 5u) == 0);
  {
    static const cobol_serde_u8_t k_fbytes[8] = {0u,    '0', 0xF0u, ' ',
                                                 0x40u, 'N', 'n',   1u};
    size_t bi;
    for (bi = 0u; bi < 8u; bi++) {
      sbuf[0] = k_fbytes[bi];
      CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_BOOL, sbuf,
                                                1u, 0u, 0u, 0, NULL, jbuf, 64u,
                                                &jlen) == COBOL_SERDE_OK);
    }
  }
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "true", 4u, COBOL_SERDE_SCALAR_BOOL, 0u, 0u, 0, NULL, sbuf,
                 1u) == COBOL_SERDE_OK &&
             sbuf[0] == 1u);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "false", 5u, COBOL_SERDE_SCALAR_BOOL, 0u, 0u, 0, NULL, sbuf,
                 1u) == COBOL_SERDE_OK &&
             sbuf[0] == 0u);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"true\"", 6u, COBOL_SERDE_SCALAR_BOOL, 0u, 0u, 0, NULL, sbuf,
                 1u) == COBOL_SERDE_OK &&
             sbuf[0] == 1u);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"1\"", 3u, COBOL_SERDE_SCALAR_BOOL, 0u, 0u, 0, NULL, sbuf,
                 1u) == COBOL_SERDE_OK &&
             sbuf[0] == 1u);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"Y\"", 3u, COBOL_SERDE_SCALAR_BOOL, 0u, 0u, 0, NULL, sbuf,
                 1u) == COBOL_SERDE_OK &&
             sbuf[0] == 1u);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"no\"", 4u, COBOL_SERDE_SCALAR_BOOL, 0u, 0u, 0, NULL, sbuf,
                 1u) == COBOL_SERDE_OK &&
             sbuf[0] == 0u);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "123", 3u, COBOL_SERDE_SCALAR_BOOL, 0u, 0u, 0, NULL, sbuf,
                 1u) == COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "true", 4u, COBOL_SERDE_SCALAR_BOOL, 0u, 0u, 0, NULL, sbuf,
                 0u) == COBOL_SERDE_ERR_BUFFER_TOO_SMALL);

  /* SCALAR_F64: 4B float, 8B double, 2B invalid, string & type mismatch */
  CSRD_CHECK(cobol_serde_scalar_from_json_str("1.5", 3u, COBOL_SERDE_SCALAR_F64,
                                              0u, 0u, 1, NULL, sbuf,
                                              4u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_F64, sbuf, 4u,
                                            0u, 0u, 1, NULL, jbuf, 64u,
                                            &jlen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"2.25\"", 6u, COBOL_SERDE_SCALAR_F64, 0u, 0u, 1, NULL, sbuf,
                 8u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_F64, sbuf, 8u,
                                            0u, 0u, 1, NULL, jbuf, 64u,
                                            &jlen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(
                 COBOL_SERDE_SCALAR_F64, sbuf, 2u, 0u, 0u, 1, NULL, jbuf, 64u,
                 &jlen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_scalar_from_json_str("1.5", 3u, COBOL_SERDE_SCALAR_F64,
                                              0u, 0u, 1, NULL, sbuf, 2u) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"bad\"", 5u, COBOL_SERDE_SCALAR_F64, 0u, 0u, 1, NULL, sbuf,
                 8u) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "true", 4u, COBOL_SERDE_SCALAR_F64, 0u, 0u, 1, NULL, sbuf,
                 8u) == COBOL_SERDE_ERR_TYPE_MISMATCH);

  /* SCALAR_I32 / I64 / COMP / COMP3 / ZONED + scaled integers + errors */
  CSRD_CHECK(cobol_serde_wire_opts_default(&wo) == COBOL_SERDE_OK);
  wo.big_endian = 1;
  CSRD_CHECK(cobol_serde_scalar_from_json_str("123.45", 6u,
                                              COBOL_SERDE_SCALAR_I32, 7u, 2u, 1,
                                              &wo, sbuf, 4u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_I32, sbuf, 4u,
                                            7u, 2u, 1, &wo, jbuf, 64u,
                                            &jlen) == COBOL_SERDE_OK &&
             memcmp(jbuf, "123.45", 6u) == 0);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(
                 COBOL_SERDE_SCALAR_I32, sbuf, 3u, 7u, 0u, 1, NULL, jbuf, 64u,
                 &jlen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(
                 COBOL_SERDE_SCALAR_I64, sbuf, 4u, 7u, 40u, 1, NULL, jbuf, 64u,
                 &jlen) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(
                 COBOL_SERDE_SCALAR_I64, sbuf, 4u, 39u, 0u, 1, NULL, jbuf, 64u,
                 &jlen) == COBOL_SERDE_ERR_NUMERIC_OVERFLOW);

  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"42\"", 4u, COBOL_SERDE_SCALAR_COMP, 4u, 0u, 1, NULL, sbuf,
                 2u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_COMP, sbuf, 2u,
                                            4u, 0u, 1, NULL, jbuf, 64u,
                                            &jlen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "\"bad\"", 5u, COBOL_SERDE_SCALAR_COMP, 4u, 0u, 1, NULL, sbuf,
                 2u) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "true", 4u, COBOL_SERDE_SCALAR_COMP, 4u, 0u, 1, NULL, sbuf,
                 2u) == COBOL_SERDE_ERR_TYPE_MISMATCH);
  wo.round_mode = (cobol_serde_i32_t)COBOL_SERDE_ROUND_ERROR_IF_INEXACT;
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "1.234", 5u, COBOL_SERDE_SCALAR_I64, 9u, 2u, 1, &wo, sbuf,
                 8u) == COBOL_SERDE_ERR_DECIMAL_INEXACT);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "9999999999999999999999999", 25u, COBOL_SERDE_SCALAR_I64, 25u,
                 0u, 1, NULL, sbuf, 8u) == COBOL_SERDE_ERR_NUMERIC_OVERFLOW);

  /* COMP3 & ZONED with digits == 0 default calculation & integer scale == 0 */
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "123", 3u, COBOL_SERDE_SCALAR_COMP3, 0u, 0u, 1, NULL, sbuf,
                 3u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_COMP3, sbuf, 3u,
                                            0u, 0u, 1, NULL, jbuf, 64u,
                                            &jlen) == COBOL_SERDE_OK);
  sbuf[0] = 0xFFu;
  CSRD_CHECK(cobol_serde_scalar_to_json_str(
                 COBOL_SERDE_SCALAR_COMP3, sbuf, 1u, 0u, 0u, 1, NULL, jbuf, 64u,
                 &jlen) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);

  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "456", 3u, COBOL_SERDE_SCALAR_ZONED, 0u, 0u, 0, NULL, sbuf,
                 3u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_ZONED, sbuf, 3u,
                                            0u, 0u, 0, NULL, jbuf, 64u,
                                            &jlen) == COBOL_SERDE_OK);

  /* Invalid scalar_kind (99) in both directions */
  CSRD_CHECK(cobol_serde_scalar_to_json_str(
                 (cobol_serde_scalar_kind_t)99, sbuf, 1u, 0u, 0u, 0, NULL, jbuf,
                 64u, &jlen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_scalar_from_json_str(
                 "1", 1u, (cobol_serde_scalar_kind_t)99, 0u, 0u, 0, NULL, sbuf,
                 1u) == COBOL_SERDE_ERR_INVALID_ARG);

  /* Direct csrd_wire_scalar_from_jval with raw_num_str == NULL (num_kind 1 & 0)
   */
  {
    JSON_Value sint;
    JSON_Value *sflt = NULL;
    memset(&sint, 0, sizeof(sint));
    sint.type = JSONNumber;
    sint.num_kind = 1;
    sint.int64_val = 77;
    CSRD_CHECK(csrd_wire_scalar_from_jval(&sint, COBOL_SERDE_SCALAR_I32, 4u, 0u,
                                          1, 0, NULL, sbuf,
                                          4u) == COBOL_SERDE_OK);
    CSRD_CHECK(cdd_json_value_init_number(12.5, &sflt) == CDD_C_SUCCESS);
    CSRD_CHECK(csrd_wire_scalar_from_jval(sflt, COBOL_SERDE_SCALAR_COMP3, 5u,
                                          2u, 1, 0, NULL, sbuf,
                                          3u) == COBOL_SERDE_OK);
    CSRD_CHECK(cdd_json_value_free(sflt) == CDD_C_SUCCESS);
  }

  /* Direct csrd_match_cond88 with non-NULL out_matched_idx across numeric,
   * float (raw_num_str==NULL), string, THRU, BOOL, and unpack failure */
  {
    csrd_cond88_range_t conds[2];
    double dv = 5.0;
    char l0[4] = "1";
    char h0[4] = "9";
    char l1[4] = "10";
    char sl0[4] = "HD";
    char sh0[4] = "HZ";
    char sl1[4] = "OK";
    memset(conds, 0, sizeof(conds));
    conds[0].low_lit = l0;
    conds[0].high_lit = h0;
    conds[0].is_numeric = 1;
    CSRD_CHECK(cobol_serde_decimal_from_str("1", 1u, &conds[0].low_dec) ==
               COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_decimal_from_str("9", 1u, &conds[0].high_dec) ==
               COBOL_SERDE_OK);
    conds[1].low_lit = l1;
    conds[1].is_numeric = 1;
    CSRD_CHECK(cobol_serde_decimal_from_str("10", 2u, &conds[1].low_dec) ==
               COBOL_SERDE_OK);

    memcpy(sbuf, &dv, 8u);
    CSRD_CHECK(csrd_match_cond88(conds, 2u, COBOL_SERDE_SCALAR_F64, sbuf, 8u,
                                 0u, 1, 0, NULL, &midx) == COBOL_SERDE_OK &&
               midx == 0u);
    CSRD_CHECK(csrd_match_cond88(conds, 2u, COBOL_SERDE_SCALAR_F64, sbuf, 8u,
                                 0u, 1, 0, NULL, NULL) == COBOL_SERDE_OK);
    memcpy(sbuf, "00", 2u);
    CSRD_CHECK(csrd_match_cond88(conds, 2u, COBOL_SERDE_SCALAR_ZONED, sbuf, 2u,
                                 0u, 0, 0, NULL,
                                 &midx) == COBOL_SERDE_ERR_ENUM_UNKNOWN);
    memcpy(sbuf, "10", 2u);
    CSRD_CHECK(csrd_match_cond88(conds, 2u, COBOL_SERDE_SCALAR_ZONED, sbuf, 2u,
                                 0u, 0, 0, NULL, &midx) == COBOL_SERDE_OK &&
               midx == 1u);
    CSRD_CHECK(csrd_match_cond88(conds, 2u, COBOL_SERDE_SCALAR_ZONED, sbuf, 2u,
                                 0u, 0, 0, NULL, NULL) == COBOL_SERDE_OK);
    memcpy(sbuf, "20", 2u);
    CSRD_CHECK(csrd_match_cond88(conds, 2u, COBOL_SERDE_SCALAR_ZONED, sbuf, 2u,
                                 0u, 0, 0, NULL,
                                 &midx) == COBOL_SERDE_ERR_ENUM_UNKNOWN);
    sbuf[0] = 1u;
    CSRD_CHECK(csrd_match_cond88(conds, 2u, COBOL_SERDE_SCALAR_BOOL, sbuf, 1u,
                                 0u, 0, 0, NULL,
                                 &midx) == COBOL_SERDE_ERR_ENUM_UNKNOWN);
    sbuf[0] = 0xFFu;
    CSRD_CHECK(csrd_match_cond88(conds, 2u, COBOL_SERDE_SCALAR_COMP3, sbuf, 1u,
                                 0u, 1, 0, NULL,
                                 &midx) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);

    memset(conds, 0, sizeof(conds));
    conds[0].low_lit = sl0;
    conds[0].high_lit = sh0;
    conds[1].low_lit = sl1;
    memcpy(sbuf, "AA", 2u);
    CSRD_CHECK(csrd_match_cond88(conds, 2u, COBOL_SERDE_SCALAR_STR, sbuf, 2u,
                                 0u, 0, 0, NULL,
                                 &midx) == COBOL_SERDE_ERR_ENUM_UNKNOWN);
    memcpy(sbuf, "HM", 2u);
    CSRD_CHECK(csrd_match_cond88(conds, 2u, COBOL_SERDE_SCALAR_STR, sbuf, 2u,
                                 0u, 0, 0, NULL, &midx) == COBOL_SERDE_OK &&
               midx == 0u);
    memcpy(sbuf, "HM", 2u);
    CSRD_CHECK(csrd_match_cond88(conds, 2u, COBOL_SERDE_SCALAR_STR, sbuf, 2u,
                                 0u, 0, 0, NULL, NULL) == COBOL_SERDE_OK);
    memcpy(sbuf, "OK", 2u);
    CSRD_CHECK(csrd_match_cond88(conds, 2u, COBOL_SERDE_SCALAR_STR, sbuf, 2u,
                                 0u, 0, 0, NULL, &midx) == COBOL_SERDE_OK &&
               midx == 1u);
    memcpy(sbuf, "ZZ", 2u);
    CSRD_CHECK(csrd_match_cond88(conds, 2u, COBOL_SERDE_SCALAR_STR, sbuf, 2u,
                                 0u, 0, 0, NULL,
                                 &midx) == COBOL_SERDE_ERR_ENUM_UNKNOWN);
  }

  /* Scalar array guard & error branches */
  CSRD_CHECK(cobol_serde_scalar_arr_to_json_str(
                 COBOL_SERDE_SCALAR_STR, sbuf, 2u, 1u, 0u, 0u, 0, NULL, jbuf,
                 64u, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_scalar_arr_to_json_str(
                 COBOL_SERDE_SCALAR_STR, sbuf, 2u, 1u, 0u, 0u, 0, NULL, NULL,
                 4u, &jlen) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_scalar_arr_to_json_str(
                 COBOL_SERDE_SCALAR_STR, NULL, 2u, 1u, 0u, 0u, 0, NULL, jbuf,
                 64u, &jlen) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_scalar_arr_to_json_str(
                 COBOL_SERDE_SCALAR_STR, sbuf, 0u, 1u, 0u, 0u, 0, NULL, jbuf,
                 64u, &jlen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_scalar_arr_to_json_str(COBOL_SERDE_SCALAR_STR, NULL,
                                                0u, 0u, 0u, 0u, 0, NULL, jbuf,
                                                64u, &jlen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_scalar_arr_to_json_str(
                 COBOL_SERDE_SCALAR_STR, NULL, 0u, 0u, 0u, 0u, 0, NULL, NULL,
                 0u, &jlen) == COBOL_SERDE_ERR_TRUNCATION);
  sbuf[0] = 0xFFu;
  CSRD_CHECK(cobol_serde_scalar_arr_to_json_str(
                 COBOL_SERDE_SCALAR_COMP3, sbuf, 1u, 1u, 1u, 0u, 1, NULL, jbuf,
                 64u, &jlen) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);

  CSRD_CHECK(cobol_serde_scalar_arr_from_json_str(
                 NULL, 2u, COBOL_SERDE_SCALAR_STR, 2u, 0u, 0u, 0, NULL, sbuf,
                 2u, &cnt) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_scalar_arr_from_json_str(
                 "[]", 2u, COBOL_SERDE_SCALAR_STR, 2u, 0u, 0u, 0, NULL, sbuf,
                 2u, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_scalar_arr_from_json_str(
                 "[]", 2u, COBOL_SERDE_SCALAR_STR, 2u, 0u, 0u, 0, NULL, NULL,
                 2u, &cnt) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_scalar_arr_from_json_str(
                 "[]", 2u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0u, 0, NULL, sbuf,
                 2u, &cnt) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_scalar_arr_from_json_str(
                 "{bad", 4u, COBOL_SERDE_SCALAR_STR, 2u, 0u, 0u, 0, NULL, sbuf,
                 2u, &cnt) == COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_scalar_arr_from_json_str(
                 "{}", 2u, COBOL_SERDE_SCALAR_STR, 2u, 0u, 0u, 0, NULL, sbuf,
                 2u, &cnt) == COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_scalar_arr_from_json_str(
                 "[123]", 5u, COBOL_SERDE_SCALAR_STR, 2u, 0u, 0u, 0, NULL, sbuf,
                 2u, &cnt) == COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_scalar_arr_from_json_str(
                 "[\"AA\",\"BB\"]", 11u, COBOL_SERDE_SCALAR_STR, 2u, 0u, 0u, 0,
                 NULL, sbuf, 1u, &cnt) == COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_scalar_arr_from_json_str(
                 "[]", 2u, COBOL_SERDE_SCALAR_STR, 2u, 0u, 0u, 0, NULL, NULL,
                 0u, &cnt) == COBOL_SERDE_OK);

  /* OOM sweeps across scalar_to_json_str & scalar_arr_to_json_str */
  for (step = 1; step <= 40; step++) {
    cobol_serde_error_t orc;
    memcpy(sbuf, "000123", 6u);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    orc = cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_STR, sbuf, 2u, 0u,
                                         0u, 0, NULL, jbuf, 64u, &jlen);
    if (orc == COBOL_SERDE_OK) {
      orc = cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_BLOB, sbuf, 2u,
                                           0u, 0u, 0, NULL, jbuf, 64u, &jlen);
    }
    if (orc == COBOL_SERDE_OK) {
      orc = cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_I32, sbuf, 4u, 7u,
                                           2u, 1, NULL, jbuf, 64u, &jlen);
    }
    if (orc == COBOL_SERDE_OK) {
      orc = cobol_serde_scalar_to_json_str(COBOL_SERDE_SCALAR_ZONED, sbuf, 6u,
                                           6u, 2u, 0, NULL, jbuf, 64u, &jlen);
    }
    if (orc == COBOL_SERDE_OK) {
      orc = cobol_serde_scalar_arr_to_json_str(COBOL_SERDE_SCALAR_STR, sbuf, 2u,
                                               2u, 0u, 0u, 0, NULL, jbuf, 64u,
                                               &jlen);
    }
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    if (orc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
  }
  return 0;
}

/**
 * @brief Exercises Fixed/Free/Auto Copybook lexer, comments, directives,
 * `EXEC SQL`, `CLASS-ID`, `TYPEDEF`, `77`, `66`, `88`, `49` `VARCHAR` /
 * `VARGRAPHIC` / `UTF-8`, all `PIC` & `USAGE` & `SIGN` clauses, nested `OCCURS`
 * groups, `REDEFINES` groups, syntax errors, and `type_parse_file`.
 * @return `0` on success, non-zero on failure.
 */
static int test_copybook_lexer_parser_and_files(void) {
  const char *fixed_cpy = "\r\n"
                          "000100* FIXED COMMENT LINE                          "
                          "                    00000001\r\n"
                          "000110/ PAGE EJECT COMMENT                          "
                          "                    00000002\r\n"
                          "000120D DEBUG LINE                                  "
                          "                    00000003\r\n"
                          "000130d LOWER DEBUG LINE                            "
                          "                    00000004\r\n"
                          "short\r\n"
                          "       01 FX-REC. *> inline comment                 "
                          "                    00000005\n"
                          "          05 FX-Q1 PIC X(4) VALUE IS 'A''*>'.\n";
  const char *fixed_cpy2 = "      * AUTO DETECT FIXED COMMENT\n"
                           "       >>SOURCE FORMAT FIXED\n"
                           "       01 FX2-REC.\n"
                           "          05 FX-Q2 PIC A(4) VALUE \"B\"\"*>\".\n"
                           "          05 PIC X(2).\n"
                           "          05 PICTURE IS 9(2).\n";
  const char *auto_sp = "       01 AUTO-REC.\n"
                        "      -    05 AU-FLD PIC X(2);,\tVALUE 'HI'.\n";
  const char *rich_usages = "01 FILLER.\n"
                            " 05 U-C3A PIC S9(3) COMPUTATIONAL-3.\n"
                            " 05 U-C3B PIC 9(3) PACKED-DECIMAL.\n"
                            " 05 U-C5S PIC S9(4) COMP-5.\n"
                            " 05 U-C5I PIC S9(9) COMPUTATIONAL-5.\n"
                            " 05 U-C5D PIC S9(9)V99 COMP-5.\n"
                            " 05 U-BD  BINARY-DOUBLE.\n"
                            " 05 U-BS  BINARY-SHORT.\n"
                            " 05 U-BC  BINARY-CHAR.\n"
                            " 05 U-FS  COMP-1.\n"
                            " 05 U-FS2 FLOAT-SHORT.\n";
  const char *rich_usages2 = "77 ROOT-77-IGNORE PIC X(1).\n"
                             "01 SECOND-STOP PIC X(1).\n";
  const char *rich_usages3 = "01 RICH2-REC.\n"
                             " 05 U-FL  COMP-2.\n"
                             " 05 U-FL2 FLOAT-LONG.\n"
                             " 05 U-CMP PIC S9(12) COMPUTATIONAL.\n"
                             " 05 U-BIN PIC S9(6) BINARY.\n"
                             " 05 U-NAT PIC X(3) USAGE NATIONAL.\n"
                             " 05 U-DS1 PIC G(2) DISPLAY-1.\n"
                             " 05 U-UTF PIC U(4) PRIMARY KEY.\n"
                             " 05 U-Z1  PIC S9(3) LEADING.\n"
                             " 05 U-Z2  PIC S9(3) SEPARATE.\n"
                             " 05 U-Z3  PIC S9(3) LEADING SEPARATE.\n"
                             " 05 U-ED  PIC +Z(3).\n"
                             " 05 U-BG  PIC 9(20) COMP-3.\n"
                             " 05 U-CS  PIC S9(4)V99 COMP.\n";
  const char *grp_cpy = "01 GRP-REC.\n"
                        " 05 G-EMPTY OCCURS 2 TIMES.\n"
                        " 05 G-ARR OCCURS 2 TIMES.\n"
                        "  10 GA-X PIC X(2).\n"
                        "  10 GA-SUB PIC X(1) OCCURS 2.\n"
                        " 05 G-BASE PIC X(6).\n"
                        " 05 G-RED REDEFINES G-BASE.\n"
                        "  10 GR-SHORT PIC X(2).\n"
                        " 05 G-RED2 REDEFINES NO-TARGET.\n"
                        "  10 GR-LONG PIC X(8).\n"
                        " 05 E-SHORT REDEFINES G-BASE PIC X(1).\n"
                        " 05 DEP-UNK PIC X(2) OCCURS 2 DEPENDING NO-SUCH.\n";
  const char *cls2_cpy = "IDENTIFICATION DIVISION.\n"
                         "CLASS-ID ClsTwo.\n"
                         "ENVIRONMENT DIVISION.\n"
                         "DATA DIVISION.\n"
                         "LOCAL-STORAGE SECTION.\n"
                         "LINKAGE SECTION.\n"
                         "01 CLS-REC.\n"
                         " 05 C-A PIC X(2) VALUE 'AB'.\n"
                         "  88 C-88 VALUES ARE 'AA' THROUGH 'AZ' 'BB'.\n"
                         " 05 C-N PIC 9(3).\n"
                         "  88 N-88 VALUE IS 1 THRU 9.\n"
                         "PROCEDURE DIVISION.\n"
                         " 05 IGNORED-AFTER-PROC PIC X(9).\n";
  const char *v49_cpy = "EXEC SQL DECLARE T1 ~ END-EXEC\n"
                        "EXEC SQL DECLARE T2 TABLE (ID CHAR(2)) END-EXEC\n"
                        "01 V49-REC.\n"
                        " 05 V-NAT.\n"
                        "  49 V-NAT_LEN PIC S9(4) COMP-5.\n"
                        "  49 V-NAT_TXT PIC N(4).\n"
                        " 05 V-UTF.\n"
                        "  49 V-UTF-LEN PIC S9(4) COMP.\n"
                        "  49 V-UTF-TXT PIC U(6).\n"
                        " 05 V-NOT49.\n"
                        "  49 V-PLAIN PIC X(2).\n"
                        "METHOD-ID. StopHere.\n";
  const char *v49_edges = "01 V49-EDGES.\n"
                          " 05 V1.\n"
                          "  49 V1-LEN PIC S9(4) COMP OCCURS 2.\n"
                          "  49 V1-TXT PIC X(2).\n"
                          " 05 V2.\n"
                          "  49 AB PIC S9(4) COMP.\n"
                          "  49 CD PIC X(2).\n"
                          " 05 V3.\n"
                          "  49 ABCDE PIC S9(4) COMP.\n"
                          "  49 FGHIJ PIC X(2).\n"
                          " 05 BIG PIC X(20).\n"
                          " 05 V4 REDEFINES BIG.\n"
                          "  49 V4-LEN PIC S9(4) COMP.\n"
                          "  49 V4-TXT PIC X(4).\n";
  const char *tmp_big = "build/test_big_rec.cpy";
  FILE *fp = NULL;
  cobol_serde_type_t *th = NULL;
  cobol_serde_wire_opts_t wo;
  cobol_serde_u8_t rec[256];
  char jbuf[1024];
  cobol_serde_u32_t jlen = 0u;
  cobol_serde_i32_t step;
  int f_rc;

  /* Guard & syntax error branches on type_parse_cpy */
  CSRD_CHECK(cobol_serde_type_parse_cpy(NULL, 4u, COBOL_SERDE_CPY_FREE, NULL,
                                        &th) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_type_parse_cpy("01 R.", 5u, COBOL_SERDE_CPY_FREE, NULL,
                                        NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(
      cobol_serde_type_parse_cpy("", 0u, COBOL_SERDE_CPY_FREE, NULL, &th) ==
      COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(
      cobol_serde_type_parse_cpy("FOO.", 4u, COBOL_SERDE_CPY_FREE, NULL, &th) ==
      COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("50 A PIC X.", 11u,
                                        COBOL_SERDE_CPY_FREE, NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("88 ORPHAN VALUE 'A'.", 20u,
                                        COBOL_SERDE_CPY_FREE, NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("01 R. 05 A PIC X. 88 .", 22u,
                                        COBOL_SERDE_CPY_FREE, NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(
      cobol_serde_type_parse_cpy("01 .", 4u, COBOL_SERDE_CPY_FREE, NULL, &th) ==
      COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("01 EMPTY-REC.", 13u,
                                        COBOL_SERDE_CPY_FREE, NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("01 R. 05 A PIC X(0).", 20u,
                                        COBOL_SERDE_CPY_FREE, NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("01 R. 05 A PIC X(ab).", 21u,
                                        COBOL_SERDE_CPY_FREE, NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("01 R. 05 A PIC Q.", 17u,
                                        COBOL_SERDE_CPY_FREE, NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("01 R. 05 A PIC S.", 17u,
                                        COBOL_SERDE_CPY_FREE, NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("01 R. 05 A PIC 9(39).", 21u,
                                        COBOL_SERDE_CPY_FREE, NULL, &th) ==
             COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
  CSRD_CHECK(cobol_serde_type_parse_cpy("EXEC SQL DECLARE", 16u,
                                        COBOL_SERDE_CPY_FREE, NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("CLASS-ID.", 9u, COBOL_SERDE_CPY_FREE,
                                        NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("CLASS-ID", 8u, COBOL_SERDE_CPY_FREE,
                                        NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(
      cobol_serde_type_parse_cpy("\r\n", 2u, COBOL_SERDE_CPY_AUTO, NULL, &th) ==
      COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("      X01 R.", 12u,
                                        COBOL_SERDE_CPY_AUTO, NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("      -01 R. 05 A PIC X.", 24u,
                                        COBOL_SERDE_CPY_AUTO, NULL,
                                        &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_parse_cpy("01 R. 05 A PIC X", 16u,
                                        COBOL_SERDE_CPY_AUTO, NULL,
                                        &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_parse_cpy("\n   \n>X\n*\n*X\n", 13u,
                                        COBOL_SERDE_CPY_FREE, NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(
      cobol_serde_type_parse_cpy("*\n", 2u, COBOL_SERDE_CPY_FREE, NULL, &th) ==
      COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(
      cobol_serde_type_parse_cpy("*X\n", 3u, COBOL_SERDE_CPY_FREE, NULL, &th) ==
      COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(
      cobol_serde_type_parse_cpy(
          "01 R\t,05 A,\tPICTURE IS X(2).\t05 B PIC S9(4) COMP-4 VALUE 0.", 59u,
          COBOL_SERDE_CPY_FREE, NULL, &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 "CLASS-ID. . CLASS-ID. C1. CLASS-ID. C2. 01 R. 05 A PIC X.",
                 57u, COBOL_SERDE_CPY_FREE, NULL, &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_parse_cpy("DATA DIVISION", 13u,
                                        COBOL_SERDE_CPY_FREE, NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("00 A PIC X.", 11u,
                                        COBOL_SERDE_CPY_FREE, NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("01 R. 05 A PIC X. 66 B RENAMES A", 32u,
                                        COBOL_SERDE_CPY_FREE, NULL,
                                        &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_parse_cpy("01 R. 05 A PIC X. 88", 20u,
                                        COBOL_SERDE_CPY_FREE, NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("01 R. 05 A PIC X. 88 C VALUE 'A'", 32u,
                                        COBOL_SERDE_CPY_FREE, NULL,
                                        &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
  CSRD_CHECK(
      cobol_serde_type_parse_cpy(
          "01 R. 05 A PIC X(2). 88 C VALUES 'AA' 'BB'. 88 D VALUE SPACES.", 62u,
          COBOL_SERDE_CPY_FREE, NULL, &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
  CSRD_CHECK(
      cobol_serde_type_parse_cpy("01", 2u, COBOL_SERDE_CPY_FREE, NULL, &th) ==
      COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_type_parse_cpy("01 R. 05 A PIC X. 05 B REDEFINES", 32u,
                                        COBOL_SERDE_CPY_FREE, NULL,
                                        &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_parse_cpy("01 R. 05 FILLER PIC X(4).", 25u,
                                        COBOL_SERDE_CPY_FREE, NULL, &th) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);

  /* Overlong (>255B) unquoted & quoted tokens with '' (<254 and >=254) */
  {
    char long_tok[600];
    memset(long_tok, 'A', 270u);
    memcpy(long_tok, "01 R. 05 ", 9u);
    memcpy(long_tok + 270u, " PIC X VALUE '", 14u);
    memset(long_tok + 284u, 'B', 266u);
    long_tok[290] = '\'';
    long_tok[291] = '\'';
    long_tok[544] = '\'';
    long_tok[545] = '\'';
    long_tok[550] = '\0'; /* unclosed quote at EOF + >254 char literal */
    CSRD_CHECK(cobol_serde_type_parse_cpy(long_tok, 550u, COBOL_SERDE_CPY_FREE,
                                          NULL,
                                          &th) == COBOL_SERDE_ERR_TRUNCATION);
  }

  /* Deep group stack (>32 nested groups) */
  {
    char deep[1024];
    size_t pos = 0u;
    int lv;
    for (lv = 1; lv <= 34; lv++) {
      pos += (size_t)sprintf(deep + pos, "%02d G%d.\n", lv, lv);
    }
    pos += (size_t)sprintf(deep + pos, "35 LEAF PIC X(1).");
    CSRD_CHECK(cobol_serde_type_parse_cpy(deep, (cobol_serde_u32_t)pos,
                                          COBOL_SERDE_CPY_FREE, NULL,
                                          &th) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
  }

  /* All-REDEFINES copybook (exercises active_n == 0 in csrd_type_sync_cdd &
   * empty object form output fbuf == NULL) */
  CSRD_CHECK(cobol_serde_type_parse_cpy("01 R. 05 A REDEFINES B PIC X(2).", 32u,
                                        COBOL_SERDE_CPY_FREE, NULL,
                                        &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_to_form(th, rec, 2u, NULL, jbuf, 64u, &jlen) ==
                 COBOL_SERDE_OK &&
             jlen == 0u);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);

  /* Fixed, Auto, Rich Usages, Groups, CLASS-ID, and 49-level VARGRAPHIC/UTF8 */
  CSRD_CHECK(cobol_serde_wire_opts_default(&wo) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 fixed_cpy, (cobol_serde_u32_t)strlen(fixed_cpy),
                 COBOL_SERDE_CPY_FIXED, &wo, &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 fixed_cpy2, (cobol_serde_u32_t)strlen(fixed_cpy2),
                 COBOL_SERDE_CPY_AUTO, &wo, &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 auto_sp, (cobol_serde_u32_t)strlen(auto_sp),
                 COBOL_SERDE_CPY_AUTO, NULL, &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 rich_usages, (cobol_serde_u32_t)strlen(rich_usages),
                 COBOL_SERDE_CPY_FREE, NULL, &th) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_init_wire_rec(th, &wo, rec) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 rich_usages2, (cobol_serde_u32_t)strlen(rich_usages2),
                 COBOL_SERDE_CPY_FREE, NULL, &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 rich_usages3, (cobol_serde_u32_t)strlen(rich_usages3),
                 COBOL_SERDE_CPY_FREE, NULL, &th) == COBOL_SERDE_OK);
  /* Exercise csrd_init_wire_rec across all 4 EBCDIC codepages + BLOB field */
  wo.codepage = (cobol_serde_i32_t)COBOL_SERDE_CP_IBM037;
  CSRD_CHECK(csrd_init_wire_rec(th, &wo, rec) == COBOL_SERDE_OK);
  wo.codepage = (cobol_serde_i32_t)COBOL_SERDE_CP_IBM1047;
  CSRD_CHECK(csrd_init_wire_rec(th, &wo, rec) == COBOL_SERDE_OK);
  wo.codepage = (cobol_serde_i32_t)COBOL_SERDE_CP_IBM500;
  CSRD_CHECK(csrd_init_wire_rec(th, &wo, rec) == COBOL_SERDE_OK);
  wo.codepage = (cobol_serde_i32_t)COBOL_SERDE_CP_IBM1140;
  th->fields[0].kind = COBOL_SERDE_SCALAR_BLOB;
  CSRD_CHECK(csrd_init_wire_rec(th, &wo, rec) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 grp_cpy, (cobol_serde_u32_t)strlen(grp_cpy),
                 COBOL_SERDE_CPY_FREE, NULL, &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 cls2_cpy, (cobol_serde_u32_t)strlen(cls2_cpy),
                 COBOL_SERDE_CPY_FREE, NULL, &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);

  /* 49-level VARGRAPHIC (NATIONAL) & UTF-8 roundtrips + edge lengths */
  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 v49_cpy, (cobol_serde_u32_t)strlen(v49_cpy),
                 COBOL_SERDE_CPY_FREE, NULL, &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_wire_opts_default(&wo) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_from_json_str(
                 th, "{\"v_nat\":\"HI\",\"v_utf\":\"OK\",\"v_plain\":\"AB\"}",
                 42u, &wo, 0, rec, 32u, NULL, 0u) == COBOL_SERDE_OK);
  wo.big_endian = 1;
  CSRD_CHECK(cobol_serde_rec_from_json_str(
                 th, "{\"v_nat\":\"HI\",\"v_utf\":\"OK\"}", 27u, &wo, 0, rec,
                 32u, NULL, 0u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_to_json_str(th, rec, 32u, NULL, 0u, &wo,
                                         COBOL_SERDE_SER_COMPACT, jbuf, 512u,
                                         &jlen) == COBOL_SERDE_OK);
  wo.codepage = (cobol_serde_i32_t)COBOL_SERDE_CP_UTF16BE;
  CSRD_CHECK(cobol_serde_rec_from_json_str(th, "{\"v_nat\":\"HI\"}", 14u, &wo,
                                           0, rec, 32u, NULL,
                                           0u) == COBOL_SERDE_OK);
  wo.codepage = (cobol_serde_i32_t)COBOL_SERDE_CP_UTF16LE;
  CSRD_CHECK(cobol_serde_rec_from_json_str(th, "{\"v_nat\":\"HI\"}", 14u, &wo,
                                           0, rec, 32u, NULL,
                                           0u) == COBOL_SERDE_OK);
  /* Negative & >max_data 49-level length prefix clamping + type/trunc errors */
  rec[0] = 0xFFu;
  rec[1] = 0xFFu; /* -1 -> clamps to 0 */
  CSRD_CHECK(cobol_serde_rec_to_json_str(th, rec, 32u, NULL, 0u, NULL,
                                         COBOL_SERDE_SER_COMPACT, jbuf, 512u,
                                         &jlen) == COBOL_SERDE_OK);
  rec[0] = 0x7Fu;
  rec[1] = 0x00u; /* > max_data -> clamps to max_data */
  CSRD_CHECK(cobol_serde_rec_to_json_str(th, rec, 32u, NULL, 0u, NULL,
                                         COBOL_SERDE_SER_COMPACT, jbuf, 512u,
                                         &jlen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_from_json_str(th, "{\"v_utf\":123}", 13u, NULL, 0,
                                           rec, 32u, NULL, 0u) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_rec_from_json_str(th, "{\"v_utf\":\"TOO-LONG-STR\"}",
                                           24u, NULL, 0, rec, 32u, NULL,
                                           0u) == COBOL_SERDE_ERR_TRUNCATION);
  {
    JSON_Value jnull;
    memset(&jnull, 0, sizeof(jnull));
    jnull.type = JSONNull;
    CSRD_CHECK(cobol_serde_wire_opts_default(&wo) == COBOL_SERDE_OK);
    /* Direct null check via rec_from_json_str without ind_buf */
    CSRD_CHECK(cobol_serde_rec_from_json_str(th, "{\"v_utf\":null}", 14u, NULL,
                                             0, rec, 32u, NULL,
                                             0u) == COBOL_SERDE_ERR_NULL_VALUE);
  }
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 v49_edges, (cobol_serde_u32_t)strlen(v49_edges),
                 COBOL_SERDE_CPY_FREE, NULL, &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);

  /* type_parse_file: NULL/0, missing file, directory ferror, >256B growth, OOM
   */
  CSRD_CHECK(cobol_serde_type_parse_file(NULL, 4u, COBOL_SERDE_CPY_FREE, NULL,
                                         &th) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_type_parse_file("a.cpy", 5u, COBOL_SERDE_CPY_FREE,
                                         NULL,
                                         NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_type_parse_file("a.cpy", 0u, COBOL_SERDE_CPY_FREE,
                                         NULL,
                                         &th) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_type_parse_file("build/no_such.cpy", 17u,
                                         COBOL_SERDE_CPY_FREE, NULL,
                                         &th) == COBOL_SERDE_ERR_IO);
  CSRD_CHECK(cobol_serde_type_parse_file("build", 5u, COBOL_SERDE_CPY_FREE,
                                         NULL, &th) == COBOL_SERDE_ERR_IO);

  fp = fopen(tmp_big, "wb");
  CSRD_CHECK(fp != NULL);
  CSRD_CHECK(fwrite(rich_usages3, 1u, strlen(rich_usages3), fp) ==
             strlen(rich_usages3));
  f_rc = fclose(fp);
  CSRD_CHECK(f_rc == 0);

  for (step = 1; step <= 80; step++) {
    cobol_serde_type_t *oth = NULL;
    cobol_serde_error_t orc;
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    orc =
        cobol_serde_type_parse_file(tmp_big, (cobol_serde_u32_t)strlen(tmp_big),
                                    COBOL_SERDE_CPY_FREE, NULL, &oth);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    if (oth) {
      CSRD_CHECK(cobol_serde_type_free(oth) == COBOL_SERDE_OK);
    }
    if (orc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
  }
  f_rc = remove(tmp_big);
  CSRD_CHECK(f_rc == 0);
  return 0;
}

/**
 * @brief Tests `DCLGEN` + null indicators, `TYPEDEF` + `OCCURS DEPENDING ON`,
 * `CLASS-ID`, JSON Schema emission, RFC 7396 / 6902 patching, guards, and OOM.
 * @return `0` on success, non-zero on failure.
 */
static int test_copybook_variants_and_single_record(void) {
  const char *dcl_cpy =
      "EXEC SQL DECLARE CUST_ACCT TABLE (ACCT_ID CHAR(6) NOT NULL) END-EXEC.\n"
      "01 CUST-ACCT-REC.\n"
      "   05 ACCT-ID       PIC X(6).\n"
      "   05 ACCT-STATUS   PIC X(1).\n"
      "      88 ST-OPEN    VALUE 'O'.\n"
      "      88 ST-CLOSED  VALUE 'C'.\n"
      "   05 ACCT-BAL      PIC S9(5)V99 COMP-3.\n"
      "   05 ACCT-NOTE.\n"
      "      49 ACCT-NOTE-LEN  PIC S9(4) COMP.\n"
      "      49 ACCT-NOTE-TEXT PIC X(12).\n"
      "   05 ACCT-ALT REDEFINES ACCT-ID PIC X(6).\n"
      "66 ACCT-HDR RENAMES ACCT-ID THRU ACCT-STATUS.\n";
  const char *td_cpy =
      "01 ITEM-T IS TYPEDEF STRONG.\n"
      "   05 ITEM-CNT  PIC S9(2).\n"
      "   05 ITEM-TAG  PIC X(3) OCCURS 1 TO 4 TIMES DEPENDING ON ITEM-CNT.\n";
  const char *bad_odo_cpy = "01 BODO.\n 05 CNT PIC X(2).\n 05 ARR PIC X(2) "
                            "OCCURS 2 DEPENDING ON CNT.\n";
  const char *cls_cpy = "CLASS-ID. LedgerObj.\n"
                        "OBJECT.\n"
                        "DATA DIVISION.\n"
                        "WORKING-STORAGE SECTION.\n"
                        "01 LEDGER-DATA.\n"
                        "   05 LDG-CODE  PIC X(4).\n"
                        "   05 LDG-COUNT BINARY-LONG.\n"
                        "END OBJECT.\n"
                        "END CLASS LedgerObj.\n";
  struct cobol_serde_type fake_th;
  cobol_serde_type_t *th = NULL;
  cobol_serde_type_t *th_td = NULL;
  cobol_serde_type_t *th_bodo = NULL;
  cobol_serde_type_t *th_cls = NULL;
  cobol_serde_type_info_t ti;
  cobol_serde_wire_opts_t wo;
  cobol_serde_val_t *jval = NULL;
  cobol_serde_val_t *arr_jval = NULL;
  cobol_serde_u8_t rec[256];
  cobol_serde_u8_t rec2[256];
  cobol_serde_i16_t inds[8];
  cobol_serde_i16_t inds_out[8];
  char jbuf[1024];
  char sbuf[2048];
  cobol_serde_u32_t jlen = 0u;
  cobol_serde_u32_t slen = 0u;
  cobol_serde_i32_t step;

  /* Guard checks on type_info, type_free, type_validate_88, rec_to/from_json */
  memset(&fake_th, 0, sizeof(fake_th));
  fake_th.magic = CSRD_FREED_MAGIC;
  CSRD_CHECK(cobol_serde_type_info(NULL, &ti) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_type_info(&fake_th, &ti) ==
             COBOL_SERDE_ERR_STALE_HANDLE);
  fake_th.magic = 0x12345678u;
  CSRD_CHECK(cobol_serde_type_info(&fake_th, &ti) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_type_free(NULL) == COBOL_SERDE_ERR_INVALID_HANDLE);

  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 dcl_cpy, (cobol_serde_u32_t)strlen(dcl_cpy),
                 COBOL_SERDE_CPY_FREE, NULL, &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_info(th, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_type_info(th, &ti) == COBOL_SERDE_OK);
  CSRD_CHECK(ti.field_count == 4u && (ti.flags & 1u) != 0u);
  CSRD_CHECK(cobol_serde_type_to_json_schema(th, sbuf, 2048u, &slen) ==
                 COBOL_SERDE_OK &&
             slen > 20u);

  CSRD_CHECK(
      cobol_serde_type_validate_88(NULL, rec, ti.record_byte_size, NULL) ==
      COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(
      cobol_serde_type_validate_88(th, NULL, ti.record_byte_size, NULL) ==
      COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_type_validate_88(th, rec, 2u, NULL) ==
             COBOL_SERDE_ERR_BUFFER_TOO_SMALL);

  CSRD_CHECK(cobol_serde_rec_to_json_val(NULL, rec, ti.record_byte_size, NULL,
                                         0u, NULL, &jval) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_rec_to_json_val(th, NULL, ti.record_byte_size, NULL,
                                         0u, NULL, &jval) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_rec_to_json_val(th, rec, ti.record_byte_size, NULL, 0u,
                                         NULL,
                                         NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_rec_to_json_val(th, rec, 2u, NULL, 0u, NULL, &jval) ==
             COBOL_SERDE_ERR_BUFFER_TOO_SMALL);
  CSRD_CHECK(cobol_serde_rec_to_json_str(
                 th, rec, 2u, NULL, 0u, NULL, COBOL_SERDE_SER_COMPACT, jbuf,
                 128u, &jlen) == COBOL_SERDE_ERR_BUFFER_TOO_SMALL);

  CSRD_CHECK(cobol_serde_val_new_array(&arr_jval) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_from_json_val(NULL, arr_jval, NULL, 0, rec,
                                           ti.record_byte_size, NULL, 0u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_rec_from_json_val(th, NULL, NULL, 0, rec,
                                           ti.record_byte_size, NULL, 0u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_rec_from_json_val(th, arr_jval, NULL, 0, NULL,
                                           ti.record_byte_size, NULL,
                                           0u) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(
      cobol_serde_rec_from_json_val(th, arr_jval, NULL, 0, rec, 2u, NULL, 0u) ==
      COBOL_SERDE_ERR_BUFFER_TOO_SMALL);
  CSRD_CHECK(cobol_serde_rec_from_json_val(th, arr_jval, NULL, 0, rec,
                                           ti.record_byte_size, NULL, 0u) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_val_free(arr_jval) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_from_json_str(th, "{bad", 4u, NULL, 0, rec,
                                           ti.record_byte_size, NULL,
                                           0u) == COBOL_SERDE_ERR_PARSE);

  /* Hydrate via COBOL-NAME, sql_name, camelCase, PascalCase, & missing keys */
  CSRD_CHECK(cobol_serde_wire_opts_default(&wo) == COBOL_SERDE_OK);
  wo.naming_case = (cobol_serde_i32_t)COBOL_SERDE_CASE_PASCAL;
  memset(inds_out, 0, sizeof(inds_out));
  {
    const char *in_json = "{\"ACCT-ID\":\"A00100\",\"acct_status\":\"O\","
                          "\"acctBal\":123.45,\"AcctNote\":null}";
    CSRD_CHECK(cobol_serde_rec_from_json_str(
                   th, in_json, (cobol_serde_u32_t)strlen(in_json), &wo, 1, rec,
                   ti.record_byte_size, inds_out, 4u) == COBOL_SERDE_OK);
    CSRD_CHECK(inds_out[3] == -1);
    CSRD_CHECK(cobol_serde_rec_to_json_str(th, rec, ti.record_byte_size, NULL,
                                           0u, &wo, COBOL_SERDE_SER_COMPACT,
                                           jbuf, 1024u,
                                           &jlen) == COBOL_SERDE_OK);
  }
  /* Invalid naming_case in wire_opts */
  wo.naming_case = 99;
  CSRD_CHECK(cobol_serde_rec_to_json_val(th, rec, ti.record_byte_size, NULL, 0u,
                                         &wo,
                                         &jval) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_rec_from_json_str(th, "{}", 2u, &wo, 0, rec2,
                                           ti.record_byte_size, NULL,
                                           0u) == COBOL_SERDE_ERR_INVALID_ARG);

  /* Field with 128-char name triggers camelCase fallback truncation cleanly */
  {
    char long_cpy[256];
    cobol_serde_type_t *th_long = NULL;
    memset(long_cpy, 'A', 137u);
    memcpy(long_cpy, "01 R. 05 ", 9u);
    strcpy(long_cpy + 137u, " PIC X(2).");
    CSRD_CHECK(cobol_serde_type_parse_cpy(
                   long_cpy, (cobol_serde_u32_t)strlen(long_cpy),
                   COBOL_SERDE_CPY_FREE, NULL, &th_long) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_rec_from_json_str(th_long, "{}", 2u, NULL, 0, rec2,
                                             16u, NULL, 0u) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_type_free(th_long) == COBOL_SERDE_OK);
  }

  /* Serialize back with indicator -1 -> acctNote: null & partial ind_count */
  inds[0] = 0;
  inds[1] = 0;
  inds[2] = 0;
  inds[3] = -1;
  CSRD_CHECK(cobol_serde_wire_opts_default(&wo) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_validate_88(th, rec, ti.record_byte_size, NULL) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_validate_88(th, rec, ti.record_byte_size, &wo) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_to_json_val(th, rec, ti.record_byte_size, inds, 1u,
                                         NULL, &jval) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(jval) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_to_json_val(th, rec, ti.record_byte_size, inds, 4u,
                                         NULL, &jval) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_from_json_val(th, jval, NULL, 1, rec2,
                                           ti.record_byte_size, inds_out,
                                           4u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(jval) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_from_json_str(th, "{}", 2u, NULL, 0, rec2,
                                           ti.record_byte_size, inds_out,
                                           0u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_from_json_str(th, "{\"acctNote\":null}", 17u, NULL,
                                           0, rec2, ti.record_byte_size,
                                           inds_out,
                                           1u) == COBOL_SERDE_ERR_NULL_VALUE);
  CSRD_CHECK(cobol_serde_rec_from_form(th, "unknown_key=1", 13u, NULL, 0, rec2,
                                       ti.record_byte_size) == COBOL_SERDE_OK);

  /* Non-null DCLGEN 49-level VARCHAR roundtrip */
  {
    const char *in_json2 = "{\"acctId\":\"A00200\",\"acctStatus\":\"C\","
                           "\"acctBal\":-50.25,\"acctNote\":\"VIP CLIENT\"}";
    CSRD_CHECK(cobol_serde_rec_from_json_str(
                   th, in_json2, (cobol_serde_u32_t)strlen(in_json2), NULL, 1,
                   rec, ti.record_byte_size, inds_out, 4u) == COBOL_SERDE_OK);
    CSRD_CHECK(inds_out[3] == 0);
  }

  /* In-place RFC 7396 Merge Patch & RFC 6902 JSON Patch + error/OOM paths */
  CSRD_CHECK(cobol_serde_rec_apply_merge_patch(NULL, rec, ti.record_byte_size,
                                               "{}", 2u, NULL, 0) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_rec_apply_merge_patch(th, rec, ti.record_byte_size,
                                               "{bad", 4u, NULL,
                                               0) == COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_rec_apply_json_patch(NULL, rec, ti.record_byte_size,
                                              "[]", 2u, NULL, 0) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_rec_apply_json_patch(th, rec, ti.record_byte_size,
                                              "[bad", 4u, NULL,
                                              0) == COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(
      cobol_serde_rec_apply_json_patch(
          th, rec, ti.record_byte_size,
          "[{\"op\":\"test\",\"path\":\"/acct_id\",\"value\":\"WRONG\"}]", 49u,
          NULL, 0) == COBOL_SERDE_ERR_PATCH_FAILED);
  {
    cobol_serde_wire_opts_t camel_wo;
    CSRD_CHECK(cobol_serde_wire_opts_default(&camel_wo) == COBOL_SERDE_OK);
    camel_wo.naming_case = (cobol_serde_i32_t)COBOL_SERDE_CASE_CAMEL;
    CSRD_CHECK(cobol_serde_rec_apply_merge_patch(
                   th, rec, ti.record_byte_size, "{\"acctStatus\":\"O\"}", 18u,
                   &camel_wo, 1) == COBOL_SERDE_OK);
    CSRD_CHECK(rec[6] == 'O');
    CSRD_CHECK(
        cobol_serde_rec_apply_json_patch(
            th, rec, ti.record_byte_size,
            "[{\"op\":\"replace\",\"path\":\"/acctId\",\"value\":\"A99999\"}]",
            52u, &camel_wo, 1) == COBOL_SERDE_OK);
    CSRD_CHECK(memcmp(rec, "A99999", 6u) == 0);
    CSRD_CHECK(cobol_serde_rec_apply_merge_patch(
                   th, rec, ti.record_byte_size, "{\"acctStatus\":\"X\"}", 18u,
                   &camel_wo, 1) == COBOL_SERDE_ERR_ENUM_UNKNOWN);

    for (step = 1; step <= 80; step++) {
      cobol_serde_error_t orc;
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
      orc = cobol_serde_rec_apply_merge_patch(th, rec, ti.record_byte_size,
                                              "{\"acctStatus\":\"O\"}", 18u,
                                              &camel_wo, 0);
      if (orc == COBOL_SERDE_OK) {
        orc = cobol_serde_rec_apply_json_patch(
            th, rec, ti.record_byte_size,
            "[{\"op\":\"replace\",\"path\":\"/acctId\",\"value\":\"A99999\"}]",
            52u, &camel_wo, 0);
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
      if (orc == COBOL_SERDE_OK) {
        break;
      }
      CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
    }
  }

  /* TYPEDEF + OCCURS DEPENDING ON roundtrip, edge counts, and OOM */
  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 td_cpy, (cobol_serde_u32_t)strlen(td_cpy),
                 COBOL_SERDE_CPY_FREE, NULL, &th_td) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_info(th_td, &ti) == COBOL_SERDE_OK);
  CSRD_CHECK((ti.flags & 2u) != 0u && ti.occurs_max == 4u);
  CSRD_CHECK(cobol_serde_rec_from_json_str(th_td, "{\"itemTag\":123}", 15u,
                                           NULL, 0, rec, ti.record_byte_size,
                                           NULL, 0u) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_rec_from_json_str(
                 th_td, "{\"itemTag\":[\"A\",\"B\",\"C\",\"D\",\"E\"]}", 33u,
                 NULL, 0, rec, ti.record_byte_size, NULL,
                 0u) == COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_rec_from_json_str(th_td, "{\"itemTag\":[123]}", 17u,
                                           NULL, 0, rec, ti.record_byte_size,
                                           NULL, 0u) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);
  /* ODO out-of-range counts (<0, >4, invalid zoned) in rec_to_json_str */
  memcpy(rec, "0JAAABBBCCCDDD", 14u); /* -1 in zoned overpunch */
  CSRD_CHECK(cobol_serde_rec_to_json_str(th_td, rec, ti.record_byte_size, NULL,
                                         0u, NULL, COBOL_SERDE_SER_COMPACT,
                                         jbuf, 1024u, &jlen) == COBOL_SERDE_OK);
  memcpy(rec, "09AAABBBCCCDDD", 14u); /* 9 > 4 */
  CSRD_CHECK(cobol_serde_rec_to_json_str(th_td, rec, ti.record_byte_size, NULL,
                                         0u, NULL, COBOL_SERDE_SER_COMPACT,
                                         jbuf, 1024u, &jlen) == COBOL_SERDE_OK);
  memcpy(rec, "XXAAABBBCCCDDD", 14u); /* invalid zoned ODO count */
  CSRD_CHECK(cobol_serde_rec_to_json_str(th_td, rec, ti.record_byte_size, NULL,
                                         0u, NULL, COBOL_SERDE_SER_COMPACT,
                                         jbuf, 1024u, &jlen) != COBOL_SERDE_OK);
  /* Null-masked invalid zoned ODO count exercises df unpack failure on ITEM-TAG
   */
  inds[0] = -1;
  CSRD_CHECK(cobol_serde_rec_to_json_val(th_td, rec, ti.record_byte_size, inds,
                                         1u, NULL, &jval) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(jval) == COBOL_SERDE_OK);

  /* Focused OOM on rec_from_json_val ODO count synthesis */
  {
    const char *odo_json = "{\"itemCnt\":2,\"itemTag\":[\"AA\",\"BB\"]}";
    CSRD_CHECK(cobol_serde_json_parse(odo_json,
                                      (cobol_serde_u32_t)strlen(odo_json), 1,
                                      &jval, NULL) == COBOL_SERDE_OK);
    for (step = 1; step <= 20; step++) {
      cobol_serde_error_t orc;
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
      orc = cobol_serde_rec_from_json_val(th_td, jval, NULL, 0, rec,
                                          ti.record_byte_size, NULL, 0u);
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
      if (orc == COBOL_SERDE_OK) {
        break;
      }
      CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
    }
    CSRD_CHECK(cobol_serde_val_free(jval) == COBOL_SERDE_OK);
  }

  for (step = 1; step <= 60; step++) {
    cobol_serde_error_t orc;
    const char *odo_json = "{\"itemCnt\":2,\"itemTag\":[\"AA\",\"BB\"]}";
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    orc = cobol_serde_rec_from_json_str(
        th_td, odo_json, (cobol_serde_u32_t)strlen(odo_json), NULL, 0, rec,
        ti.record_byte_size, NULL, 0u);
    if (orc == COBOL_SERDE_OK) {
      orc = cobol_serde_rec_to_json_str(th_td, rec, ti.record_byte_size, NULL,
                                        0u, NULL, COBOL_SERDE_SER_COMPACT, jbuf,
                                        1024u, &jlen);
    }
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    if (orc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
  }
  CSRD_CHECK(cobol_serde_type_free(th_td) == COBOL_SERDE_OK);

  /* Non-integer DEPENDING ON field */
  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 bad_odo_cpy, (cobol_serde_u32_t)strlen(bad_odo_cpy),
                 COBOL_SERDE_CPY_FREE, NULL, &th_bodo) == COBOL_SERDE_OK);
  memcpy(rec, "XXAABB", 6u);
  CSRD_CHECK(cobol_serde_rec_to_json_str(th_bodo, rec, 6u, NULL, 0u, NULL,
                                         COBOL_SERDE_SER_COMPACT, jbuf, 1024u,
                                         &jlen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th_bodo) == COBOL_SERDE_OK);

  /* CLASS-ID roundtrip */
  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 cls_cpy, (cobol_serde_u32_t)strlen(cls_cpy),
                 COBOL_SERDE_CPY_FREE, NULL, &th_cls) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_info(th_cls, &ti) == COBOL_SERDE_OK &&
             (ti.flags & 4u) != 0u);
  CSRD_CHECK(cobol_serde_type_free(th_cls) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
  return 0;
}

/**
 * @brief Tests `OCCURS` record arrays <-> JSON / NDJSON, form-urlencoded
 * roundtrips (including array fields, `%XX` edge cases, and OOM sweeps).
 * @return `0` on success, non-zero on failure.
 */
static int test_record_arrays_and_form_serde(void) {
  const char *cpy = "01 EMP-REC.\n"
                    "   05 EMP-NAME PIC X(12).\n"
                    "   05 EMP-AGE  PIC 9(3).\n"
                    "   05 EMP-TAG  PIC X(2) OCCURS 2.\n";
  cobol_serde_type_t *th = NULL;
  cobol_serde_val_t *arr_val = NULL;
  cobol_serde_u8_t recs[64];
  cobol_serde_u8_t recs_out[64];
  char buf[512];
  cobol_serde_u32_t len = 0u;
  cobol_serde_u32_t rows = 0u;
  cobol_serde_i32_t step;

  CSRD_CHECK(cobol_serde_type_parse_cpy(cpy, (cobol_serde_u32_t)strlen(cpy),
                                        COBOL_SERDE_CPY_FREE, NULL,
                                        &th) == COBOL_SERDE_OK);
  memcpy(recs, "ALICE       031T1T2BOB         042T3T4", 38u);

  /* Guard & error checks on rec_arr_* */
  CSRD_CHECK(cobol_serde_rec_arr_to_json_val(NULL, recs, 2u, NULL, &arr_val) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_rec_arr_to_json_val(th, recs, 2u, NULL, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_rec_arr_to_json_val(th, NULL, 2u, NULL, &arr_val) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_rec_arr_to_json_val(th, NULL, 0u, NULL, &arr_val) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_arr_from_json_val(th, arr_val, NULL, 0, NULL, 0u,
                                               &rows) == COBOL_SERDE_OK &&
             rows == 0u);
  CSRD_CHECK(cobol_serde_val_free(arr_val) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_rec_arr_to_json_str(
                 NULL, recs, 2u, NULL, COBOL_SERDE_SER_COMPACT, buf, 512u,
                 &len) == COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(
      cobol_serde_rec_arr_to_ndjson(NULL, recs, 2u, NULL, buf, 512u, &len) ==
      COBOL_SERDE_ERR_INVALID_HANDLE);

  CSRD_CHECK(cobol_serde_rec_arr_to_json_val(th, recs, 2u, NULL, &arr_val) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_arr_from_json_val(NULL, arr_val, NULL, 0, recs_out,
                                               4u, &rows) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_rec_arr_from_json_val(th, arr_val, NULL, 0, recs_out,
                                               4u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_rec_arr_from_json_val(th, arr_val, NULL, 0, NULL, 2u,
                                               &rows) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_rec_arr_from_json_val(th, NULL, NULL, 0, recs_out, 4u,
                                               &rows) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_rec_arr_from_json_val(th, arr_val, NULL, 0, recs_out,
                                               1u, &rows) ==
             COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_rec_arr_from_json_val(th, arr_val, NULL, 0, recs_out,
                                               4u, &rows) == COBOL_SERDE_OK &&
             rows == 2u);
  CSRD_CHECK(memcmp(recs, recs_out, 38u) == 0);
  /* Focused OOM sweep on rec_arr_from_json_val */
  for (step = 1; step <= 20; step++) {
    cobol_serde_error_t orc;
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    orc = cobol_serde_rec_arr_from_json_val(th, arr_val, NULL, 0, recs_out, 4u,
                                            &rows);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    if (orc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
  }
  CSRD_CHECK(cobol_serde_val_free(arr_val) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_rec_arr_from_json_str(th, "{bad", 4u, NULL, 0,
                                               recs_out, 4u,
                                               &rows) == COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_rec_arr_from_json_str(th, "[123]", 5u, NULL, 0,
                                               recs_out, 4u, &rows) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_rec_arr_from_ndjson(th, "{bad\n", 5u, NULL, 0,
                                             recs_out, 4u,
                                             &rows) == COBOL_SERDE_ERR_PARSE);

  CSRD_CHECK(cobol_serde_rec_arr_to_json_str(th, recs, 2u, NULL,
                                             COBOL_SERDE_SER_COMPACT, buf, 512u,
                                             &len) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_arr_from_json_str(th, buf, len, NULL, 0, recs_out,
                                               4u, &rows) == COBOL_SERDE_OK &&
             rows == 2u);

  CSRD_CHECK(cobol_serde_rec_arr_to_ndjson(th, recs, 2u, NULL, buf, 512u,
                                           &len) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_arr_from_ndjson(th, buf, len, NULL, 0, recs_out,
                                             4u, &rows) == COBOL_SERDE_OK &&
             rows == 2u);

  /* Form-urlencoded guards, unreserved chars, array fields, & %XX errors */
  CSRD_CHECK(cobol_serde_rec_to_form(th, recs, 19u, NULL, buf, 256u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_rec_to_form(th, recs, 19u, NULL, NULL, 10u, &len) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_rec_to_form(th, recs, 19u, NULL, NULL, 0u, &len) ==
             COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_rec_to_form(NULL, recs, 19u, NULL, buf, 256u, &len) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_rec_from_form(NULL, "a=1", 3u, NULL, 0, recs_out,
                                       19u) == COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_rec_from_form(th, NULL, 3u, NULL, 0, recs_out, 19u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_rec_from_form(th, "a=1", 3u, NULL, 0, NULL, 19u) ==
             COBOL_SERDE_ERR_NULL_POINTER);

  memcpy(recs, "A-_.~B&0 C  029XYZW", 19u);
  CSRD_CHECK(cobol_serde_rec_to_form(th, recs, 19u, NULL, buf, 256u, &len) ==
             COBOL_SERDE_OK);
  memset(recs_out, 0, sizeof(recs_out));
  CSRD_CHECK(cobol_serde_rec_from_form(th, buf, len, NULL, 0, recs_out, 19u) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(memcmp(recs, recs_out, 19u) == 0);

  /* Query prefix '?', empty '&&', hex %af/%AF, & malformed percent escapes */
  {
    const char *qform =
        "?&&%c3%af%C3%AF=1&EMP-NAME=a+b%2f%3A&emp_tag=X1&emp_tag=X2";
    CSRD_CHECK(cobol_serde_rec_from_form(th, qform,
                                         (cobol_serde_u32_t)strlen(qform), NULL,
                                         0, recs_out, 19u) == COBOL_SERDE_OK);
  }
  CSRD_CHECK(cobol_serde_rec_from_form(th, "%ZZ=1", 5u, NULL, 0, recs_out,
                                       19u) == COBOL_SERDE_ERR_FORM_SYNTAX);
  CSRD_CHECK(cobol_serde_rec_from_form(th, "no_equals", 9u, NULL, 0, recs_out,
                                       19u) == COBOL_SERDE_ERR_FORM_SYNTAX);
  CSRD_CHECK(cobol_serde_rec_from_form(th, "=empty_key", 10u, NULL, 0, recs_out,
                                       19u) == COBOL_SERDE_ERR_FORM_SYNTAX);
  CSRD_CHECK(cobol_serde_rec_from_form(th, "k=%A", 4u, NULL, 0, recs_out,
                                       19u) == COBOL_SERDE_ERR_FORM_SYNTAX);
  CSRD_CHECK(cobol_serde_rec_from_form(th, "k=%/0", 5u, NULL, 0, recs_out,
                                       19u) == COBOL_SERDE_ERR_FORM_SYNTAX);
  CSRD_CHECK(cobol_serde_rec_from_form(th, "k=%G0", 5u, NULL, 0, recs_out,
                                       19u) == COBOL_SERDE_ERR_FORM_SYNTAX);
  CSRD_CHECK(cobol_serde_rec_from_form(th, "k=%g0", 5u, NULL, 0, recs_out,
                                       19u) == COBOL_SERDE_ERR_FORM_SYNTAX);
  CSRD_CHECK(cobol_serde_rec_from_form(th, "k=%0/", 5u, NULL, 0, recs_out,
                                       19u) == COBOL_SERDE_ERR_FORM_SYNTAX);
  CSRD_CHECK(cobol_serde_rec_from_form(th, "k=%0G", 5u, NULL, 0, recs_out,
                                       19u) == COBOL_SERDE_ERR_FORM_SYNTAX);
  CSRD_CHECK(cobol_serde_rec_from_form(th, "k=%0g", 5u, NULL, 0, recs_out,
                                       19u) == COBOL_SERDE_ERR_FORM_SYNTAX);

  /* Deterministic OOM sweeps across rec_arr_*, rec_to_form, & rec_from_form */
  memcpy(recs, "ALICE       031T1T2BOB         042T3T4", 38u);
  for (step = 1; step <= 120; step++) {
    cobol_serde_error_t orc;
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    orc = cobol_serde_rec_arr_to_ndjson(th, recs, 2u, NULL, buf, 512u, &len);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    if (orc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
  }
  for (step = 1; step <= 80; step++) {
    cobol_serde_error_t orc;
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    orc = cobol_serde_rec_to_form(th, recs, 19u, NULL, buf, 256u, &len);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    if (orc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
  }
  for (step = 1; step <= 80; step++) {
    cobol_serde_error_t orc;
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    orc = cobol_serde_rec_from_form(th, buf, len, NULL, 0, recs_out, 19u);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    if (orc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
  }

  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
  {
    const char *tab_redef_cpy = "\t01 R.\n"
                                "\t05 RAW PIC X(8).\n"
                                "\t05 OVER REDEFINES RAW.\n"
                                "\t10 SUB.\n"
                                "\t15 A PIC X(4).\n"
                                "\t15 B PIC X(4).\n"
                                "\t05 SCALED-C5 PIC S9(5)V99 COMP-5.\n"
                                "\t05 NONVC.\n"
                                "\t49 NONVC-LEN PIC X(2).\n"
                                "\t49 NONVC-TEXT PIC X(4).\n";
    const char *vc_arr_cpy = "01 R.\n"
                             "05 V OCCURS 2 TIMES.\n"
                             "49 V-LEN PIC S9(4) COMP.\n"
                             "49 V-TEXT PIC X(4).\n";
    const char *tag_arr_cpy = "01 R.\n"
                              "05 MY-TAG PIC X(4) OCCURS 2 TIMES.\n";
    cobol_serde_type_t *th_extra = NULL;
    cobol_serde_wire_opts_t w_camel = {COBOL_SERDE_CP_ASCII, 0,
                                       COBOL_SERDE_ROUND_HALF_UP,
                                       COBOL_SERDE_CASE_CAMEL};
    cobol_serde_u8_t tmp_rec[64];
    cobol_serde_u32_t tmp_cnt = 0u;
    cobol_serde_u32_t tmp_len = 0u;
    char tmp_form[128];
    int oom_step;

    CSRD_CHECK(cobol_serde_type_parse_cpy(
                   tab_redef_cpy, (cobol_serde_u32_t)strlen(tab_redef_cpy),
                   COBOL_SERDE_CPY_FREE, NULL, &th_extra) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_type_free(th_extra) == COBOL_SERDE_OK);
    th_extra = NULL;

    CSRD_CHECK(cobol_serde_type_parse_cpy(
                   vc_arr_cpy, (cobol_serde_u32_t)strlen(vc_arr_cpy),
                   COBOL_SERDE_CPY_FREE, NULL, &th_extra) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_rec_from_json_str(
                   th_extra, "{\"v\":[null,\"ok\"]}", 17u, NULL, 0, tmp_rec,
                   (cobol_serde_u32_t)sizeof(tmp_rec), NULL,
                   0u) == COBOL_SERDE_ERR_NULL_VALUE);
    CSRD_CHECK(cobol_serde_type_free(th_extra) == COBOL_SERDE_OK);
    th_extra = NULL;

    CSRD_CHECK(cobol_serde_scalar_arr_from_json_str(
                   "[true,1]", 8u, COBOL_SERDE_SCALAR_I32, 4u, 9u, 0u, 1, NULL,
                   tmp_rec, 2u, &tmp_cnt) == COBOL_SERDE_ERR_TYPE_MISMATCH);

    CSRD_CHECK(cobol_serde_type_parse_cpy(
                   tag_arr_cpy, (cobol_serde_u32_t)strlen(tag_arr_cpy),
                   COBOL_SERDE_CPY_FREE, &w_camel,
                   &th_extra) == COBOL_SERDE_OK);
    memset(tmp_rec, ' ', sizeof(tmp_rec));
    CSRD_CHECK(cobol_serde_rec_from_form(
                   th_extra, "my_tag=A&my_tag=B", 17u, &w_camel, 0, tmp_rec,
                   (cobol_serde_u32_t)sizeof(tmp_rec)) == COBOL_SERDE_OK);
    for (oom_step = 1; oom_step <= 40; oom_step++) {
      cobol_serde_error_t frc;
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(oom_step) ==
                 COBOL_SERDE_OK);
      frc = cobol_serde_rec_to_form(th_extra, tmp_rec, 8u, &w_camel, tmp_form,
                                    (cobol_serde_u32_t)sizeof(tmp_form),
                                    &tmp_len);
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
      if (frc == COBOL_SERDE_OK) {
        break;
      }
      CSRD_CHECK(frc == COBOL_SERDE_ERR_MEMORY);
    }
    CSRD_CHECK(cobol_serde_type_free(th_extra) == COBOL_SERDE_OK);
  }
  return 0;
}

/**
 * @brief Entry point for Module J Record/Array/Scalar/Form test suite.
 * @return `0` on full pass, non-zero on failure.
 */
int main(void) {
  int rc = test_all_wire_scalars_and_cond88();
  if (rc != 0) {
    return rc;
  }
  rc = test_copybook_lexer_parser_and_files();
  if (rc != 0) {
    return rc;
  }
  rc = test_copybook_variants_and_single_record();
  if (rc != 0) {
    return rc;
  }
  rc = test_record_arrays_and_form_serde();
  if (rc != 0) {
    return rc;
  }
  rc = puts("PASS: test_record_json_form_serde");
  return (rc < 0) ? 1 : 0;
}

/** @} */

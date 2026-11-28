/**
 * @file test_enum_serde.c
 * @brief Unit tests for Module I: Imperative & Copybook level-88 Enum <-> str
 * and Enum <-> int serde, aliases, `@cdd(other)` fallback, raw COBOL field
 * wire codecs (`PIC X`, `PIC 9`, `COMP`, `COMP-3`, EBCDIC, `PIC N`, `PIC U`),
 * `THRU` ranges, JSON[], handle/arg guards, and deterministic OOM countdowns.
 * @defgroup cobol_serde_tests_enum Enum & Level-88 Serde Suite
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
 * @brief Tests imperative enum builder, >8-entry capacity doubling, aliases,
 * case sensitivity, `@cdd(other)` fallback, JSON array roundtrips, and guards.
 * @return `0` on success, non-zero on failure.
 */
static int test_imperative_enum_and_json_array(void) {
  cobol_serde_enum_t *enm = NULL;
  cobol_serde_enum_t *enm_fb = NULL;
  cobol_serde_enum_t *enm_grow = NULL;
  cobol_serde_val_t *arr_val = NULL;
  cobol_serde_val_t *bad_val = NULL;
  struct cobol_serde_enum fake_enm;
  char buf[64];
  cobol_serde_u8_t fbytes[8];
  cobol_serde_u32_t len = 0u;
  cobol_serde_i32_t iv = 0;
  const cobol_serde_i32_t in_arr[3] = {10, 20, 30};
  const cobol_serde_i32_t bad_arr[2] = {10, 999};
  cobol_serde_i32_t out_arr[4];
  cobol_serde_u32_t cnt = 0u;
  int k;

  /* Guard checks across enum_new, add_variant, add_alias, free, to/from_str */
  memset(&fake_enm, 0, sizeof(fake_enm));
  fake_enm.magic = CSRD_FREED_MAGIC;
  CSRD_CHECK(cobol_serde_enum_free(NULL) == COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_enum_free(&fake_enm) == COBOL_SERDE_ERR_STALE_HANDLE);
  fake_enm.magic = 0x12345678u;
  CSRD_CHECK(cobol_serde_enum_free(&fake_enm) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);

  CSRD_CHECK(cobol_serde_enum_new(NULL, 4u, 0, &enm) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_new("A", 1u, 0, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_new("A", 0u, 0, &enm) ==
             COBOL_SERDE_ERR_INVALID_ARG);

  /* Case-insensitive enum with multiple aliases & prefix-mismatch strings */
  CSRD_CHECK(cobol_serde_enum_new("ORDER-STATUS", 12u, 0, &enm) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_add_variant(NULL, "A", 1u, "a", 1u, 1, 0) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_enum_add_variant(enm, NULL, 1u, "a", 1u, 1, 0) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_add_variant(enm, "A", 1u, NULL, 1u, 1, 0) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_add_variant(enm, "A", 0u, "a", 1u, 1, 0) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_enum_add_variant(enm, "A", 1u, "a", 0u, 1, 0) ==
             COBOL_SERDE_ERR_INVALID_ARG);

  CSRD_CHECK(cobol_serde_enum_add_variant(enm, "STAT-OPEN", 9u, "open", 4u, 10,
                                          0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_add_variant(enm, "STAT-PAID", 9u, "paid", 4u, 20,
                                          0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_add_variant(enm, "STAT-VOID", 9u, "void", 4u, 30,
                                          0) == COBOL_SERDE_OK);
  /* Duplicate wire string AND duplicate integer discriminant rejection */
  CSRD_CHECK(cobol_serde_enum_add_variant(enm, "DUP", 3u, "open", 4u, 99, 0) ==
             COBOL_SERDE_ERR_DUP_KEY);
  CSRD_CHECK(cobol_serde_enum_add_variant(enm, "DUP2", 4u, "unique", 6u, 20,
                                          0) == COBOL_SERDE_ERR_DUP_KEY);

  CSRD_CHECK(cobol_serde_enum_add_alias(NULL, 0u, "x", 1u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_enum_add_alias(enm, 0u, NULL, 1u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_add_alias(enm, 0u, "x", 0u) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_enum_add_alias(enm, 1u, "cleared", 7u) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_add_alias(enm, 1u, "settled", 7u) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_add_alias(enm, 99u, "bad", 3u) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);

  /* Field operations on pure imperative enum fail with INVALID_ARG */
  CSRD_CHECK(
      cobol_serde_enum_field_to_str(enm, fbytes, 4u, NULL, buf, 64u, &len) ==
      COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(
      cobol_serde_enum_field_from_str(enm, "open", 4u, NULL, fbytes, 4u) ==
      COBOL_SERDE_ERR_INVALID_ARG);

  /* enum_to_str & enum_from_str guards and prefix length mismatches */
  CSRD_CHECK(cobol_serde_enum_to_str(NULL, 10, buf, 64u, &len) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_enum_to_str(enm, 10, buf, 64u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_to_str(enm, 10, NULL, 4u, &len) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_to_str(enm, 10, NULL, 0u, &len) ==
             COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_enum_to_str(enm, 20, buf, 64u, &len) ==
                 COBOL_SERDE_OK &&
             len == 4u && memcmp(buf, "paid", 4u) == 0);
  CSRD_CHECK(cobol_serde_enum_to_str(enm, 999, buf, 64u, &len) ==
             COBOL_SERDE_ERR_ENUM_UNKNOWN);

  CSRD_CHECK(cobol_serde_enum_from_str(NULL, "open", 4u, 1, &iv) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_enum_from_str(enm, "open", 4u, 1, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_from_str(enm, NULL, 4u, 1, &iv) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_from_str(enm, NULL, 0u, 1, &iv) ==
             COBOL_SERDE_ERR_ENUM_UNKNOWN);
  CSRD_CHECK(cobol_serde_enum_from_str(enm, "op", 2u, 1, &iv) ==
             COBOL_SERDE_ERR_ENUM_UNKNOWN);
  CSRD_CHECK(cobol_serde_enum_from_str(enm, "open_extra", 10u, 1, &iv) ==
             COBOL_SERDE_ERR_ENUM_UNKNOWN);
  CSRD_CHECK(cobol_serde_enum_from_str(enm, "OPEN   ", 7u, 1, &iv) ==
                 COBOL_SERDE_OK &&
             iv == 10);
  CSRD_CHECK(cobol_serde_enum_from_str(enm, "SETTLED", 7u, 1, &iv) ==
                 COBOL_SERDE_OK &&
             iv == 20);
  CSRD_CHECK(cobol_serde_enum_from_str(enm, "STAT-VOID", 9u, 1, &iv) ==
                 COBOL_SERDE_OK &&
             iv == 30);

  /* Enum array <-> JSON array + error/guard paths */
  CSRD_CHECK(cobol_serde_enum_arr_to_json(NULL, in_arr, 3u, &arr_val) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_enum_arr_to_json(enm, in_arr, 3u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_arr_to_json(enm, NULL, 2u, &arr_val) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_arr_to_json(enm, NULL, 0u, &arr_val) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_arr_from_json(enm, arr_val, NULL, 0u, &cnt) ==
                 COBOL_SERDE_OK &&
             cnt == 0u);
  CSRD_CHECK(cobol_serde_val_free(arr_val) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_enum_arr_to_json(enm, bad_arr, 2u, &arr_val) ==
             COBOL_SERDE_ERR_ENUM_UNKNOWN);

  CSRD_CHECK(cobol_serde_enum_arr_to_json(enm, in_arr, 3u, &arr_val) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_arr_from_json(NULL, arr_val, out_arr, 4u, &cnt) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_enum_arr_from_json(enm, arr_val, out_arr, 4u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_arr_from_json(enm, arr_val, NULL, 2u, &cnt) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_arr_from_json(enm, NULL, out_arr, 4u, &cnt) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_enum_arr_from_json(enm, arr_val, out_arr, 4u, &cnt) ==
                 COBOL_SERDE_OK &&
             cnt == 3u);
  CSRD_CHECK(out_arr[0] == 10 && out_arr[1] == 20 && out_arr[2] == 30);
  CSRD_CHECK(cobol_serde_enum_arr_from_json(enm, arr_val, out_arr, 2u, &cnt) ==
             COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_val_free(arr_val) == COBOL_SERDE_OK);

  /* Non-string element and unknown string element in enum_arr_from_json */
  CSRD_CHECK(cobol_serde_json_parse("[123]", 5u, 0, &bad_val, NULL) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_arr_from_json(enm, bad_val, out_arr, 4u, &cnt) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_val_free(bad_val) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_json_parse("[\"nope\",\"open\"]", 15u, 0, &bad_val,
                                    NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_arr_from_json(enm, bad_val, out_arr, 4u, &cnt) ==
             COBOL_SERDE_ERR_ENUM_UNKNOWN);
  CSRD_CHECK(cobol_serde_val_free(bad_val) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_enum_free(enm) == COBOL_SERDE_OK);

  /* >8 variants triggers entries capacity doubling (8 -> 16) */
  CSRD_CHECK(cobol_serde_enum_new("GROW-ENM", 8u, 1, &enm_grow) ==
             COBOL_SERDE_OK);
  for (k = 0; k < 10; k++) {
    char cname[16];
    char wname[16];
    sprintf(cname, "VAR-%d", k);
    sprintf(wname, "var_%d", k);
    CSRD_CHECK(cobol_serde_enum_add_variant(
                   enm_grow, cname, (cobol_serde_u32_t)strlen(cname), wname,
                   (cobol_serde_u32_t)strlen(wname), k, 0) == COBOL_SERDE_OK);
  }
  CSRD_CHECK(cobol_serde_enum_from_str(enm_grow, "var_9", 5u, 0, &iv) ==
                 COBOL_SERDE_OK &&
             iv == 9);
  CSRD_CHECK(cobol_serde_enum_free(enm_grow) == COBOL_SERDE_OK);

  /* Case-sensitive enum with @cdd(other) fallback */
  CSRD_CHECK(cobol_serde_enum_new("STRICT-ENM", 10u, 1, &enm_fb) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_add_variant(enm_fb, "KNOWN", 5u, "known", 5u, 1,
                                          0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_add_variant(enm_fb, "OTHER", 5u, "other", 5u, -1,
                                          1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_from_str(enm_fb, "KNOWN_WRONG_CASE", 16u, 1,
                                       &iv) == COBOL_SERDE_OK &&
             iv == -1);
  CSRD_CHECK(cobol_serde_enum_to_str(enm_fb, 777, buf, 64u, &len) ==
                 COBOL_SERDE_OK &&
             len == 5u && memcmp(buf, "other", 5u) == 0);
  CSRD_CHECK(cobol_serde_enum_free(enm_fb) == COBOL_SERDE_OK);
  return 0;
}

/**
 * @brief Tests Copybook-extracted level-88 `VALUE` & `THRU` conditions over
 * `PIC X`, EBCDIC, `PIC 9`, `COMP`, `COMP-3`, `PIC U`, huge decimals, and OOM.
 * @return `0` on success, non-zero on failure.
 */
static int test_copybook_level88_and_wire_fields(void) {
  const char *cpy = "01 ACCT-REC.\n"
                    " 05 PLAIN-FLD PIC X(2).\n"
                    " 05 ACCT-STATE PIC X(2).\n"
                    "  88 STATE-ACTIVE VALUE 'AC'.\n"
                    "  88 STATE-HOLD VALUE 'HD' THRU 'HZ'.\n"
                    " 05 ACCT-TIER PIC 9(3).\n"
                    "  88 TIER-STD VALUE 001 THRU 099.\n"
                    "  88 TIER-VIP VALUE 100.\n"
                    " 05 ACCT-BIN PIC S9(4) COMP.\n"
                    "  88 BIN-NEG VALUE -5.\n"
                    "  88 BIN-RNG VALUE 10 THRU 20.\n";
  const char *cpy2 = "01 EXTRA-REC.\n"
                     " 05 ACCT-PACK PIC S9(5) COMP-3.\n"
                     "  88 PACK-OK VALUE 42.\n"
                     " 05 ACCT-HUGE PIC 9(25).\n"
                     "  88 HUGE-MAX VALUE 9999999999999999999999999.\n"
                     " 05 STR-NUM PIC X(2).\n"
                     "  88 SN-TWELVE VALUE 12.\n"
                     " 05 ACCT-FLT COMP-2.\n"
                     "  88 FLT-HALF VALUE 0.5.\n";
  const char *dup_cpy =
      "01 D.\n 05 K PIC 9(2).\n    88 A VALUE 1.\n    88 B VALUE 1.\n";
  cobol_serde_enum_t *e_state = NULL;
  cobol_serde_enum_t *e_tier = NULL;
  cobol_serde_enum_t *e_bin = NULL;
  cobol_serde_enum_t *e_pack = NULL;
  cobol_serde_enum_t *e_huge = NULL;
  cobol_serde_enum_t *e_sn = NULL;
  cobol_serde_wire_opts_t wo;
  cobol_serde_u8_t fbytes[32];
  char buf[64];
  cobol_serde_u32_t len = 0u;
  cobol_serde_i32_t step;

  /* Guard & error checks on enum_from_copybook */
  CSRD_CHECK(cobol_serde_enum_from_copybook(NULL, 10u, NULL, 0u,
                                            COBOL_SERDE_CPY_FREE,
                                            COBOL_SERDE_CASE_SNAKE, &e_state) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_from_copybook(
                 cpy, 10u, NULL, 0u, COBOL_SERDE_CPY_FREE,
                 COBOL_SERDE_CASE_SNAKE, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_from_copybook("BAD", 3u, NULL, 0u,
                                            COBOL_SERDE_CPY_FREE,
                                            COBOL_SERDE_CASE_SNAKE, &e_state) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);
  CSRD_CHECK(cobol_serde_enum_from_copybook(cpy, (cobol_serde_u32_t)strlen(cpy),
                                            "NO-SUCH", 7u, COBOL_SERDE_CPY_FREE,
                                            COBOL_SERDE_CASE_SNAKE, &e_state) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  /* Invalid case style and duplicate numeric 88 value */
  CSRD_CHECK(cobol_serde_enum_from_copybook(
                 cpy, (cobol_serde_u32_t)strlen(cpy), NULL, 0u,
                 COBOL_SERDE_CPY_FREE, (cobol_serde_case_style_t)99,
                 &e_state) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_enum_from_copybook(
                 dup_cpy, (cobol_serde_u32_t)strlen(dup_cpy), "", 0u,
                 COBOL_SERDE_CPY_FREE, COBOL_SERDE_CASE_SNAKE,
                 &e_state) == COBOL_SERDE_ERR_DUP_KEY);

  /* Blank PIC X field_name ("   ") selects first 88-bearing field (ACCT-STATE)
   */
  CSRD_CHECK(cobol_serde_enum_from_copybook(cpy, (cobol_serde_u32_t)strlen(cpy),
                                            "   ", 3u, COBOL_SERDE_CPY_FREE,
                                            COBOL_SERDE_CASE_SNAKE,
                                            &e_state) == COBOL_SERDE_OK);

  /* Append an imperative @cdd(other) fallback without alias to e_state to test
   * n_aliases == 0 paths in csrd_enum_match_field & enum_field_from_str */
  CSRD_CHECK(cobol_serde_enum_add_variant(e_state, "STATE-OTHER", 11u, "other",
                                          5u, 999, 1) == COBOL_SERDE_OK);
  CSRD_CHECK(
      cobol_serde_enum_field_from_str(e_state, "other", 5u, NULL, fbytes, 2u) ==
      COBOL_SERDE_ERR_ENUM_UNKNOWN);

  /* Guard checks on field_to_str, validate_field, field_from_str */
  CSRD_CHECK(
      cobol_serde_enum_field_to_str(NULL, fbytes, 2u, NULL, buf, 64u, &len) ==
      COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(
      cobol_serde_enum_field_to_str(e_state, NULL, 2u, NULL, buf, 64u, &len) ==
      COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_field_to_str(e_state, fbytes, 2u, NULL, buf, 64u,
                                           NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_field_to_str(e_state, fbytes, 2u, NULL, NULL, 4u,
                                           &len) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_field_to_str(e_state, fbytes, 1u, NULL, buf, 64u,
                                           &len) ==
             COBOL_SERDE_ERR_BUFFER_TOO_SMALL);

  CSRD_CHECK(cobol_serde_enum_validate_field(NULL, fbytes, 2u, NULL) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_enum_validate_field(e_state, NULL, 2u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);

  CSRD_CHECK(cobol_serde_enum_field_from_str(NULL, "state_active", 12u, NULL,
                                             fbytes, 2u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(
      cobol_serde_enum_field_from_str(e_state, NULL, 12u, NULL, fbytes, 2u) ==
      COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_field_from_str(e_state, "state_active", 12u, NULL,
                                             NULL, 2u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_enum_field_from_str(e_state, "state_active", 12u, NULL,
                                             fbytes, 1u) ==
             COBOL_SERDE_ERR_BUFFER_TOO_SMALL);

  CSRD_CHECK(cobol_serde_enum_field_from_str(e_state, "state_active", 12u, NULL,
                                             fbytes, 2u) == COBOL_SERDE_OK);
  CSRD_CHECK(memcmp(fbytes, "AC", 2u) == 0);
  CSRD_CHECK(cobol_serde_enum_field_to_str(e_state, fbytes, 2u, NULL, NULL, 0u,
                                           &len) == COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_enum_field_to_str(e_state, fbytes, 2u, NULL, buf, 64u,
                                           &len) == COBOL_SERDE_OK);
  CSRD_CHECK(len == 12u && memcmp(buf, "state_active", 12u) == 0);

  /* THRU range validation: below ('AA'), inside ('HM'), above ('ZZ') */
  memcpy(fbytes, "AA", 2u);
  CSRD_CHECK(cobol_serde_enum_validate_field(e_state, fbytes, 2u, NULL) ==
             COBOL_SERDE_ERR_ENUM_UNKNOWN);
  memcpy(fbytes, "HM", 2u);
  CSRD_CHECK(cobol_serde_enum_validate_field(e_state, fbytes, 2u, NULL) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_field_to_str(e_state, fbytes, 2u, NULL, buf, 64u,
                                           &len) == COBOL_SERDE_OK);
  CSRD_CHECK(len == 10u && memcmp(buf, "state_hold", 10u) == 0);
  memcpy(fbytes, "ZZ", 2u);
  CSRD_CHECK(cobol_serde_enum_validate_field(e_state, fbytes, 2u, NULL) ==
             COBOL_SERDE_ERR_ENUM_UNKNOWN);

  /* IBM037 EBCDIC wire field roundtrip */
  CSRD_CHECK(cobol_serde_wire_opts_default(&wo) == COBOL_SERDE_OK);
  wo.codepage = (cobol_serde_i32_t)COBOL_SERDE_CP_IBM037;
  CSRD_CHECK(cobol_serde_enum_field_from_str(e_state, "state_active", 12u, &wo,
                                             fbytes, 2u) == COBOL_SERDE_OK);
  CSRD_CHECK(fbytes[0] == 0xC1u && fbytes[1] == 0xC3u);
  CSRD_CHECK(cobol_serde_enum_field_to_str(e_state, fbytes, 2u, &wo, buf, 64u,
                                           &len) == COBOL_SERDE_OK);
  CSRD_CHECK(len == 12u && memcmp(buf, "state_active", 12u) == 0);

  /* Numeric 88-level THRU range on ACCT-TIER: below ('000'), inside ('050'),
   * single ('100'), above ('250'), and malformed zoned byte ('XYZ') */
  CSRD_CHECK(cobol_serde_enum_from_copybook(
                 cpy, (cobol_serde_u32_t)strlen(cpy), "ACCT-TIER", 9u,
                 COBOL_SERDE_CPY_FREE, COBOL_SERDE_CASE_CAMEL,
                 &e_tier) == COBOL_SERDE_OK);
  /* Add non-numeric fallback entry on numeric enum to exercise JSONNumber vs
   * JSONString branch in csrd_enum_match_field */
  CSRD_CHECK(cobol_serde_enum_add_variant(e_tier, "TIER-OTHER", 10u, "other",
                                          5u, 999, 0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_field_from_str(e_tier, "unknown_tier", 12u, NULL,
                                             fbytes, 3u) ==
             COBOL_SERDE_ERR_ENUM_UNKNOWN);
  memcpy(fbytes, "000", 3u);
  CSRD_CHECK(cobol_serde_enum_validate_field(e_tier, fbytes, 3u, NULL) ==
             COBOL_SERDE_ERR_ENUM_UNKNOWN);
  memcpy(fbytes, "050", 3u);
  CSRD_CHECK(cobol_serde_enum_validate_field(e_tier, fbytes, 3u, NULL) ==
             COBOL_SERDE_OK);
  memcpy(fbytes, "100", 3u);
  CSRD_CHECK(cobol_serde_enum_field_to_str(e_tier, fbytes, 3u, NULL, buf, 64u,
                                           &len) == COBOL_SERDE_OK &&
             len == 7u && memcmp(buf, "tierVip", 7u) == 0);
  memcpy(fbytes, "250", 3u);
  CSRD_CHECK(cobol_serde_enum_validate_field(e_tier, fbytes, 3u, NULL) ==
             COBOL_SERDE_ERR_ENUM_UNKNOWN);
  memcpy(fbytes, "XYZ", 3u);
  CSRD_CHECK(cobol_serde_enum_validate_field(e_tier, fbytes, 3u, NULL) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_enum_field_from_str(e_tier, "tierVip", 7u, NULL,
                                             fbytes, 3u) == COBOL_SERDE_OK &&
             memcmp(fbytes, "100", 3u) == 0);

  /* Signed COMP binary 88-level (exercises int64_val path without raw_num_str)
   */
  CSRD_CHECK(cobol_serde_enum_from_copybook(
                 cpy, (cobol_serde_u32_t)strlen(cpy), "ACCT-BIN", 8u,
                 COBOL_SERDE_CPY_FREE, COBOL_SERDE_CASE_SNAKE,
                 &e_bin) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_field_from_str(e_bin, "bin_neg", 7u, NULL, fbytes,
                                             2u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_field_to_str(e_bin, fbytes, 2u, NULL, buf, 64u,
                                           &len) == COBOL_SERDE_OK &&
             memcmp(buf, "bin_neg", 7u) == 0);
  fbytes[0] = 0x00u;
  fbytes[1] = 0x0Fu; /* 15 inside 10..20 */
  CSRD_CHECK(cobol_serde_enum_validate_field(e_bin, fbytes, 2u, NULL) ==
             COBOL_SERDE_OK);

  /* COMP-3 packed BCD 88-level, 25-digit HUGE decimal (>i64), and STR-NUM */
  CSRD_CHECK(cobol_serde_enum_from_copybook(
                 cpy2, (cobol_serde_u32_t)strlen(cpy2), "ACCT-PACK", 9u,
                 COBOL_SERDE_CPY_FREE, COBOL_SERDE_CASE_SNAKE,
                 &e_pack) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_field_from_str(e_pack, "pack_ok", 7u, NULL,
                                             fbytes, 3u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_validate_field(e_pack, fbytes, 3u, NULL) ==
             COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_enum_from_copybook(
                 cpy2, (cobol_serde_u32_t)strlen(cpy2), "ACCT-HUGE", 9u,
                 COBOL_SERDE_CPY_FREE, COBOL_SERDE_CASE_SNAKE,
                 &e_huge) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_from_copybook(
                 cpy2, (cobol_serde_u32_t)strlen(cpy2), "STR-NUM", 7u,
                 COBOL_SERDE_CPY_FREE, COBOL_SERDE_CASE_SNAKE,
                 &e_sn) == COBOL_SERDE_OK);
  memcpy(fbytes, "12", 2u);
  CSRD_CHECK(cobol_serde_enum_validate_field(e_sn, fbytes, 2u, NULL) ==
             COBOL_SERDE_OK);
  {
    cobol_serde_enum_t *e_flt = NULL;
    double dv = 0.5;
    CSRD_CHECK(cobol_serde_enum_from_copybook(
                   cpy2, (cobol_serde_u32_t)strlen(cpy2), "ACCT-FLT", 8u,
                   COBOL_SERDE_CPY_FREE, COBOL_SERDE_CASE_SNAKE,
                   &e_flt) == COBOL_SERDE_OK);
    memcpy(fbytes, &dv, 8u);
    CSRD_CHECK(cobol_serde_enum_validate_field(e_flt, fbytes, 8u, NULL) ==
               COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_enum_free(e_flt) == COBOL_SERDE_OK);
  }

  /* Deterministic OOM sweeps across imperative builder, THRU copybook,
   * field_from_str (string & numeric), and enum_arr_to_json */
  for (step = 1; step <= 60; step++) {
    cobol_serde_enum_t *oe = NULL;
    cobol_serde_val_t *oa = NULL;
    const cobol_serde_i32_t arr2[2] = {0, 1};
    cobol_serde_error_t orc;
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    orc = cobol_serde_enum_new("OOM-ENM", 7u, 0, &oe);
    if (orc == COBOL_SERDE_OK) {
      orc = cobol_serde_enum_add_variant(oe, "V-0", 3u, "v0", 2u, 0, 0);
    }
    if (orc == COBOL_SERDE_OK) {
      orc = cobol_serde_enum_add_variant(oe, "V-1", 3u, "v1", 2u, 1, 0);
    }
    if (orc == COBOL_SERDE_OK) {
      orc = cobol_serde_enum_add_alias(oe, 0u, "zero", 4u);
    }
    if (orc == COBOL_SERDE_OK) {
      orc = cobol_serde_enum_arr_to_json(oe, arr2, 2u, &oa);
    }
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    if (oa) {
      CSRD_CHECK(cobol_serde_val_free(oa) == COBOL_SERDE_OK);
    }
    if (oe) {
      CSRD_CHECK(cobol_serde_enum_free(oe) == COBOL_SERDE_OK);
    }
    if (orc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
  }

  for (step = 1; step <= 180; step++) {
    cobol_serde_enum_t *oe = NULL;
    cobol_serde_error_t orc;
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    orc = cobol_serde_enum_from_copybook(
        cpy, (cobol_serde_u32_t)strlen(cpy), "ACCT-STATE", 10u,
        COBOL_SERDE_CPY_FREE, COBOL_SERDE_CASE_SNAKE, &oe);
    if (orc == COBOL_SERDE_OK) {
      orc = cobol_serde_enum_field_from_str(oe, "state_active", 12u, NULL,
                                            fbytes, 2u);
    }
    if (orc == COBOL_SERDE_OK) {
      orc = cobol_serde_enum_field_from_str(e_tier, "tierVip", 7u, NULL, fbytes,
                                            3u);
    }
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    if (oe) {
      CSRD_CHECK(cobol_serde_enum_free(oe) == COBOL_SERDE_OK);
    }
    if (orc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
  }

  CSRD_CHECK(cobol_serde_enum_free(e_sn) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_free(e_huge) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_free(e_pack) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_free(e_bin) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_free(e_tier) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_free(e_state) == COBOL_SERDE_OK);
  return 0;
}

/**
 * @brief Entry point for Module I enum & level-88 test suite.
 * @return `0` on full pass, non-zero on failure.
 */
int main(void) {
  int rc = test_imperative_enum_and_json_array();
  if (rc != 0) {
    return rc;
  }
  rc = test_copybook_level88_and_wire_fields();
  if (rc != 0) {
    return rc;
  }
  rc = puts("PASS: test_enum_serde");
  return (rc < 0) ? 1 : 0;
}

/** @} */

/**
 * @file test_json_dom_query_patch_schema.c
 * @brief Unit tests for Modules A-H: JSON parsing & options, DOM values,
 * objects, arrays, dot-paths, JCS & NDJSON serialization, Pointer, JSONPath,
 * Merge Patch, JSON Patch, Schema Draft 2020-12, and 1-byte push streaming.
 * @defgroup cobol_serde_tests_json JSON DOM, Query, Patch, Schema & Push Suite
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
 * @brief Tests Modules A & B: parsing options, diagnostics, handle guards,
 * value constructors, scalar extractors, OOM paths, and legacy slot vacating.
 * @return `0` on success, non-zero on failure.
 */
static int test_parse_and_value_edges(void) {
  char buf[512];
  cobol_serde_u32_t len = 0u;
  cobol_serde_parse_opts_t popts;
  cobol_serde_wire_opts_t wopts;
  cobol_serde_diag_t diag;
  cobol_serde_val_t *root = NULL;
  cobol_serde_val_t *copy = NULL;
  cobol_serde_val_t *tmpv = NULL;
  cobol_serde_obj_t *obj = NULL;
  cobol_serde_arr_t *arr = NULL;
  cobol_serde_json_type_t jtype = COBOL_SERDE_JSON_ERROR;
  cobol_serde_i32_t eq = 0;
  cobol_serde_i32_t flag = 0;
  cobol_serde_u32_t ln = 0u;
  cobol_serde_u32_t col = 0u;
  cobol_serde_u32_t off = 0u;
  cobol_serde_u32_t slot = 0u;
  cobol_serde_u32_t gen = 0u;
  cobol_serde_i64_t i64 = 0;
  cobol_serde_u64_t u64 = 0u;
  double f64 = 0.0;
  cobol_serde_i128_t i128_in;
  cobol_serde_i128_t i128_out;
  cobol_serde_decimal_t dec_in;
  cobol_serde_decimal_t dec_out;
  struct cobol_serde_val bad_val;
  struct cobol_serde_val stale_val;
  struct cobol_serde_obj bad_obj;
  struct cobol_serde_obj stale_obj;
  struct cobol_serde_arr bad_arr;
  struct cobol_serde_arr stale_arr;
  const char *commented =
      "/* hdr */\n{\n  \"a\": 1, // trailing\n  \"b\": [true, 2],\n}";

  memset(&bad_val, 0, sizeof(bad_val));
  bad_val.magic = 0x11111111u;
  memset(&stale_val, 0, sizeof(stale_val));
  stale_val.magic = CSRD_FREED_MAGIC;
  memset(&bad_obj, 0, sizeof(bad_obj));
  bad_obj.magic = 0x11111111u;
  memset(&stale_obj, 0, sizeof(stale_obj));
  stale_obj.magic = CSRD_FREED_MAGIC;
  memset(&bad_arr, 0, sizeof(bad_arr));
  bad_arr.magic = 0x11111111u;
  memset(&stale_arr, 0, sizeof(stale_arr));
  stale_arr.magic = CSRD_FREED_MAGIC;

  CSRD_CHECK(cobol_serde_version(buf, 64u, &len) == COBOL_SERDE_OK && len > 0u);
  CSRD_CHECK(cobol_serde_json_opts_default(&popts) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_wire_opts_default(&wopts) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_json_opts_default(NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_wire_opts_default(NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);

  /* Parse null guards, empty buffer, OOM with diag, default opts struct */
  CSRD_CHECK(cobol_serde_json_parse_opts("1", 1u, 1, NULL, NULL, &diag) ==
                 COBOL_SERDE_ERR_NULL_POINTER &&
             diag.err_code == (cobol_serde_i32_t)COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_json_parse_opts("1", 1u, 1, NULL, NULL, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_json_parse_opts(NULL, 1u, 1, NULL, &root, &diag) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_json_parse_opts(NULL, 0u, 1, NULL, &root, NULL) ==
             COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_json_parse_opts("1", 1u, 1, NULL, &root, &diag) ==
                 COBOL_SERDE_ERR_MEMORY &&
             diag.err_code == (cobol_serde_i32_t)COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);

  /* Explicit all-zero opts struct hits opts != NULL && all-zero branch */
  CSRD_CHECK(cobol_serde_json_opts_default(&popts) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_json_parse_opts("42", 2u, 1, &popts, &root, &diag) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(root) == COBOL_SERDE_OK);

  /* Individual parse option flags & failure probes */
  CSRD_CHECK(cobol_serde_json_parse("{\n  \"x\": ]\n}", 12u, 1, &root, &diag) ==
             COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(diag.line >= 2u && diag.column >= 1u);

  CSRD_CHECK(cobol_serde_json_opts_default(&popts) == COBOL_SERDE_OK);
  popts.allow_trailing_commas = 1;
  CSRD_CHECK(cobol_serde_json_parse_opts("[1,]", 4u, 1, &popts, &root, NULL) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(root) == COBOL_SERDE_OK);

  popts.allow_comments = 1;
  CSRD_CHECK(cobol_serde_json_parse_opts("{bad}", 5u, 1, &popts, &root, NULL) ==
             COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_json_parse_opts(
                 commented, (cobol_serde_u32_t)strlen(commented), 1, &popts,
                 &root, &diag) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_location(root, &ln, &col, &off) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_location(root, NULL, NULL, NULL) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_location(NULL, &ln, &col, &off) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_free(root) == COBOL_SERDE_OK);

  /* OOM inside cdd_json_parse_string_with_options (rc != ERR_PARSE) */
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_json_parse_opts("[1]", 3u, 1, &popts, &root, NULL) ==
             COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);

  /* Duplicate keys & real syntax error under reject_duplicate_keys + max_depth
   */
  CSRD_CHECK(cobol_serde_json_opts_default(&popts) == COBOL_SERDE_OK);
  popts.reject_duplicate_keys = 1;
  CSRD_CHECK(cobol_serde_json_parse_opts("{\"k\":1,\"k\":2}", 13u, 1, &popts,
                                         &root,
                                         &diag) == COBOL_SERDE_ERR_DUP_KEY);
  popts.max_depth = 2u;
  CSRD_CHECK(cobol_serde_json_parse_opts("{bad}", 5u, 1, &popts, &root, NULL) ==
             COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_json_parse_opts("[[[1]]]", 7u, 1, &popts, &root,
                                         &diag) == COBOL_SERDE_ERR_DEPTH_LIMIT);

  /* csrd_check_depth paths: empty nested containers passing cdd parser first */
  CSRD_CHECK(cobol_serde_json_opts_default(&popts) == COBOL_SERDE_OK);
  popts.max_depth = 1u;
  CSRD_CHECK(cobol_serde_json_parse_opts("{\"a\":1}", 7u, 1, &popts, &root,
                                         &diag) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(root) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_json_parse_opts("[1]", 3u, 1, &popts, &root, NULL) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(root) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_json_parse_opts("{\"a\":1,\"b\":{}}", 15u, 1, &popts,
                                         &root,
                                         &diag) == COBOL_SERDE_ERR_DEPTH_LIMIT);
  CSRD_CHECK(cobol_serde_json_parse_opts("[1,[]]", 6u, 1, &popts, &root,
                                         NULL) == COBOL_SERDE_ERR_DEPTH_LIMIT);

  /* json_parse_file guards & errors */
  CSRD_CHECK(cobol_serde_json_parse_file(NULL, 4u, &root, &diag) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_json_parse_file("a.json", 6u, NULL, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_json_parse_file("a.json", 0u, &root, &diag) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_json_parse_file("a.json", 6u, &root, NULL) ==
             COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_json_parse_file("nonexistent_xyz_999.json", 24u, &root,
                                         &diag) == COBOL_SERDE_ERR_IO);
  CSRD_CHECK(cobol_serde_json_parse_file("nonexistent_xyz_999.json", 24u, &root,
                                         NULL) == COBOL_SERDE_ERR_IO);

  /* Handle check guards (NULL, stale, wrong magic, raw == NULL) */
  CSRD_CHECK(cobol_serde_val_free(NULL) == COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_free(&stale_val) == COBOL_SERDE_ERR_STALE_HANDLE);
  CSRD_CHECK(cobol_serde_val_free(&bad_val) == COBOL_SERDE_ERR_INVALID_HANDLE);
  bad_val.magic = COBOL_SERDE_MAGIC_VAL;
  bad_val.raw = NULL;
  CSRD_CHECK(cobol_serde_val_free(&bad_val) == COBOL_SERDE_ERR_INVALID_HANDLE);

  CSRD_CHECK(cobol_serde_obj_free(NULL) == COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_free(&stale_obj) == COBOL_SERDE_ERR_STALE_HANDLE);
  CSRD_CHECK(cobol_serde_obj_free(&bad_obj) == COBOL_SERDE_ERR_INVALID_HANDLE);
  bad_obj.magic = COBOL_SERDE_MAGIC_OBJ;
  bad_obj.raw = NULL;
  CSRD_CHECK(cobol_serde_obj_free(&bad_obj) == COBOL_SERDE_ERR_INVALID_HANDLE);

  CSRD_CHECK(cobol_serde_arr_free(NULL) == COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_free(&stale_arr) == COBOL_SERDE_ERR_STALE_HANDLE);
  CSRD_CHECK(cobol_serde_arr_free(&bad_arr) == COBOL_SERDE_ERR_INVALID_HANDLE);
  bad_arr.magic = COBOL_SERDE_MAGIC_ARR;
  bad_arr.raw = NULL;
  CSRD_CHECK(cobol_serde_arr_free(&bad_arr) == COBOL_SERDE_ERR_INVALID_HANDLE);

  /* Slot registration + direct free vacates slot for val, obj, arr */
  CSRD_CHECK(cobol_serde_val_new_object(&root) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_as_object(root, &obj) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_OBJ, obj, &slot,
                                          &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_free(obj) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, root, &slot,
                                          &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(root) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_val_new_array(&root) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_as_array(root, &arr) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_ARR, arr, &slot,
                                          &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_free(arr) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(root) == COBOL_SERDE_OK);

  /* Value constructors NULL guards & OOM paths */
  CSRD_CHECK(cobol_serde_val_new_object(NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_new_array(NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_new_null(NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_new_bool(0, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_new_f64(1.0, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_new_i64(1, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_new_u64(1u, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  i128_in.low = 1u;
  i128_in.high = 0;
  CSRD_CHECK(cobol_serde_val_new_i128(NULL, &tmpv) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_new_i128(&i128_in, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_new_u128(NULL, &tmpv) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_new_u128(&i128_in, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_decimal_from_i64(42, 0u, &dec_in) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_new_decimal(NULL, &tmpv) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_new_decimal(&dec_in, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_new_bytes_str("A", 1u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_new_bytes_str(NULL, 1u, &tmpv) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_new_bytes_str(NULL, 0u, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_new_str("A", 1u, 1, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_new_str(NULL, 1u, 1, &tmpv) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_new_str(NULL, 0u, 1, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_new_str("   ", 3u, 1, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_new_str("A\0 ", 3u, 1, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_new_str("A ", 2u, 0, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);

  /* OOM across every val_new_* constructor */
  {
    cobol_serde_i32_t k;
    for (k = 1; k <= 4; k++) {
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_val_new_object(&tmpv) == COBOL_SERDE_OK) {
        CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
        CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_val_new_array(&tmpv) == COBOL_SERDE_OK) {
        CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
        CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_val_new_null(&tmpv) == COBOL_SERDE_OK) {
        CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
        CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_val_new_bool(0, &tmpv) == COBOL_SERDE_OK) {
        CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
        CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_val_new_f64(1.5, &tmpv) == COBOL_SERDE_OK) {
        CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
        CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_val_new_i64(1, &tmpv) == COBOL_SERDE_OK) {
        CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
        CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_val_new_u64(1u, &tmpv) == COBOL_SERDE_OK) {
        CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
        CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_val_new_i128(&i128_in, &tmpv) == COBOL_SERDE_OK) {
        CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
        CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_val_new_u128(&i128_in, &tmpv) == COBOL_SERDE_OK) {
        CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
        CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_val_new_bytes_str("AB", 2u, &tmpv) == COBOL_SERDE_OK) {
        CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
        CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
      }
    }
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  }

  /* val_new_decimal: integer decimal (raw_num_str already set), bad dec, OOM */
  CSRD_CHECK(cobol_serde_val_new_decimal(&dec_in, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
  {
    cobol_serde_decimal_t bad_dec;
    cobol_serde_i32_t k;
    memset(&bad_dec, 0, sizeof(bad_dec));
    bad_dec.scale = 39u;
    CSRD_CHECK(cobol_serde_val_new_decimal(&bad_dec, &tmpv) ==
               COBOL_SERDE_ERR_DECIMAL_SYNTAX);
    CSRD_CHECK(cobol_serde_decimal_from_str("12.34", 5u, &dec_in) ==
               COBOL_SERDE_OK);
    for (k = 1; k <= 6; k++) {
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_val_new_decimal(&dec_in, &tmpv) == COBOL_SERDE_OK) {
        CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
        CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
        break;
      }
    }
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  }

  /* Scalar roundtrips, type mismatches, overflows, and NULL guards */
  CSRD_CHECK(cobol_serde_val_new_null(&root) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_deep_copy(NULL, &copy) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_deep_copy(root, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_equals(NULL, root, &eq) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_equals(root, NULL, &eq) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_equals(root, root, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_get_type(NULL, &jtype) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_get_type(root, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_get_type(root, &jtype) == COBOL_SERDE_OK &&
             jtype == COBOL_SERDE_JSON_NULL);

  /* Type mismatches against JSONNull */
  CSRD_CHECK(cobol_serde_val_get_bool(NULL, &flag) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_get_bool(root, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_get_bool(root, &flag) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_val_get_f64(NULL, &f64) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_get_f64(root, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_get_f64(root, &f64) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_val_get_i64(NULL, &i64) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_get_i64(root, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_get_i64(root, &i64) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_val_get_u64(NULL, &u64) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_get_u64(root, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_get_u64(root, &u64) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_val_get_i128(NULL, &i128_out) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_get_i128(root, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_get_i128(root, &i128_out) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_val_get_u128(NULL, &i128_out) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_get_u128(root, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_get_u128(root, &i128_out) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_val_get_raw_num_str(NULL, buf, 16u, &len) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_get_raw_num_str(root, buf, 16u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_get_raw_num_str(root, NULL, 16u, &len) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_get_raw_num_str(root, NULL, 0u, &len) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_val_get_decimal(NULL, &dec_out) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_get_decimal(root, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_get_decimal(root, &dec_out) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_val_get_str(NULL, buf, 16u, &len) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_get_str(root, buf, 16u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_get_str(root, NULL, 16u, &len) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_get_str(root, NULL, 0u, &len) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_val_get_str_len(NULL, &len) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_get_str_len(root, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_get_str_len(root, &len) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_val_as_object(NULL, &obj) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_as_object(root, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_as_object(root, &obj) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_val_as_array(NULL, &arr) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_as_array(root, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_val_as_array(root, &arr) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_obj_to_val(NULL, &tmpv) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_to_val(NULL, &tmpv) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_val_free(root) == COBOL_SERDE_OK);

  /* Numeric range overflows & raw_num_str fallback on f64 + string decimal */
  CSRD_CHECK(cobol_serde_val_new_bool(1, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_bool(tmpv, &flag) == COBOL_SERDE_OK &&
             flag == 1);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_val_new_f64(3.25, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_f64(tmpv, &f64) == COBOL_SERDE_OK &&
             f64 == 3.25);
  CSRD_CHECK(cobol_serde_val_get_raw_num_str(tmpv, buf, 64u, &len) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_raw_num_str(tmpv, buf, 64u, &len) ==
             COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);

  /* Numeric overflow across get_i64, get_u64, get_i128, get_u128 */
  CSRD_CHECK(cobol_serde_val_new_u64(~(cobol_serde_u64_t)0u, &tmpv) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_i64(tmpv, &i64) ==
             COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_val_new_i64(-1, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_u64(tmpv, &u64) ==
             COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
  CSRD_CHECK(cobol_serde_val_get_u128(tmpv, &i128_out) ==
             COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);

  i128_in.low = 0u;
  i128_in.high = -1;
  CSRD_CHECK(cobol_serde_val_new_u128(&i128_in, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_i128(tmpv, &i128_out) ==
             COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);

  /* String value -> val_get_decimal */
  CSRD_CHECK(cobol_serde_val_new_str("123.45 ", 7u, 1, &tmpv) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_decimal(tmpv, &dec_out) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);

  /* Valid 64-bit & 128-bit & decimal roundtrips */
  {
    cobol_serde_i64_t big_i64 =
        -((cobol_serde_i64_t)(((cobol_serde_u64_t)1u) << 53)) -
        (cobol_serde_i64_t)1;
    cobol_serde_u64_t big_u64 =
        (~(cobol_serde_u64_t)0u) - (cobol_serde_u64_t)5u;
    CSRD_CHECK(cobol_serde_val_new_i64(big_i64, &tmpv) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_val_get_i64(tmpv, &i64) == COBOL_SERDE_OK &&
               i64 == big_i64);
    CSRD_CHECK(cobol_serde_val_get_raw_num_str(tmpv, buf, 64u, &len) ==
               COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);

    CSRD_CHECK(cobol_serde_val_new_u64(big_u64, &tmpv) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_val_get_u64(tmpv, &u64) == COBOL_SERDE_OK &&
               u64 == big_u64);
    CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
  }

  i128_in.low = (cobol_serde_u64_t)123456789UL;
  i128_in.high = (cobol_serde_i64_t)-2;
  CSRD_CHECK(cobol_serde_val_new_i128(&i128_in, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_i128(tmpv, &i128_out) == COBOL_SERDE_OK);
  CSRD_CHECK(i128_out.low == i128_in.low && i128_out.high == i128_in.high);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);

  i128_in.low = (cobol_serde_u64_t)999u;
  i128_in.high = (cobol_serde_i64_t)5;
  CSRD_CHECK(cobol_serde_val_new_u128(&i128_in, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_u128(tmpv, &i128_out) == COBOL_SERDE_OK);
  CSRD_CHECK(i128_out.low == (cobol_serde_u64_t)999u &&
             i128_out.high == (cobol_serde_i64_t)5);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_decimal_from_str("98765432109876543210.99", 23u,
                                          &dec_in) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_new_decimal(&dec_in, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_decimal(tmpv, &dec_out) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_cmp(&dec_in, &dec_out, &eq) ==
                 COBOL_SERDE_OK &&
             eq == 0);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_val_new_str("COBOL   ", 8u, 1, &tmpv) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_str_len(tmpv, &len) == COBOL_SERDE_OK &&
             len == 5u);
  CSRD_CHECK(cobol_serde_val_get_str(tmpv, buf, 16u, &len) == COBOL_SERDE_OK &&
             len == 5u && memcmp(buf, "COBOL   ", 8u) == 0);
  CSRD_CHECK(cobol_serde_val_get_str(tmpv, NULL, 0u, &len) ==
             COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_val_new_bytes_str("A\0B", 3u, &tmpv) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_str_len(tmpv, &len) == COBOL_SERDE_OK &&
             len == 3u);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
  return 0;
}

/**
 * @brief Tests Modules C & D: `JSON_Object` and `JSON_Array` full lifecycle,
 * dot-paths, invalid handles, NULL guards, missing keys, OOB, and OOM paths.
 * @return `0` on success, non-zero on failure.
 */
static int test_object_and_array_edges(void) {
  char buf[512];
  cobol_serde_u32_t len = 0u;
  cobol_serde_val_t *root = NULL;
  cobol_serde_val_t *copy = NULL;
  cobol_serde_val_t *tmpv = NULL;
  cobol_serde_obj_t *obj = NULL;
  cobol_serde_obj_t *child_obj = NULL;
  cobol_serde_arr_t *arr = NULL;
  cobol_serde_arr_t *child_arr = NULL;
  cobol_serde_i32_t eq = 0;
  cobol_serde_i32_t flag = 0;
  cobol_serde_u32_t cnt = 0u;
  cobol_serde_i64_t i64 = 0;
  cobol_serde_u64_t u64 = 0u;
  double f64 = 0.0;
  cobol_serde_i128_t i128_in;
  cobol_serde_i128_t i128_out;
  cobol_serde_decimal_t dec_in;
  cobol_serde_decimal_t dec_out;

  i128_in.low = 999u;
  i128_in.high = 5;
  CSRD_CHECK(cobol_serde_decimal_from_str("1234.56", 7u, &dec_in) ==
             COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_val_new_object(&root) == COBOL_SERDE_OK);
  /* OOM on val_as_object */
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_as_object(root, &obj) == COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_val_as_object(root, &obj) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_to_val(obj, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  /* OOM on borrowed csrd_val_wrap (is_owned == 0) */
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_to_val(obj, &tmpv) == COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_to_val(obj, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);

  /* Object inspection/getter invalid handles, NULL guards, OOB, missing keys */
  CSRD_CHECK(cobol_serde_obj_count(NULL, &cnt) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_count(obj, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_name_at(NULL, 0u, buf, 16u, &len) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_name_at(obj, 0u, buf, 16u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_name_at(obj, 0u, NULL, 16u, &len) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_name_at(obj, 0u, NULL, 0u, &len) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_obj_val_at(NULL, 0u, &tmpv) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_val_at(obj, 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_val_at(obj, 0u, &tmpv) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);

  CSRD_CHECK(cobol_serde_obj_has(NULL, "k", 1u, &flag) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_has(obj, "k", 1u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_has(obj, NULL, 1u, &flag) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_has_type(NULL, "k", 1u, COBOL_SERDE_JSON_NULL,
                                      &flag) == COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_has_type(obj, "k", 1u, COBOL_SERDE_JSON_NULL,
                                      NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_has_type(obj, NULL, 1u, COBOL_SERDE_JSON_NULL,
                                      &flag) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_dothas(NULL, "a.b", 3u, &flag) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_dothas(obj, "a.b", 3u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_dothas(obj, NULL, 3u, &flag) ==
             COBOL_SERDE_ERR_NULL_POINTER);

  CSRD_CHECK(cobol_serde_obj_get_val(NULL, "k", 1u, &tmpv) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_get_val(obj, "k", 1u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_get_val(obj, NULL, 1u, &tmpv) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_get_val(obj, "missing", 7u, &tmpv) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_get_obj(obj, "k", 1u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_get_obj(obj, "missing", 7u, &child_obj) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_get_arr(obj, "k", 1u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_get_arr(obj, "missing", 7u, &child_arr) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_get_str(obj, "missing", 7u, buf, 16u, &len) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_get_bool(obj, "missing", 7u, &flag) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_get_f64(obj, "missing", 7u, &f64) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_get_i64(obj, "missing", 7u, &i64) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_get_u64(obj, "missing", 7u, &u64) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_get_i128(obj, "missing", 7u, &i128_out) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_get_u128(obj, "missing", 7u, &i128_out) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_get_decimal(obj, "missing", 7u, &dec_out) ==
             COBOL_SERDE_ERR_NOT_FOUND);

  CSRD_CHECK(cobol_serde_obj_dotget_val(NULL, "a.b", 3u, &tmpv) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_dotget_val(obj, "a.b", 3u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_dotget_val(obj, NULL, 3u, &tmpv) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_dotget_val(obj, "a.b", 3u, &tmpv) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_dotget_str(obj, "a.b", 3u, buf, 16u, &len) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_dotget_i64(obj, "a.b", 3u, &i64) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_dotget_f64(obj, "a.b", 3u, &f64) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_dotget_bool(obj, "a.b", 3u, &flag) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_dotget_decimal(obj, "a.b", 3u, &dec_out) ==
             COBOL_SERDE_ERR_NOT_FOUND);

  /* Object mutator invalid-handle, bad-arg, and OOM guards */
  CSRD_CHECK(cobol_serde_obj_set_val(NULL, "k", 1u, root) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_set_val(obj, "k", 1u, NULL) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_set_null(NULL, "k", 1u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_set_null(obj, NULL, 1u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_set_bool(NULL, "k", 1u, 0) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_set_str(NULL, "k", 1u, "v", 1u, 1) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_set_str(obj, "k", 1u, NULL, 1u, 1) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_set_str_raw(NULL, "k", 1u, "v", 1u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_set_str_raw(obj, "k", 1u, NULL, 1u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_set_f64(NULL, "k", 1u, 1.0) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_set_i64(NULL, "k", 1u, 1) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_set_u64(NULL, "k", 1u, 1u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_set_i128(NULL, "k", 1u, &i128_in) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_set_i128(obj, "k", 1u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_set_u128(NULL, "k", 1u, &i128_in) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_set_u128(obj, "k", 1u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_set_decimal(NULL, "k", 1u, &dec_in) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_set_decimal(obj, "k", 1u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);

  CSRD_CHECK(cobol_serde_obj_dotset_val(NULL, "a.b", 3u, root) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_dotset_val(obj, "a.b", 3u, NULL) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_dotset_null(NULL, "a.b", 3u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_dotset_null(obj, NULL, 3u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_dotset_bool(NULL, "a.b", 3u, 0) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_dotset_str(NULL, "a.b", 3u, "v", 1u, 1) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_dotset_str(obj, "a.b", 3u, NULL, 1u, 1) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_dotset_f64(NULL, "a.b", 3u, 1.0) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_dotset_i64(NULL, "a.b", 3u, 1) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_dotset_decimal(NULL, "a.b", 3u, &dec_in) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_dotset_decimal(obj, "a.b", 3u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);

  CSRD_CHECK(cobol_serde_obj_remove(NULL, "k", 1u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_remove(obj, NULL, 1u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_remove(obj, "missing", 7u) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_dotremove(NULL, "a.b", 3u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_obj_dotremove(obj, NULL, 3u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_obj_dotremove(obj, "a.b", 3u) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_obj_clear(NULL) == COBOL_SERDE_ERR_INVALID_HANDLE);

  /* OOM sweeps across object setters/getters */
  CSRD_CHECK(cobol_serde_val_new_null(&tmpv) == COBOL_SERDE_OK);
  {
    cobol_serde_i32_t k;
    for (k = 1; k <= 6; k++) {
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_obj_set_val(obj, "ov", 2u, tmpv) != COBOL_SERDE_OK) {
        /* expected OOM */
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_obj_set_null(obj, "on", 2u) != COBOL_SERDE_OK) {
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_obj_set_bool(obj, "ob", 2u, 0) != COBOL_SERDE_OK) {
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_obj_set_f64(obj, "of", 2u, 1.0) != COBOL_SERDE_OK) {
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_obj_set_i64(obj, "oi", 2u, 1) != COBOL_SERDE_OK) {
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_obj_set_u64(obj, "ou", 2u, 1u) != COBOL_SERDE_OK) {
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_obj_dotset_val(obj, "od.v", 4u, tmpv) != COBOL_SERDE_OK) {
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_obj_dotset_null(obj, "od.n", 4u) != COBOL_SERDE_OK) {
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_obj_dotset_bool(obj, "od.b", 4u, 0) != COBOL_SERDE_OK) {
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_obj_dotset_f64(obj, "od.f", 4u, 1.0) != COBOL_SERDE_OK) {
      }
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(k) == COBOL_SERDE_OK);
      if (cobol_serde_obj_dotset_i64(obj, "od.i", 4u, 1) != COBOL_SERDE_OK) {
      }
    }
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_obj_has(obj, "k", 1u, &flag) ==
               COBOL_SERDE_ERR_MEMORY);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_obj_has_type(obj, "k", 1u, COBOL_SERDE_JSON_NULL,
                                        &flag) == COBOL_SERDE_ERR_MEMORY);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_obj_dothas(obj, "a.b", 3u, &flag) ==
               COBOL_SERDE_ERR_MEMORY);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  }
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_clear(obj) == COBOL_SERDE_OK);

  /* Happy-path object setters & getters */
  CSRD_CHECK(cobol_serde_obj_set_null(obj, "n", 1u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_set_bool(obj, "b", 1u, 1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_set_str(obj, "s", 1u, "VAL  ", 5u, 1) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_set_str_raw(obj, "r", 1u, "X\0Y", 3u) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_set_f64(obj, "f", 1u, 1.5) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_set_i64(obj, "i", 1u, -42) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_set_u64(obj, "u", 1u, 42u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_set_i128(obj, "q", 1u, &i128_in) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_set_u128(obj, "w", 1u, &i128_in) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_set_decimal(obj, "d", 1u, &dec_in) ==
             COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_obj_dotset_str(obj, "nested.name", 11u, "MAINFRAME",
                                        9u, 1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_dotset_i64(obj, "nested.code", 11u, 77) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_dotset_f64(obj, "nested.rate", 11u, 2.5) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_dotset_bool(obj, "nested.ok", 9u, 1) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_dotset_null(obj, "nested.nil", 10u) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_dotset_decimal(obj, "nested.amt", 10u, &dec_in) ==
             COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_obj_has(obj, "s", 1u, &flag) == COBOL_SERDE_OK &&
             flag == 1);
  CSRD_CHECK(cobol_serde_obj_has_type(obj, "s", 1u, COBOL_SERDE_JSON_STRING,
                                      &flag) == COBOL_SERDE_OK &&
             flag == 1);
  CSRD_CHECK(cobol_serde_obj_dothas(obj, "nested.name", 11u, &flag) ==
                 COBOL_SERDE_OK &&
             flag == 1);
  CSRD_CHECK(cobol_serde_obj_get_str(obj, "s", 1u, buf, 16u, &len) ==
                 COBOL_SERDE_OK &&
             len == 3u);
  CSRD_CHECK(cobol_serde_obj_get_bool(obj, "b", 1u, &flag) == COBOL_SERDE_OK &&
             flag == 1);
  CSRD_CHECK(cobol_serde_obj_get_f64(obj, "f", 1u, &f64) == COBOL_SERDE_OK &&
             f64 == 1.5);
  CSRD_CHECK(cobol_serde_obj_get_i64(obj, "i", 1u, &i64) == COBOL_SERDE_OK &&
             i64 == -42);
  CSRD_CHECK(cobol_serde_obj_get_u64(obj, "u", 1u, &u64) == COBOL_SERDE_OK &&
             u64 == 42u);
  CSRD_CHECK(cobol_serde_obj_get_i128(obj, "q", 1u, &i128_out) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_get_u128(obj, "w", 1u, &i128_out) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_get_decimal(obj, "d", 1u, &dec_out) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_get_obj(obj, "nested", 6u, &child_obj) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_free(child_obj) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_obj_dotget_str(obj, "nested.name", 11u, buf, 32u,
                                        &len) == COBOL_SERDE_OK &&
             len == 9u);
  CSRD_CHECK(cobol_serde_obj_dotget_i64(obj, "nested.code", 11u, &i64) ==
                 COBOL_SERDE_OK &&
             i64 == 77);
  CSRD_CHECK(cobol_serde_obj_dotget_f64(obj, "nested.rate", 11u, &f64) ==
                 COBOL_SERDE_OK &&
             f64 == 2.5);
  CSRD_CHECK(cobol_serde_obj_dotget_bool(obj, "nested.ok", 9u, &flag) ==
                 COBOL_SERDE_OK &&
             flag == 1);
  CSRD_CHECK(cobol_serde_obj_dotget_decimal(obj, "nested.amt", 10u, &dec_out) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_dotget_val(obj, "nested.code", 11u, &tmpv) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_dotset_val(obj, "nested.copy", 11u, tmpv) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);

  /* Array operations, nested obj/arr getters, insert_val, guards & OOM */
  CSRD_CHECK(cobol_serde_val_new_array(&tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_as_array(tmpv, &arr) == COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_as_array(tmpv, &arr) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_to_val(arr, NULL) == COBOL_SERDE_ERR_NULL_POINTER);

  /* Array invalid-handle, NULL, and OOB guards */
  CSRD_CHECK(cobol_serde_arr_count(NULL, &cnt) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_count(arr, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_arr_get_val(NULL, 0u, &copy) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_get_val(arr, 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_arr_get_val(arr, 0u, &copy) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_get_obj(arr, 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_arr_get_obj(arr, 0u, &child_obj) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_get_arr(arr, 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_arr_get_arr(arr, 0u, &child_arr) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_get_str(arr, 0u, buf, 8u, &len) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_get_bool(arr, 0u, &flag) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_get_f64(arr, 0u, &f64) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_get_i64(arr, 0u, &i64) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_get_u64(arr, 0u, &u64) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_get_i128(arr, 0u, &i128_out) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_get_u128(arr, 0u, &i128_out) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_get_decimal(arr, 0u, &dec_out) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);

  CSRD_CHECK(cobol_serde_arr_append_val(NULL, root) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_append_val(arr, NULL) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_append_null(NULL) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_append_bool(NULL, 0) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_append_str(NULL, "a", 1u, 1) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_append_str(arr, NULL, 1u, 1) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_arr_append_f64(NULL, 1.0) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_append_i64(NULL, 1) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_append_u64(NULL, 1u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_append_i128(NULL, &i128_in) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_append_i128(arr, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_arr_append_u128(NULL, &i128_in) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_append_u128(arr, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_arr_append_decimal(NULL, &dec_in) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_append_decimal(arr, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);

  CSRD_CHECK(cobol_serde_arr_insert_val(NULL, 0u, root) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_insert_val(arr, 0u, NULL) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_insert_val(arr, 1u, root) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);

  CSRD_CHECK(cobol_serde_arr_replace_val(NULL, 0u, root) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_replace_val(arr, 0u, NULL) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_replace_val(arr, 0u, root) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_replace_null(NULL, 0u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_replace_null(arr, 0u) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_replace_bool(NULL, 0u, 0) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_replace_bool(arr, 0u, 0) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_replace_str(NULL, 0u, "a", 1u, 1) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_replace_str(arr, 0u, NULL, 1u, 1) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_arr_replace_f64(NULL, 0u, 1.0) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_replace_f64(arr, 0u, 1.0) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_replace_i64(NULL, 0u, 1) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);

  CSRD_CHECK(cobol_serde_arr_append_null(arr) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_append_bool(arr, 0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_append_bool(arr, 1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_append_str(arr, "ITEM ", 5u, 1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_append_f64(arr, 4.5) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_append_i64(arr, -7) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_append_u64(arr, 9u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_append_i128(arr, &i128_in) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_append_u128(arr, &i128_in) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_append_decimal(arr, &dec_in) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_remove(arr, 1u) == COBOL_SERDE_OK);

  /* Insert object & array into arr and test arr_get_obj / arr_get_arr */
  {
    cobol_serde_val_t *sub_o = NULL;
    cobol_serde_val_t *sub_a = NULL;
    cobol_serde_val_t *fresh_av = NULL;
    cobol_serde_arr_t *fresh_a = NULL;
    CSRD_CHECK(cobol_serde_val_new_object(&sub_o) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_val_new_array(&sub_a) == COBOL_SERDE_OK);

    /* Fresh zero-capacity arrays trigger resize OOM in append_val/insert_val */
    CSRD_CHECK(cobol_serde_val_new_array(&fresh_av) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_val_as_array(fresh_av, &fresh_a) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_append_val(fresh_a, sub_a) ==
               COBOL_SERDE_ERR_MEMORY);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(3) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_append_val(fresh_a, sub_a) ==
               COBOL_SERDE_ERR_MEMORY);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_insert_val(fresh_a, 0u, sub_a) ==
               COBOL_SERDE_ERR_MEMORY);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(3) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_insert_val(fresh_a, 0u, sub_a) ==
               COBOL_SERDE_ERR_MEMORY);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_free(fresh_a) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_val_free(fresh_av) == COBOL_SERDE_OK);

    CSRD_CHECK(cobol_serde_arr_clear(arr) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_append_null(arr) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_replace_val(arr, 0u, sub_o) ==
               COBOL_SERDE_ERR_MEMORY);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_replace_i64(arr, 0u, 5) ==
               COBOL_SERDE_ERR_MEMORY);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_clear(arr) == COBOL_SERDE_OK);

    CSRD_CHECK(cobol_serde_arr_append_null(arr) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_append_bool(arr, 1) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_append_str(arr, "ITEM ", 5u, 1) ==
               COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_append_f64(arr, 4.5) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_append_i64(arr, -7) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_append_u64(arr, 9u) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_append_i128(arr, &i128_in) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_append_u128(arr, &i128_in) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_append_decimal(arr, &dec_in) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_insert_val(arr, 9u, sub_o) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_insert_val(arr, 10u, sub_a) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_get_obj(arr, 9u, &child_obj) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_obj_free(child_obj) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_get_arr(arr, 10u, &child_arr) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_arr_free(child_arr) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_val_free(sub_o) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_val_free(sub_a) == COBOL_SERDE_OK);
  }

  CSRD_CHECK(cobol_serde_arr_count(arr, &cnt) == COBOL_SERDE_OK && cnt == 11u);
  CSRD_CHECK(cobol_serde_arr_get_bool(arr, 1u, &flag) == COBOL_SERDE_OK &&
             flag == 1);
  CSRD_CHECK(cobol_serde_arr_get_str(arr, 2u, buf, 16u, &len) ==
                 COBOL_SERDE_OK &&
             len == 4u);
  CSRD_CHECK(cobol_serde_arr_get_f64(arr, 3u, &f64) == COBOL_SERDE_OK &&
             f64 == 4.5);
  CSRD_CHECK(cobol_serde_arr_get_i64(arr, 4u, &i64) == COBOL_SERDE_OK &&
             i64 == -7);
  CSRD_CHECK(cobol_serde_arr_get_u64(arr, 5u, &u64) == COBOL_SERDE_OK &&
             u64 == 9u);
  CSRD_CHECK(cobol_serde_arr_get_i128(arr, 6u, &i128_out) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_get_u128(arr, 7u, &i128_out) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_get_decimal(arr, 8u, &dec_out) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_arr_replace_null(arr, 0u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_replace_bool(arr, 1u, 1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_replace_bool(arr, 1u, 0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_replace_str(arr, 2u, "NEW", 3u, 1) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_replace_f64(arr, 3u, 8.5) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_replace_f64(arr, 99u, 8.5) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_replace_i64(arr, 4u, 99) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_replace_decimal(NULL, 8u, &dec_in) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_replace_decimal(arr, 8u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_arr_replace_decimal(arr, 8u, &dec_in) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_remove(NULL, 0u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_arr_remove(arr, 99u) == COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_arr_remove(arr, 10u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_clear(NULL) == COBOL_SERDE_ERR_INVALID_HANDLE);

  CSRD_CHECK(cobol_serde_obj_set_val(obj, "arr", 3u, tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_clear(arr) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_free(arr) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_obj_get_arr(obj, "arr", 3u, &child_arr) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_to_val(child_arr, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_free(child_arr) == COBOL_SERDE_OK);

  /* Deep copy & equality */
  CSRD_CHECK(cobol_serde_val_deep_copy(root, &copy) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_equals(root, copy, &eq) == COBOL_SERDE_OK &&
             eq == 1);
  CSRD_CHECK(cobol_serde_val_free(copy) == COBOL_SERDE_OK);

  /* Member enumeration & removals */
  CSRD_CHECK(cobol_serde_obj_count(obj, &cnt) == COBOL_SERDE_OK && cnt >= 10u);
  CSRD_CHECK(cobol_serde_obj_name_at(obj, 0u, buf, 32u, &len) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_val_at(obj, 0u, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_get_val(obj, "s", 1u, &tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(tmpv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_dotremove(obj, "nested.nil", 10u) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_remove(obj, "n", 1u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_clear(obj) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_free(obj) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(root) == COBOL_SERDE_OK);
  return 0;
}

/**
 * @brief Tests Modules E-H: JCS & file/NDJSON serialization, JSON Pointer,
 * JSONPath, Merge Patch, JSON Patch (`diff` + `apply`), Schema Draft 2020-12,
 * and 1-byte chunked push streaming with all error/OOM guards.
 * @return `0` on success, non-zero on failure.
 */
static int test_ser_query_patch_schema_and_push(void) {
  char buf[1024];
  cobol_serde_u32_t len = 0u;
  cobol_serde_u32_t sz = 0u;
  cobol_serde_u32_t slot = 0u;
  cobol_serde_u32_t gen = 0u;
  cobol_serde_val_t *v1 = NULL;
  cobol_serde_val_t *v2 = NULL;
  cobol_serde_val_t *v3 = NULL;
  cobol_serde_val_t *patch = NULL;
  cobol_serde_arr_t *arr = NULL;
  cobol_serde_push_t *push = NULL;
  cobol_serde_type_t *th = NULL;
  cobol_serde_i32_t eq = 0;
  cobol_serde_i32_t depth = 0;
  cobol_serde_i32_t in_str = 0;
  struct cobol_serde_type bad_type;
  struct cobol_serde_type stale_type;
  struct cobol_serde_push bad_push;
  struct cobol_serde_push stale_push;
  const char *tmp_path = "test_tmp_serde.json";
  const char *stream_doc = "{\"service\":\"cics\",\"items\":[10,20,30]}";
  size_t idx;
  int rm_rc;

  memset(&bad_type, 0, sizeof(bad_type));
  bad_type.magic = 0x22222222u;
  memset(&stale_type, 0, sizeof(stale_type));
  stale_type.magic = CSRD_FREED_MAGIC;
  memset(&bad_push, 0, sizeof(bad_push));
  bad_push.magic = 0x33333333u;
  memset(&stale_push, 0, sizeof(stale_push));
  stale_push.magic = CSRD_FREED_MAGIC;

  /* Module E: Serialization & NDJSON guards, modes, files, and OOM */
  CSRD_CHECK(cobol_serde_json_parse("{\"z\":1.0,\"a\":2}", 15u, 1, &v1, NULL) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(
      cobol_serde_json_serialized_size(NULL, COBOL_SERDE_SER_COMPACT, &sz) ==
      COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(
      cobol_serde_json_serialized_size(v1, COBOL_SERDE_SER_COMPACT, NULL) ==
      COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(
      cobol_serde_json_serialized_size(v1, (cobol_serde_ser_mode_t)99, &sz) ==
      COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_json_serialized_size(v1, COBOL_SERDE_SER_CANONICAL_JCS,
                                              &sz) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_json_serialize(NULL, COBOL_SERDE_SER_COMPACT, buf,
                                        1024u, &len) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_json_serialize(v1, COBOL_SERDE_SER_COMPACT, buf, 1024u,
                                        NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_json_serialize(v1, COBOL_SERDE_SER_COMPACT, NULL,
                                        1024u,
                                        &len) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_json_serialize(v1, (cobol_serde_ser_mode_t)99, NULL,
                                        0u,
                                        &len) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_json_serialize(v1, COBOL_SERDE_SER_COMPACT, NULL, 0u,
                                        &len) == COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_json_serialize(v1, COBOL_SERDE_SER_CANONICAL_JCS, buf,
                                        1024u, &len) == COBOL_SERDE_OK);
  CSRD_CHECK(len == sz && memcmp(buf, "{\"a\":2,\"z\":1}", 13u) == 0);
  CSRD_CHECK(cobol_serde_json_serialize(v1, COBOL_SERDE_SER_PRETTY, buf, 1024u,
                                        &len) == COBOL_SERDE_OK);

  /* File roundtrip (compact & pretty) + error guards */
  CSRD_CHECK(cobol_serde_json_serialize_file(NULL, 0, tmp_path, 5u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_json_serialize_file(v1, 0, NULL, 5u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_json_serialize_file(v1, 0, tmp_path, 0u) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_json_serialize_file(v1, 0, tmp_path, 5u) ==
             COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_json_serialize_file(v1, 0,
                                             "/nonexistent_dir_xyz/out.json",
                                             29u) == COBOL_SERDE_ERR_IO);

  CSRD_CHECK(cobol_serde_json_serialize_file(
                 v1, 0, tmp_path, (cobol_serde_u32_t)strlen(tmp_path)) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_json_serialize_file(
                 v1, 1, tmp_path, (cobol_serde_u32_t)strlen(tmp_path)) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_json_parse_file(tmp_path,
                                         (cobol_serde_u32_t)strlen(tmp_path),
                                         &v2, NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_equals(v1, v2, &eq) == COBOL_SERDE_OK && eq == 1);
  rm_rc = remove(tmp_path);
  CSRD_CHECK(rm_rc == 0);
  CSRD_CHECK(cobol_serde_val_free(v2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(v1) == COBOL_SERDE_OK);

  /* NDJSON line, multi-line str, serialize, and error/OOM paths */
  CSRD_CHECK(cobol_serde_ndjson_parse_line("1", 1u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_ndjson_parse_line(NULL, 1u, &v1) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_ndjson_parse_line(NULL, 0u, &v1) ==
             COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ndjson_parse_line("1", 1u, &v1) ==
             COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ndjson_parse_line("{\"id\":1}\n", 9u, &v1) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(v1) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_ndjson_parse_str("1", 1u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_ndjson_parse_str(NULL, 1u, &v1) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_ndjson_parse_str("{bad}\n", 6u, &v1) ==
             COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ndjson_parse_str("1", 1u, &v1) ==
             COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ndjson_parse_str(NULL, 0u, &v1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(v1) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_ndjson_parse_str("{\"id\":1}\n{\"id\":2}\n", 18u,
                                          &v1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_as_array(v1, &arr) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ndjson_serialize(NULL, buf, 1024u, &len) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_ndjson_serialize(arr, buf, 1024u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_ndjson_serialize(arr, NULL, 1024u, &len) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_ndjson_serialize(arr, NULL, 0u, &len) ==
             COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ndjson_serialize(arr, buf, 1024u, &len) ==
             COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ndjson_serialize(arr, buf, 1024u, &len) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(len == 18u && memcmp(buf, "{\"id\":1}\n{\"id\":2}\n", 18u) == 0);
  CSRD_CHECK(cobol_serde_arr_free(arr) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(v1) == COBOL_SERDE_OK);

  /* Module F: RFC 6901 JSON Pointer escape/unescape/get/set/remove */
  CSRD_CHECK(cobol_serde_ptr_escape("a", 1u, 1, buf, 8u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_ptr_escape("a", 1u, 1, NULL, 8u, &len) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_ptr_escape(NULL, 1u, 1, buf, 8u, &len) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_ptr_escape(NULL, 0u, 1, NULL, 0u, &len) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_escape("a", 1u, 1, buf, 8u, &len) ==
             COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_escape("a", 1u, 1, buf, 8u, &len) ==
             COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_escape("a/b~c", 5u, 1, buf, 64u, &len) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(len == 7u && memcmp(buf, "a~1b~0c", 7u) == 0);

  CSRD_CHECK(cobol_serde_ptr_unescape("a", 1u, 1, buf, 8u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_ptr_unescape("a", 1u, 1, NULL, 8u, &len) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_ptr_unescape(NULL, 1u, 1, buf, 8u, &len) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_ptr_unescape(NULL, 0u, 1, NULL, 0u, &len) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_unescape("~2", 2u, 1, buf, 8u, &len) ==
             COBOL_SERDE_ERR_POINTER_SYNTAX);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_unescape("a", 1u, 1, buf, 8u, &len) ==
             COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_unescape("a", 1u, 1, buf, 8u, &len) ==
             COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_unescape("a~1b~0c", 7u, 1, buf, 64u, &len) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(len == 5u && memcmp(buf, "a/b~c", 5u) == 0);

  CSRD_CHECK(cobol_serde_json_parse("{\"u\":{\"name\":\"ADA\"},\"k\":[5,9]}",
                                    30u, 1, &v1, NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_get(NULL, "", 0u, &v2) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_ptr_get(v1, "", 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_ptr_get(v1, NULL, 1u, &v2) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_get(v1, "/u", 2u, &v2) == COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  /* Empty pointer "" & URI fragment pointer "#/u/name" & ~0/~1/~2 syntax */
  CSRD_CHECK(cobol_serde_ptr_get(v1, NULL, 0u, &v2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(v2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_get(v1, "#/u/name", 8u, &v2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_get_str(v2, buf, 16u, &len) == COBOL_SERDE_OK &&
             len == 3u && memcmp(buf, "ADA", 3u) == 0);
  CSRD_CHECK(cobol_serde_val_free(v2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_get(v1, "/~0/~1", 6u, &v2) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_ptr_get(v1, "/~2", 3u, &v2) ==
             COBOL_SERDE_ERR_POINTER_SYNTAX);
  CSRD_CHECK(cobol_serde_ptr_get(v1, "bad_no_slash", 12u, &v2) ==
             COBOL_SERDE_ERR_POINTER_SYNTAX);

  CSRD_CHECK(cobol_serde_val_new_i64(42, &v2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_set(NULL, "/u/age", 6u, v2) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_ptr_set(v1, "/u/age", 6u, NULL) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_ptr_set(v1, NULL, 6u, v2) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_ptr_set(v1, "", 0u, v2) ==
             COBOL_SERDE_ERR_POINTER_SYNTAX);
  CSRD_CHECK(cobol_serde_ptr_set(v1, "   ", 3u, v2) ==
             COBOL_SERDE_ERR_POINTER_SYNTAX);
  CSRD_CHECK(cobol_serde_ptr_set(v1, "bad", 3u, v2) ==
             COBOL_SERDE_ERR_POINTER_SYNTAX);
  /* Invalid target parent in ptr_set (/u/name/sub where name is a string) */
  CSRD_CHECK(cobol_serde_ptr_set(v1, "/u/name/sub", 11u, v2) != COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_set(v1, "/u/age", 6u, v2) ==
             COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_set(v1, "/u/age", 6u, v2) ==
             COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_set(v1, "/u/age", 6u, v2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(v2) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_ptr_remove(NULL, "/k/0", 4u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_ptr_remove(v1, NULL, 4u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_ptr_remove(v1, "", 0u) ==
             COBOL_SERDE_ERR_POINTER_SYNTAX);
  CSRD_CHECK(cobol_serde_ptr_remove(v1, "   ", 3u) ==
             COBOL_SERDE_ERR_POINTER_SYNTAX);
  CSRD_CHECK(cobol_serde_ptr_remove(v1, "bad", 3u) ==
             COBOL_SERDE_ERR_POINTER_SYNTAX);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_remove(v1, "/k/0", 4u) == COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_ptr_remove(v1, "/k/0", 4u) == COBOL_SERDE_OK);

  /* RFC 9535 JSONPath */
  CSRD_CHECK(cobol_serde_path_get(NULL, "$.u", 3u, &v2) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_path_get(v1, "$.u", 3u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_path_get(v1, NULL, 3u, &v2) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_path_get(v1, "$.u", 3u, &v2) ==
             COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_path_get(v1, "$.u.name", 8u, &v2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(v2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_path_get(v1, "$.missing", 9u, &v2) ==
             COBOL_SERDE_ERR_NOT_FOUND);
  CSRD_CHECK(cobol_serde_path_get(v1, "not_jsonpath", 12u, &v2) ==
             COBOL_SERDE_ERR_JSONPATH_SYNTAX);
  CSRD_CHECK(cobol_serde_path_get(v1, "$[unclosed", 10u, &v2) ==
             COBOL_SERDE_ERR_JSONPATH_SYNTAX);

  CSRD_CHECK(cobol_serde_path_query(NULL, "$.k[*]", 6u, &v2) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_path_query(v1, "$.k[*]", 6u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_path_query(v1, NULL, 6u, &v2) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_path_query(v1, "bad", 3u, &v2) ==
             COBOL_SERDE_ERR_JSONPATH_SYNTAX);
  CSRD_CHECK(cobol_serde_path_query(v1, "$[unclosed", 10u, &v2) ==
             COBOL_SERDE_ERR_JSONPATH_SYNTAX);
  CSRD_CHECK(cobol_serde_path_query(v1, "$.k[*]", 6u, &v2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(v2) == COBOL_SERDE_OK);

  /* RFC 7396 Merge Patch & RFC 6902 JSON Patch (diff + apply + guards + OOM) */
  CSRD_CHECK(cobol_serde_json_parse("{\"u\":{\"name\":\"GRACE\",\"age\":null}}",
                                    33u, 1, &patch, NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_merge_patch(NULL, patch, &v2) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_merge_patch(v1, NULL, &v2) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_merge_patch(v1, patch, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_merge_patch(v1, patch, &v2) == COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_merge_patch(v1, patch, &v2) == COBOL_SERDE_OK);
  /* apply_patch type mismatch when patch is JSONObject */
  CSRD_CHECK(cobol_serde_apply_patch(v1, patch, &v3) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_val_free(patch) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_diff_patch(NULL, v2, &patch) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_diff_patch(v1, NULL, &patch) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_diff_patch(v1, v2, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_diff_patch(v1, v2, &patch) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_apply_patch(NULL, patch, &v3) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_apply_patch(v1, NULL, &v3) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_apply_patch(v1, patch, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_apply_patch(v1, patch, &v3) == COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_apply_patch(v1, patch, &v3) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_equals(v2, v3, &eq) == COBOL_SERDE_OK && eq == 1);
  CSRD_CHECK(cobol_serde_val_free(patch) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(v3) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(v2) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_json_parse(
                 "[{\"op\":\"test\",\"path\":\"/u/name\",\"value\":\"NO\"}]",
                 45u, 1, &patch, NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_apply_patch(v1, patch, &v2) ==
             COBOL_SERDE_ERR_PATCH_FAILED);
  CSRD_CHECK(cobol_serde_val_free(patch) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(v1) == COBOL_SERDE_OK);

  /* Module G: Draft 2020-12 JSON Schema validation & type_to_json_schema */
  {
    const char *sch =
        "{\"$defs\":{\"pos\":{\"type\":\"integer\",\"minimum\":1}},"
        "\"type\":\"object\",\"required\":[\"id\"],"
        "\"properties\":{\"id\":{\"$ref\":\"#/$defs/pos\"}}}";
    const char *cpy = "01 ITEM-REC.\n   05 ITEM-ID PIC 9(4).\n";

    CSRD_CHECK(cobol_serde_schema_validate(NULL, NULL) ==
               COBOL_SERDE_ERR_INVALID_HANDLE);
    CSRD_CHECK(cobol_serde_json_parse(sch, (cobol_serde_u32_t)strlen(sch), 1,
                                      &v1, NULL) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_json_parse("{\"id\":10}", 9u, 1, &v2, NULL) ==
               COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_schema_validate(v1, NULL) ==
               COBOL_SERDE_ERR_INVALID_HANDLE);
    CSRD_CHECK(cobol_serde_schema_validate(v1, v2) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_val_free(v2) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_val_free(v1) == COBOL_SERDE_OK);

    CSRD_CHECK(cobol_serde_schema_validate_str(NULL, 1u, "{}", 2u) ==
               COBOL_SERDE_ERR_NULL_POINTER);
    CSRD_CHECK(cobol_serde_schema_validate_str("{}", 2u, NULL, 2u) ==
               COBOL_SERDE_ERR_NULL_POINTER);
    CSRD_CHECK(cobol_serde_schema_validate_str("{bad", 4u, "{}", 2u) ==
               COBOL_SERDE_ERR_PARSE);
    CSRD_CHECK(cobol_serde_schema_validate_str("{}", 2u, "{bad", 4u) ==
               COBOL_SERDE_ERR_PARSE);
    CSRD_CHECK(
        cobol_serde_schema_validate_str(sch, (cobol_serde_u32_t)strlen(sch),
                                        "{\"id\":10}", 9u) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_schema_validate_str(
                   sch, (cobol_serde_u32_t)strlen(sch), "{\"id\":0}", 8u) ==
               COBOL_SERDE_ERR_SCHEMA_INVALID);

    /* cobol_serde_type_to_json_schema guards, OOM, truncation, valid */
    CSRD_CHECK(cobol_serde_type_to_json_schema(NULL, buf, 64u, &len) ==
               COBOL_SERDE_ERR_INVALID_HANDLE);
    CSRD_CHECK(cobol_serde_type_to_json_schema(&stale_type, buf, 64u, &len) ==
               COBOL_SERDE_ERR_STALE_HANDLE);
    CSRD_CHECK(cobol_serde_type_to_json_schema(&bad_type, buf, 64u, &len) ==
               COBOL_SERDE_ERR_INVALID_HANDLE);
    CSRD_CHECK(cobol_serde_type_parse_cpy(cpy, (cobol_serde_u32_t)strlen(cpy),
                                          COBOL_SERDE_CPY_FREE, NULL,
                                          &th) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_type_to_json_schema(th, buf, 64u, NULL) ==
               COBOL_SERDE_ERR_NULL_POINTER);
    CSRD_CHECK(cobol_serde_type_to_json_schema(th, NULL, 64u, &len) ==
               COBOL_SERDE_ERR_NULL_POINTER);
    CSRD_CHECK(cobol_serde_type_to_json_schema(th, NULL, 0u, &len) ==
               COBOL_SERDE_ERR_TRUNCATION);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_type_to_json_schema(th, buf, 1024u, &len) ==
               COBOL_SERDE_ERR_MEMORY);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_type_to_json_schema(th, buf, 1024u, &len) ==
               COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
  }

  /* Module H: Incremental non-blocking push parser & guards */
  CSRD_CHECK(cobol_serde_push_new(NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_push_feed(NULL, "1", 1u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_push_feed(&stale_push, "1", 1u) ==
             COBOL_SERDE_ERR_STALE_HANDLE);
  CSRD_CHECK(cobol_serde_push_feed(&bad_push, "1", 1u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_push_state(NULL, &depth, &in_str) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_push_finish(NULL, &v1) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_push_free(NULL) == COBOL_SERDE_ERR_INVALID_HANDLE);

  /* Push syntax failure when balanced & complete ("truX") + slot vacate */
  CSRD_CHECK(cobol_serde_push_new(&push) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_push_finish(push, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_push_finish(push, &v1) ==
             COBOL_SERDE_ERR_PUSH_INCOMPLETE);
  CSRD_CHECK(cobol_serde_push_feed(push, NULL, 1u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_push_feed(push, NULL, 0u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_push_state(push, NULL, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_push_state(push, &depth, NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_push_state(push, NULL, &in_str) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_push_feed(push, "\"unterminated", 13u) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_push_state(push, &depth, &in_str) == COBOL_SERDE_OK &&
             in_str == 1);
  CSRD_CHECK(cobol_serde_push_finish(push, &v1) ==
             COBOL_SERDE_ERR_PUSH_INCOMPLETE);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_PUSH, push, &slot,
                                          &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_push_free(push) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_push_new(&push) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_push_feed(push, "truX", 4u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_push_finish(push, &v1) == COBOL_SERDE_ERR_PARSE);
  CSRD_CHECK(cobol_serde_push_free(push) == COBOL_SERDE_OK);

  /* 1-byte chunked non-blocking push parser */
  CSRD_CHECK(cobol_serde_push_new(&push) == COBOL_SERDE_OK);
  for (idx = 0u; idx < strlen(stream_doc); idx++) {
    if (idx == 5u) {
      CSRD_CHECK(cobol_serde_push_finish(push, &v1) ==
                 COBOL_SERDE_ERR_PUSH_INCOMPLETE);
      CSRD_CHECK(cobol_serde_push_state(push, &depth, &in_str) ==
                 COBOL_SERDE_OK);
      CSRD_CHECK(depth >= 1);
    }
    CSRD_CHECK(cobol_serde_push_feed(push, stream_doc + idx, 1u) ==
               COBOL_SERDE_OK);
  }
  CSRD_CHECK(cobol_serde_push_finish(push, &v1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_json_serialize(v1, COBOL_SERDE_SER_COMPACT, buf, 1024u,
                                        &len) == COBOL_SERDE_OK);
  CSRD_CHECK(len == (cobol_serde_u32_t)strlen(stream_doc) &&
             memcmp(buf, stream_doc, (size_t)len) == 0);
  CSRD_CHECK(cobol_serde_val_free(v1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_push_free(push) == COBOL_SERDE_OK);
  return 0;
}

/**
 * @brief Entry point for Modules A-H JSON test suite.
 * @return `0` on full pass, non-zero on failure.
 */
int main(void) {
  int rc = test_parse_and_value_edges();
  if (rc != 0) {
    return rc;
  }
  rc = test_object_and_array_edges();
  if (rc != 0) {
    return rc;
  }
  rc = test_ser_query_patch_schema_and_push();
  if (rc != 0) {
    return rc;
  }
  rc = puts("PASS: test_json_dom_query_patch_schema");
  return (rc < 0) ? 1 : 0;
}

/** @} */

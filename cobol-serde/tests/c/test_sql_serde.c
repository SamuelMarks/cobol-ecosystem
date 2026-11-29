/**
 * @file test_sql_serde.c
 * @brief Exhaustive unit tests for Module K: Connectionless SQL serde across
 * all 6 dialects (`SQLITE`, `POSTGRES`, `MYSQL`, `DB2`, `ODBC`, `ANSI`), all 4
 * parameter modes (`INLINE`, `QMARK`, `DOLLAR`, `COLON`), all 11 scalar kinds,
 * DDL <-> Copybook (`FREE`, `FIXED`, `DCLGEN`), `INSERT`/`UPSERT`/`UPDATE`/
 * `SELECT`, `VALUES` & `ARRAY[...]` / brace-list parsers, and `sql_row_t` /
 * `sql_rowset_t` / `sql_params_t` handles & error guards.
 * @defgroup cobol_serde_tests_sql Connectionless SQL Serde Suite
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
 * @brief Exercises `sql_row_t`, `sql_rowset_t`, and `sql_params_t` lifecycle,
 * invalid/stale/NULL handle guards, dynamic array growth (`> 8`), typed
 * setters/getters, truncation, cross-type errors, JSON DOM bridges, and legacy
 * slot vacating.
 * @return `0` on success, non-zero on failure.
 */
static int test_sql_handles_rows_rowsets_and_params(void) {
  struct cobol_serde_sql_row bad_row;
  struct cobol_serde_sql_row stale_row;
  struct cobol_serde_sql_rowset bad_rs;
  struct cobol_serde_sql_rowset stale_rs;
  struct cobol_serde_sql_params bad_pm;
  struct cobol_serde_sql_params stale_pm;
  cobol_serde_sql_row_t *row = NULL;
  cobol_serde_sql_row_t *row2 = NULL;
  cobol_serde_sql_rowset_t *rs = NULL;
  cobol_serde_sql_rowset_t *rs2 = NULL;
  cobol_serde_sql_rowset_t *rs_err = NULL;
  cobol_serde_sql_params_t *pm = NULL;
  cobol_serde_val_t *jv = NULL;
  cobol_serde_val_t *jarr = NULL;
  cobol_serde_obj_t *jobj = NULL;
  cobol_serde_arr_t *ja = NULL;
  cobol_serde_decimal_t dec;
  cobol_serde_decimal_t dec_out;
  cobol_serde_u32_t cnt = 0u;
  cobol_serde_u32_t slen = 0u;
  cobol_serde_u32_t slot = 0u;
  cobol_serde_u32_t gen = 0u;
  cobol_serde_i32_t is_n = 0;
  cobol_serde_i64_t i64 = 0;
  double f64 = 0.0;
  cobol_serde_sql_val_kind_t vk = COBOL_SERDE_SQL_VAL_NULL;
  char buf[128];
  cobol_serde_u8_t bbuf[32];
  const cobol_serde_u8_t raw_blob[4] = {0xCAu, 0xFEu, 0xBAu, 0xBEu};
  int i;

  memset(&bad_row, 0, sizeof(bad_row));
  bad_row.magic = 0x11111111u;
  memset(&stale_row, 0, sizeof(stale_row));
  stale_row.magic = CSRD_FREED_MAGIC;

  memset(&bad_rs, 0, sizeof(bad_rs));
  bad_rs.magic = 0x22222222u;
  memset(&stale_rs, 0, sizeof(stale_rs));
  stale_rs.magic = CSRD_FREED_MAGIC;

  memset(&bad_pm, 0, sizeof(bad_pm));
  bad_pm.magic = 0x33333333u;
  memset(&stale_pm, 0, sizeof(stale_pm));
  stale_pm.magic = CSRD_FREED_MAGIC;

  CSRD_CHECK(cobol_serde_decimal_from_str("123.45", 6u, &dec) ==
             COBOL_SERDE_OK);

  /* sql_row_t NULL / bad / stale guards */
  CSRD_CHECK(cobol_serde_sql_row_new(NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_col_count(NULL, &cnt) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_col_count(&bad_row, &cnt) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_col_count(&stale_row, &cnt) ==
             COBOL_SERDE_ERR_STALE_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_free(NULL) == COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_free(&bad_row) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_free(&stale_row) ==
             COBOL_SERDE_ERR_STALE_HANDLE);

  CSRD_CHECK(cobol_serde_sql_row_new(&row) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_col_count(row, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_col_name(NULL, 0u, buf, 16u, &slen) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_col_name(row, 0u, buf, 16u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_col_name(row, 0u, NULL, 4u, &slen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_col_name(row, 0u, buf, 16u, &slen) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);

  /* Setter validation errors */
  CSRD_CHECK(cobol_serde_sql_row_set_null(NULL, "c", 1u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_set_null(row, NULL, 1u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_set_null(row, "c", 0u) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_sql_row_set_i64(NULL, "c", 1u, 1) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_set_i64(row, NULL, 1u, 1) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_set_f64(NULL, "c", 1u, 1.0) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_set_f64(row, NULL, 1u, 1.0) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_set_decimal(NULL, "c", 1u, &dec) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_set_decimal(row, "c", 1u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_set_decimal(row, NULL, 1u, &dec) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_set_str(NULL, "c", 1u, "x", 1u, 0) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_set_str(row, "c", 1u, NULL, 2u, 0) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_set_str(row, NULL, 1u, "x", 1u, 0) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_set_blob(NULL, "c", 1u, raw_blob, 4u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_set_blob(row, "c", 1u, NULL, 4u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_set_blob(row, NULL, 1u, raw_blob, 4u) ==
             COBOL_SERDE_ERR_NULL_POINTER);

  /* Populate > 8 columns to trigger cap_cols 0 -> 8 -> 16 + overwrite */
  CSRD_CHECK(cobol_serde_sql_row_set_null(row, "c_null", 6u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_set_i64(row, "c_i64", 5u, -42) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_set_f64(row, "c_f64", 5u, 3.5) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_set_decimal(row, "c_dec", 5u, &dec) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_set_str(row, "c_str", 5u, "hello  ", 7u, 1) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_set_blob(row, "c_blob", 6u, raw_blob, 4u) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_set_blob(row, "c_empty_b", 9u, NULL, 0u) ==
             COBOL_SERDE_OK);
  for (i = 0; i < 4; i++) {
    char cname[8];
    memcpy(cname, "extra_0", 8u);
    cname[6] = (char)('0' + i);
    CSRD_CHECK(cobol_serde_sql_row_set_i64(row, cname, 7u, i) ==
               COBOL_SERDE_OK);
  }
  /* Overwrite existing string column */
  CSRD_CHECK(cobol_serde_sql_row_set_str(row, "c_str", 5u, "world", 5u, 0) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_col_count(row, &cnt) == COBOL_SERDE_OK &&
             cnt == 11u);
  CSRD_CHECK(cobol_serde_sql_row_col_name(row, 4u, NULL, 0u, &slen) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             slen == 5u);
  CSRD_CHECK(cobol_serde_sql_row_col_name(row, 4u, buf, 16u, &slen) ==
                 COBOL_SERDE_OK &&
             memcmp(buf, "c_str", 5u) == 0);

  /* Typed row getters: invalid/NULL/OOB/NULL_VALUE/TYPE_MISMATCH/TRUNCATION/OK
   */
  CSRD_CHECK(cobol_serde_sql_row_get_type(NULL, 0u, &vk) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_get_type(row, 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_get_type(row, 99u, &vk) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_sql_row_get_is_null(NULL, 0u, &is_n) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_get_is_null(row, 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_get_is_null(row, 0u, &is_n) ==
                 COBOL_SERDE_OK &&
             is_n == 1);
  CSRD_CHECK(cobol_serde_sql_row_get_is_null(row, 1u, &is_n) ==
                 COBOL_SERDE_OK &&
             is_n == 0);

  CSRD_CHECK(cobol_serde_sql_row_get_i64(NULL, 1u, &i64) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_get_i64(row, 1u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_get_i64(row, 99u, &i64) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_sql_row_get_i64(row, 0u, &i64) ==
             COBOL_SERDE_ERR_NULL_VALUE);
  CSRD_CHECK(cobol_serde_sql_row_get_i64(row, 2u, &i64) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_sql_row_get_i64(row, 1u, &i64) == COBOL_SERDE_OK &&
             i64 == -42);

  CSRD_CHECK(cobol_serde_sql_row_get_f64(NULL, 2u, &f64) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_get_f64(row, 2u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_get_f64(row, 99u, &f64) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_sql_row_get_f64(row, 1u, &f64) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_sql_row_get_f64(row, 2u, &f64) == COBOL_SERDE_OK &&
             f64 == 3.5);

  CSRD_CHECK(cobol_serde_sql_row_get_decimal(NULL, 3u, &dec_out) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_get_decimal(row, 3u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_get_decimal(row, 99u, &dec_out) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_sql_row_get_decimal(row, 1u, &dec_out) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_sql_row_get_decimal(row, 3u, &dec_out) ==
             COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_sql_row_get_str(NULL, 4u, buf, 16u, &slen) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_get_str(row, 4u, buf, 16u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_get_str(row, 4u, NULL, 4u, &slen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_get_str(row, 99u, buf, 16u, &slen) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_sql_row_get_str(row, 1u, buf, 16u, &slen) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_sql_row_get_str(row, 4u, NULL, 0u, &slen) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             slen == 5u);
  CSRD_CHECK(cobol_serde_sql_row_get_str(row, 4u, buf, 16u, &slen) ==
                 COBOL_SERDE_OK &&
             slen == 5u && memcmp(buf, "world   ", 8u) == 0);

  CSRD_CHECK(cobol_serde_sql_row_get_blob(NULL, 5u, bbuf, 16u, &slen) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_get_blob(row, 5u, bbuf, 16u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_get_blob(row, 5u, NULL, 4u, &slen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_get_blob(row, 99u, bbuf, 16u, &slen) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_sql_row_get_blob(row, 4u, bbuf, 16u, &slen) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);
  /* 0-byte blob, NULL/0 size query, non-NULL/0 cap, truncation, full read */
  CSRD_CHECK(cobol_serde_sql_row_get_blob(row, 6u, bbuf, 4u, &slen) ==
                 COBOL_SERDE_OK &&
             slen == 0u);
  CSRD_CHECK(cobol_serde_sql_row_get_blob(row, 5u, NULL, 0u, &slen) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             slen == 4u);
  CSRD_CHECK(cobol_serde_sql_row_get_blob(row, 5u, bbuf, 0u, &slen) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             slen == 4u);
  CSRD_CHECK(cobol_serde_sql_row_get_blob(row, 5u, bbuf, 2u, &slen) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             slen == 4u && memcmp(bbuf, raw_blob, 2u) == 0);
  CSRD_CHECK(cobol_serde_sql_row_get_blob(row, 5u, bbuf, 8u, &slen) ==
                 COBOL_SERDE_OK &&
             slen == 4u && memcmp(bbuf, raw_blob, 4u) == 0);

  /* row_to_json_val & row_from_json_val edge cases */
  CSRD_CHECK(cobol_serde_sql_row_to_json_val(NULL, &jv) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_to_json_val(row, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_to_json_val(row, &jv) == COBOL_SERDE_OK);
  /* Add boolean true/false, nested array, and raw-less f64 to jv */
  CSRD_CHECK(cobol_serde_val_as_object(jv, &jobj) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_set_bool(jobj, "b_t", 3u, 1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_set_bool(jobj, "b_f", 3u, 0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_set_f64(jobj, "f_rawless", 9u, 2.75) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_new_array(&jarr) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_set_val(jobj, "nested_arr", 10u, jarr) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_obj_free(jobj) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_sql_row_from_json_val(NULL, &row2) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_row_from_json_val(jv, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_row_from_json_val(jarr, &row2) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);
  CSRD_CHECK(cobol_serde_sql_row_from_json_val(jv, &row2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_get_f64(row2, 2u, &f64) == COBOL_SERDE_OK &&
             f64 == 3.5);
  CSRD_CHECK(cobol_serde_sql_row_free(row2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(jv) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(jarr) == COBOL_SERDE_OK);

  /* Malformed raw_num_str with '.' in row_from_json_val (foreign JSON_Value) */
  {
    CSRD_CHECK(cobol_serde_val_new_object(&jv) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_val_as_object(jv, &jobj) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_obj_set_decimal(jobj, "bad", 3u, &dec) ==
               COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_obj_free(jobj) == COBOL_SERDE_OK);
    CSRD_CHECK(csrd_free(jv->raw->object_val->values[0]->raw_num_str) ==
               COBOL_SERDE_OK);
    CSRD_CHECK(
        csrd_strdup("1.2.3", &jv->raw->object_val->values[0]->raw_num_str) ==
        COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_row_from_json_val(jv, &row2) ==
               COBOL_SERDE_ERR_DECIMAL_SYNTAX);
    CSRD_CHECK(cobol_serde_val_free(jv) == COBOL_SERDE_OK);
  }

  /* sql_rowset_t guards, >8 row growth, clone of all 6 cell kinds, JSON */
  CSRD_CHECK(cobol_serde_sql_rowset_new(NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rowset_count(NULL, &cnt) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rowset_count(&bad_rs, &cnt) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rowset_count(&stale_rs, &cnt) ==
             COBOL_SERDE_ERR_STALE_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rowset_free(NULL) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rowset_free(&bad_rs) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rowset_free(&stale_rs) ==
             COBOL_SERDE_ERR_STALE_HANDLE);

  CSRD_CHECK(cobol_serde_sql_rowset_new(&rs) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rowset_count(rs, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rowset_append(NULL, row) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rowset_append(rs, NULL) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  for (i = 0; i < 10; i++) {
    CSRD_CHECK(cobol_serde_sql_rowset_append(rs, row) == COBOL_SERDE_OK);
  }
  CSRD_CHECK(cobol_serde_sql_rowset_count(rs, &cnt) == COBOL_SERDE_OK &&
             cnt == 10u);
  CSRD_CHECK(cobol_serde_sql_rowset_at(NULL, 0u, &row2) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rowset_at(rs, 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rowset_at(rs, 99u, &row2) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_sql_rowset_at(rs, 0u, &row2) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_sql_rowset_to_json_val(NULL, &jarr) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rowset_to_json_val(rs, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rowset_to_json_val(rs, &jarr) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rowset_from_json_val(jarr, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rowset_from_json_val(NULL, &rs2) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rowset_from_json_val(jarr, &rs2) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(jarr) == COBOL_SERDE_OK);

  /* Array containing non-object element in rowset_from_json_val */
  CSRD_CHECK(cobol_serde_val_new_array(&jarr) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_as_array(jarr, &ja) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_append_i64(ja, 99) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_arr_free(ja) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rowset_from_json_val(jarr, &rs_err) ==
                 COBOL_SERDE_ERR_TYPE_MISMATCH &&
             rs_err == NULL);
  CSRD_CHECK(cobol_serde_val_free(jarr) == COBOL_SERDE_OK);

  /* Register row, rowset, params in legacy slot registry and free directly */
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_SQL_ROW, row2, &slot,
                                          &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_free(row2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_SQL_ROWSET, rs2,
                                          &slot, &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rowset_free(rs2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rowset_free(rs) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_free(row) == COBOL_SERDE_OK);

  /* sql_params_t guards, >8 growth, and all typed getters (including BLOB) */
  CSRD_CHECK(cobol_serde_sql_params_count(NULL, &cnt) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_params_count(&bad_pm, &cnt) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_params_count(&stale_pm, &cnt) ==
             COBOL_SERDE_ERR_STALE_HANDLE);
  CSRD_CHECK(cobol_serde_sql_params_free(NULL) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_params_free(&bad_pm) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_params_free(&stale_pm) ==
             COBOL_SERDE_ERR_STALE_HANDLE);

  /* Build >8 BLOB params via scalar_arr_to_in_list */
  memset(bbuf, 0xAB, 20u);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_in_list(
                 COBOL_SERDE_SCALAR_BLOB, bbuf, 2u, 10u, 0u, 0u, 0,
                 COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_QMARK,
                 buf, sizeof(buf), &slen, &pm) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_params_count(pm, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_params_count(pm, &cnt) == COBOL_SERDE_OK &&
             cnt == 10u);

  CSRD_CHECK(cobol_serde_sql_params_get_type(NULL, 0u, &vk) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_params_get_type(pm, 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_params_get_type(pm, 99u, &vk) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_sql_params_get_is_null(NULL, 0u, &is_n) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_params_get_is_null(pm, 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);

  CSRD_CHECK(cobol_serde_sql_params_get_i64(NULL, 0u, &i64) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_params_get_i64(pm, 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_params_get_i64(pm, 99u, &i64) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_sql_params_get_i64(pm, 0u, &i64) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_sql_params_get_f64(NULL, 0u, &f64) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_params_get_f64(pm, 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_params_get_f64(pm, 99u, &f64) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_sql_params_get_f64(pm, 0u, &f64) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_sql_params_get_decimal(NULL, 0u, &dec_out) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_params_get_decimal(pm, 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_params_get_decimal(pm, 99u, &dec_out) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_sql_params_get_decimal(pm, 0u, &dec_out) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_sql_params_get_str(NULL, 0u, buf, 16u, &slen) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_params_get_str(pm, 0u, buf, 16u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_params_get_str(pm, 0u, NULL, 4u, &slen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_params_get_str(pm, 99u, buf, 16u, &slen) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_sql_params_get_str(pm, 0u, buf, 16u, &slen) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_sql_params_get_blob(NULL, 0u, bbuf, 16u, &slen) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_params_get_blob(pm, 0u, bbuf, 16u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_params_get_blob(pm, 0u, NULL, 4u, &slen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_params_get_blob(pm, 99u, bbuf, 16u, &slen) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_sql_params_get_blob(pm, 0u, NULL, 0u, &slen) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             slen == 2u);
  CSRD_CHECK(cobol_serde_sql_params_get_blob(pm, 0u, bbuf, 0u, &slen) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             slen == 2u);
  CSRD_CHECK(cobol_serde_sql_params_get_blob(pm, 0u, bbuf, 1u, &slen) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             slen == 2u);
  CSRD_CHECK(cobol_serde_sql_params_get_blob(pm, 0u, bbuf, 4u, &slen) ==
                 COBOL_SERDE_OK &&
             slen == 2u);

  /* Also manually push a 0-byte BLOB param cell via internal handle to hit
   * blen == 0u in params_get_blob */
  pm->items[0].byte_len = 0u;
  CSRD_CHECK(cobol_serde_sql_params_get_blob(pm, 0u, bbuf, 4u, &slen) ==
                 COBOL_SERDE_OK &&
             slen == 0u);

  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_SQL_PARAMS, pm, &slot,
                                          &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_params_free(pm) == COBOL_SERDE_OK);

  /* Exercise params_get_* happy paths for NULL, I64, F64, DECIMAL, STR +
   * params_get_blob TYPE_MISMATCH */
  {
    const char *p_cpy = "01 PM-REC.\n"
                        "   05 P-NULL PIC X(2).\n"
                        "   05 P-I64  PIC S9(9) COMP-5.\n"
                        "   05 P-F64  COMP-2.\n"
                        "   05 P-DEC  PIC S9(5)V99 COMP-3.\n"
                        "   05 P-STR  PIC X(5).\n";
    cobol_serde_type_t *pth = NULL;
    cobol_serde_u8_t prec[32];
    cobol_serde_i16_t pinds[5] = {-1, 0, 0, 0, 0};
    CSRD_CHECK(cobol_serde_type_parse_cpy(
                   p_cpy, (cobol_serde_u32_t)strlen(p_cpy),
                   COBOL_SERDE_CPY_FREE, NULL, &pth) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_rec_from_json_str(
                   pth,
                   "{\"pNull\":\"AA\",\"pI64\":-99,\"pF64\":6.25,"
                   "\"pDec\":12.34,\"pStr\":\"HELLO\"}",
                   66u, NULL, 0, prec, pth->record_byte_size, NULL,
                   0u) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_rec_to_insert(
                   pth, "pm_tbl", 6u, prec, pth->record_byte_size, pinds, 5u,
                   COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_DOLLAR,
                   buf, sizeof(buf), &slen, &pm) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_params_get_is_null(pm, 0u, &is_n) ==
                   COBOL_SERDE_OK &&
               is_n == 1);
    CSRD_CHECK(cobol_serde_sql_params_get_is_null(pm, 1u, &is_n) ==
                   COBOL_SERDE_OK &&
               is_n == 0);
    CSRD_CHECK(cobol_serde_sql_params_get_i64(pm, 1u, &i64) == COBOL_SERDE_OK &&
               i64 == -99);
    CSRD_CHECK(cobol_serde_sql_params_get_f64(pm, 2u, &f64) == COBOL_SERDE_OK &&
               f64 == 6.25);
    CSRD_CHECK(cobol_serde_sql_params_get_decimal(pm, 3u, &dec_out) ==
               COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_params_get_str(pm, 4u, NULL, 0u, &slen) ==
                   COBOL_SERDE_ERR_TRUNCATION &&
               slen == 5u);
    CSRD_CHECK(cobol_serde_sql_params_get_str(pm, 4u, buf, 16u, &slen) ==
                   COBOL_SERDE_OK &&
               slen == 5u && memcmp(buf, "HELLO", 5u) == 0);
    CSRD_CHECK(cobol_serde_sql_params_get_blob(pm, 4u, bbuf, 16u, &slen) ==
               COBOL_SERDE_ERR_TYPE_MISMATCH);
    CSRD_CHECK(cobol_serde_sql_params_free(pm) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_type_free(pth) == COBOL_SERDE_OK);
  }
  return 0;
}

/**
 * @brief Tests identifier quoting, all 11 scalar kinds to/from SQL literals &
 * rows, `IN (...)` lists across all parameter modes, and PostgreSQL
 * `ARRAY[...]` / brace-list roundtrips & error paths.
 * @return `0` on success, non-zero on failure.
 */
static int test_sql_scalars_and_scalar_arrays(void) {
  char sql[512];
  cobol_serde_u32_t slen = 0u;
  cobol_serde_u8_t raw[64];
  cobol_serde_u8_t out[64];
  cobol_serde_i32_t is_null = 0;
  cobol_serde_u32_t cnt = 0u;
  cobol_serde_sql_params_t *params = NULL;
  cobol_serde_sql_row_t *row = NULL;
  cobol_serde_sql_rowset_t *rset = NULL;
  cobol_serde_decimal_t dec;
  const cobol_serde_u8_t blob[3] = {0xDEu, 0xADu, 0x01u};
  double dv = 12.5;
  int d;

  /* Identifier quoting across dialects + error paths */
  CSRD_CHECK(cobol_serde_sql_quote_ident(NULL, 3u, COBOL_SERDE_SQL_ANSI, sql,
                                         64u, &slen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_quote_ident("col", 3u, COBOL_SERDE_SQL_ANSI, sql,
                                         64u,
                                         NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_quote_ident("col", 3u, COBOL_SERDE_SQL_ANSI, NULL,
                                         4u, &slen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(
      cobol_serde_sql_quote_ident("col", 3u, (cobol_serde_sql_dialect_t)-1, sql,
                                  64u, &slen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(
      cobol_serde_sql_quote_ident("col", 3u, (cobol_serde_sql_dialect_t)99, sql,
                                  64u, &slen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_sql_quote_ident("   ", 3u, COBOL_SERDE_SQL_ANSI, sql,
                                         64u,
                                         &slen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_sql_quote_ident("col", 3u, COBOL_SERDE_SQL_ANSI, NULL,
                                         0u,
                                         &slen) == COBOL_SERDE_ERR_TRUNCATION &&
             slen == 5u);
  CSRD_CHECK(cobol_serde_sql_quote_ident("col\"1", 5u, COBOL_SERDE_SQL_POSTGRES,
                                         sql, 64u, &slen) == COBOL_SERDE_OK &&
             slen == 8u && memcmp(sql, "\"col\"\"1\"", 8u) == 0);
  CSRD_CHECK(cobol_serde_sql_quote_ident("col`1", 5u, COBOL_SERDE_SQL_MYSQL,
                                         sql, 64u, &slen) == COBOL_SERDE_OK &&
             slen == 8u && memcmp(sql, "`col``1`", 8u) == 0);
  CSRD_CHECK(cobol_serde_sql_quote_ident("col]1", 5u, COBOL_SERDE_SQL_ODBC, sql,
                                         64u, &slen) == COBOL_SERDE_OK &&
             slen == 8u && memcmp(sql, "[col]]1]", 8u) == 0);

  /* scalar_to_literal error guards */
  CSRD_CHECK(cobol_serde_sql_scalar_to_literal(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 0u, 0u, 0, 0,
                 COBOL_SERDE_SQL_ANSI, NULL, sql, 64u,
                 NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_to_literal(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 0u, 0u, 0, 0,
                 COBOL_SERDE_SQL_ANSI, NULL, NULL, 8u,
                 &slen) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_to_literal(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 0u, 0u, 0, 0,
                 (cobol_serde_sql_dialect_t)-1, NULL, sql, 64u,
                 &slen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_sql_scalar_to_literal(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 0u, 0u, 0, 0,
                 (cobol_serde_sql_dialect_t)99, NULL, sql, 64u,
                 &slen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_sql_scalar_to_literal(
                 COBOL_SERDE_SCALAR_STR, NULL, 4u, 0u, 0u, 0, 0,
                 COBOL_SERDE_SQL_ANSI, NULL, sql, 64u,
                 &slen) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_to_literal(
                 (cobol_serde_scalar_kind_t)99, raw, 4u, 0u, 0u, 0, 0,
                 COBOL_SERDE_SQL_ANSI, NULL, sql, 64u,
                 &slen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_sql_scalar_to_literal(COBOL_SERDE_SCALAR_STR, NULL, 0u,
                                               0u, 0u, 0, 1,
                                               COBOL_SERDE_SQL_ANSI, NULL, sql,
                                               64u, &slen) == COBOL_SERDE_OK &&
             slen == 4u && memcmp(sql, "NULL", 4u) == 0);
  CSRD_CHECK(cobol_serde_sql_scalar_to_literal(COBOL_SERDE_SCALAR_STR, NULL, 0u,
                                               0u, 0u, 0, 0,
                                               COBOL_SERDE_SQL_ANSI, NULL, sql,
                                               64u, &slen) == COBOL_SERDE_OK &&
             slen == 2u && memcmp(sql, "''", 2u) == 0);

  /* STR single-quote escaping + NATIONAL N'...' across dialects */
  memcpy(raw, "O'Reilly  ", 10u);
  CSRD_CHECK(cobol_serde_sql_scalar_to_literal(
                 COBOL_SERDE_SCALAR_STR, raw, 10u, 0u, 0u, 0, 0,
                 COBOL_SERDE_SQL_ANSI, NULL, NULL, 0u,
                 &slen) == COBOL_SERDE_ERR_TRUNCATION &&
             slen == 11u);
  CSRD_CHECK(cobol_serde_sql_scalar_to_literal(COBOL_SERDE_SCALAR_STR, raw, 10u,
                                               0u, 0u, 0, 0,
                                               COBOL_SERDE_SQL_ANSI, NULL, sql,
                                               64u, &slen) == COBOL_SERDE_OK &&
             slen == 11u && memcmp(sql, "'O''Reilly'", 11u) == 0);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 sql, slen, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 10u,
                 &is_null) == COBOL_SERDE_OK &&
             is_null == 0 && memcmp(out, "O'Reilly  ", 10u) == 0);

  CSRD_CHECK(cobol_serde_transcode_from_utf8("HI", 2u, COBOL_SERDE_CP_UTF16LE,
                                             (char *)raw, 4u,
                                             &slen) == COBOL_SERDE_OK);
  for (d = 0; d <= 5; d++) {
    CSRD_CHECK(cobol_serde_sql_scalar_to_literal(
                   COBOL_SERDE_SCALAR_NATIONAL, raw, 4u, 0u, 0u, 0, 0,
                   (cobol_serde_sql_dialect_t)d, NULL, sql, 64u,
                   &slen) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                   sql, slen, COBOL_SERDE_SCALAR_NATIONAL, 0u, 0u, 0, NULL, out,
                   4u, &is_null) == COBOL_SERDE_OK &&
               memcmp(out, raw, 4u) == 0);
  }
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "n'HI'", 5u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 2u,
                 NULL) == COBOL_SERDE_OK &&
             memcmp(out, "HI", 2u) == 0);

  /* BOOL across dialects (TRUE/FALSE vs 1/0) and numeric bool parsing */
  raw[0] = 1u;
  for (d = 0; d <= 5; d++) {
    CSRD_CHECK(cobol_serde_sql_scalar_to_literal(
                   COBOL_SERDE_SCALAR_BOOL, raw, 1u, 0u, 0u, 0, 0,
                   (cobol_serde_sql_dialect_t)d, NULL, sql, 64u,
                   &slen) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                   sql, slen, COBOL_SERDE_SCALAR_BOOL, 0u, 0u, 0, NULL, out, 1u,
                   NULL) == COBOL_SERDE_OK &&
               out[0] == 1u);
  }
  raw[0] = 0u;
  CSRD_CHECK(cobol_serde_sql_scalar_to_literal(
                 COBOL_SERDE_SCALAR_BOOL, raw, 1u, 0u, 0u, 0, 0,
                 COBOL_SERDE_SQL_POSTGRES, NULL, sql, 64u,
                 &slen) == COBOL_SERDE_OK &&
             memcmp(sql, "FALSE", 5u) == 0);
  CSRD_CHECK(
      cobol_serde_sql_scalar_to_literal(COBOL_SERDE_SCALAR_BOOL, raw, 1u, 0u,
                                        0u, 0, 0, COBOL_SERDE_SQL_SQLITE, NULL,
                                        sql, 64u, &slen) == COBOL_SERDE_OK &&
      memcmp(sql, "0", 1u) == 0);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "false", 5u, COBOL_SERDE_SCALAR_BOOL, 0u, 0u, 0, NULL, out, 1u,
                 NULL) == COBOL_SERDE_OK &&
             out[0] == 0u);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "0", 1u, COBOL_SERDE_SCALAR_BOOL, 0u, 0u, 0, NULL, out, 1u,
                 NULL) == COBOL_SERDE_OK &&
             out[0] == 0u);

  /* I32, F64, COMP3(scale=0 & scale=2), ZONED(scale=0) */
  CSRD_CHECK(cobol_serde_comp_pack_i64(-77, 4u, 1, 0, raw) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_scalar_to_literal(COBOL_SERDE_SCALAR_I32, raw, 4u,
                                               9u, 0u, 1, 0,
                                               COBOL_SERDE_SQL_ANSI, NULL, sql,
                                               64u, &slen) == COBOL_SERDE_OK &&
             memcmp(sql, "-77", 3u) == 0);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 sql, slen, COBOL_SERDE_SCALAR_I32, 9u, 0u, 1, NULL, out, 4u,
                 NULL) == COBOL_SERDE_OK &&
             memcmp(out, raw, 4u) == 0);

  memcpy(raw, &dv, 8u);
  CSRD_CHECK(cobol_serde_sql_scalar_to_literal(COBOL_SERDE_SCALAR_F64, raw, 8u,
                                               0u, 0u, 0, 0,
                                               COBOL_SERDE_SQL_ANSI, NULL, sql,
                                               64u, &slen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 sql, slen, COBOL_SERDE_SCALAR_F64, 0u, 0u, 0, NULL, out, 8u,
                 NULL) == COBOL_SERDE_OK &&
             memcmp(out, raw, 8u) == 0);

  CSRD_CHECK(cobol_serde_decimal_from_i64(42, 0u, &dec) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_comp3_pack(&dec, 5u, 0u, 1, COBOL_SERDE_ROUND_TRUNCATE,
                                    raw, 8u, &slen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_scalar_to_literal(COBOL_SERDE_SCALAR_COMP3, raw,
                                               3u, 5u, 0u, 1, 0,
                                               COBOL_SERDE_SQL_ANSI, NULL, sql,
                                               64u, &slen) == COBOL_SERDE_OK);
  memcpy(raw, "0042", 4u);
  CSRD_CHECK(cobol_serde_sql_scalar_to_literal(COBOL_SERDE_SCALAR_ZONED, raw,
                                               4u, 4u, 0u, 0, 0,
                                               COBOL_SERDE_SQL_ANSI, NULL, sql,
                                               64u, &slen) == COBOL_SERDE_OK);

  /* SQL NULL & syntax errors in scalar_from_literal */
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 NULL, 4u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "'a'", 3u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, NULL, 4u,
                 NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 " \t\0 ", 4u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "", 0u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "  ", 2u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "nu", 2u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "Xab", 3u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "Xa'", 3u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "X'ab", 4u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "BXa'", 4u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "BXab", 4u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "BX'ab", 5u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "'\\z'", 4u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "'\\xab", 5u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, out,
                 4u, NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "0z", 2u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "N", 1u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "Na", 2u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "'a''", 4u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 " \tnull\t\0", 8u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL,
                 out, 4u, &is_null) == COBOL_SERDE_OK &&
             is_null == 1);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "NULL", 4u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_NULL_VALUE);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "X'ABC'", 6u, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, out,
                 4u, NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "'", 1u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "'unclosed", 9u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out,
                 4u, NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "'a'b'", 5u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "bogus", 5u, COBOL_SERDE_SCALAR_I32, 9u, 0u, 1, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "[1,2]", 5u, COBOL_SERDE_SCALAR_I32, 9u, 0u, 1, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                 "TRUE", 4u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_TYPE_MISMATCH);

  /* Hex BLOB literals across all 6 dialects */
  for (d = 0; d <= 5; d++) {
    CSRD_CHECK(cobol_serde_sql_scalar_to_literal(
                   COBOL_SERDE_SCALAR_BLOB, blob, 3u, 0u, 0u, 0, 0,
                   (cobol_serde_sql_dialect_t)d, NULL, sql, 64u,
                   &slen) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                   sql, slen, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, out, 3u,
                   &is_null) == COBOL_SERDE_OK &&
               memcmp(out, blob, 3u) == 0);
  }

  /* IN (...) list: INLINE (with & without out_params), QMARK, DOLLAR, COLON */
  memcpy(raw, "USD EUR JPY ", 12u);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_in_list(
                 COBOL_SERDE_SCALAR_STR, NULL, 4u, 3u, 0u, 0u, 0,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 128u, &slen, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_in_list(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 3u, 0u, 0u, 0,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 128u, NULL, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_in_list(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 3u, 0u, 0u, 0,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, NULL,
                 8u, &slen, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_in_list(
                 COBOL_SERDE_SCALAR_STR, raw, 0u, 3u, 0u, 0u, 0,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 128u, &slen, NULL) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_in_list(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 0u, 0u, 0u, 0,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 128u, &slen, NULL) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_in_list(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 3u, 0u, 0u, 0,
                 COBOL_SERDE_SQL_ANSI, NULL, (cobol_serde_sql_param_mode_t)99,
                 sql, 128u, &slen, &params) == COBOL_SERDE_ERR_INVALID_ARG);

  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_in_list(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 3u, 0u, 0u, 0,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, NULL,
                 0u, &slen, NULL) == COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_in_list(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 3u, 0u, 0u, 0,
                 COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_INLINE,
                 sql, 128u, &slen, &params) == COBOL_SERDE_OK &&
             params == NULL && slen == 21u &&
             memcmp(sql, "('USD', 'EUR', 'JPY')", 21u) == 0);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_in_list(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 3u, 0u, 0u, 0,
                 COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_COLON,
                 sql, 128u, &slen, NULL) == COBOL_SERDE_OK &&
             memcmp(sql, "(:1, :2, :3)", 12u) == 0);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_in_list(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 3u, 0u, 0u, 0,
                 COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_DOLLAR,
                 sql, 128u, &slen, &params) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_params_free(params) == COBOL_SERDE_OK);

  /* PostgreSQL ARRAY[...] and '{...}' roundtrips & edge cases */
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_pg_array(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 3u, 0u, 0u, 0, 0, NULL, sql,
                 128u, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_pg_array(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 3u, 0u, 0u, 0, 0, NULL, NULL,
                 8u, &slen) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_pg_array(
                 COBOL_SERDE_SCALAR_STR, NULL, 4u, 3u, 0u, 0u, 0, 0, NULL, sql,
                 128u, &slen) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_pg_array(
                 COBOL_SERDE_SCALAR_STR, raw, 0u, 3u, 0u, 0u, 0, 0, NULL, sql,
                 128u, &slen) == COBOL_SERDE_ERR_INVALID_ARG);
  /* Empty PG arrays */
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_pg_array(
                 COBOL_SERDE_SCALAR_STR, NULL, 0u, 0u, 0u, 0u, 0, 0, NULL, sql,
                 128u, &slen) == COBOL_SERDE_OK &&
             slen == 7u && memcmp(sql, "ARRAY[]", 7u) == 0);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 " \tARRAY[ \t ]\t\0", 13u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u,
                 0, NULL, out, 4u, &cnt) == COBOL_SERDE_OK &&
             cnt == 0u);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_pg_array(
                 COBOL_SERDE_SCALAR_STR, NULL, 4u, 0u, 0u, 0u, 0, 1, NULL, sql,
                 128u, &slen) == COBOL_SERDE_OK &&
             slen == 4u && memcmp(sql, "'{}'", 4u) == 0);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "{}", 2u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, NULL,
                 0u, &cnt) == COBOL_SERDE_OK &&
             cnt == 0u);

  /* Escaped quotes & backslashes in brace_style=1 and ARRAY[...] */
  memcpy(raw, "a\"b c\\d e'f ", 12u);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_pg_array(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 3u, 0u, 0u, 0, 1, NULL, sql,
                 128u, &slen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 sql, slen, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out,
                 4u, &cnt) == COBOL_SERDE_OK &&
             cnt == 3u && memcmp(out, raw, 12u) == 0);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_pg_array(
                 COBOL_SERDE_SCALAR_STR, raw, 4u, 3u, 0u, 0u, 0, 0, NULL, sql,
                 128u, &slen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 sql, slen, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out,
                 2u, &cnt) == COBOL_SERDE_ERR_TRUNCATION &&
             cnt == 3u);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 sql, slen, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out,
                 4u, &cnt) == COBOL_SERDE_OK &&
             memcmp(out, raw, 12u) == 0);

  /* Unquoted '{USD, EUR}', '{NULL}', '{"NULL"}', numeric '{1,2}' & syntax err
   */
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "'{ \tUSD\t , EUR }'", 17u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u,
                 0, NULL, out, 4u, &cnt) == COBOL_SERDE_OK &&
             cnt == 2u && memcmp(out, "USD EUR ", 8u) == 0);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "'{NULL}'", 8u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL,
                 out, 4u, &cnt) == COBOL_SERDE_ERR_NULL_VALUE);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "'{\"NULL\"}'", 10u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0,
                 NULL, out, 4u, &cnt) == COBOL_SERDE_OK &&
             memcmp(out, "NULL", 4u) == 0);
  CSRD_CHECK(cobol_serde_comp_pack_i64(7, 4u, 1, 0, raw) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_to_pg_array(
                 COBOL_SERDE_SCALAR_I32, raw, 4u, 1u, 9u, 0u, 1, 1, NULL, sql,
                 128u, &slen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 sql, slen, COBOL_SERDE_SCALAR_I32, 4u, 9u, 0u, 1, NULL, out,
                 2u, &cnt) == COBOL_SERDE_OK &&
             memcmp(out, raw, 4u) == 0);

  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 NULL, 4u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out, 4u,
                 &cnt) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "{}", 2u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "{}", 2u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, NULL,
                 4u, &cnt) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "{}", 2u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0u, 0, NULL, out, 4u,
                 &cnt) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "BOGUS", 5u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out,
                 4u, &cnt) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "ARRAY['abc]", 11u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0,
                 NULL, out, 4u, &cnt) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "'{\"abc}'", 8u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL,
                 out, 4u, &cnt) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "'{\"abc\\}'", 9u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL,
                 out, 4u, &cnt) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "", 0u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out, 4u,
                 &cnt) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "   ", 3u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out,
                 4u, &cnt) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "ARRAY(1)", 8u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL,
                 out, 4u, &cnt) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "ARRAY[12", 8u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL,
                 out, 4u, &cnt) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "'abc", 4u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out,
                 4u, &cnt) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "'ab'", 4u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out,
                 4u, &cnt) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "{1", 2u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out, 4u,
                 &cnt) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "'", 1u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out, 4u,
                 &cnt) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "'{USD,   }'", 11u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0,
                 NULL, out, 4u, &cnt) == COBOL_SERDE_OK &&
             cnt == 2u);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_pg_array(
                 "'{\"a\"b}'", 8u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL,
                 out, 4u, &cnt) == COBOL_SERDE_OK &&
             cnt == 1u);

  /* cobol_serde_sql_scalar_from_row & cobol_serde_sql_scalar_arr_from_rowset */
  CSRD_CHECK(cobol_serde_sql_row_new(&row) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_set_null(row, "n", 1u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_set_i64(row, "i", 1u, 1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_set_i64(row, "iz", 2u, 0) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_set_f64(row, "f", 1u, 4.5) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_from_str("9.25", 4u, &dec) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_set_decimal(row, "d", 1u, &dec) ==
             COBOL_SERDE_OK);
  dec.scale = 99u;
  CSRD_CHECK(cobol_serde_sql_row_set_decimal(row, "dbad", 4u, &dec) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_set_str(row, "s", 1u, "AUD", 3u, 1) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_set_blob(row, "b", 1u, blob, 3u) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_set_blob(row, "b0", 2u, NULL, 0u) ==
             COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_sql_scalar_from_row(NULL, 0u, COBOL_SERDE_SCALAR_STR,
                                             0u, 0u, 0, NULL, out, 4u, NULL) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_scalar_from_row(row, 0u, COBOL_SERDE_SCALAR_STR,
                                             0u, 0u, 0, NULL, NULL, 4u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_from_row(row, 99u, COBOL_SERDE_SCALAR_STR,
                                             0u, 0u, 0, NULL, out, 4u, NULL) ==
             COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  CSRD_CHECK(cobol_serde_sql_scalar_from_row(row, 0u, COBOL_SERDE_SCALAR_STR,
                                             0u, 0u, 0, NULL, out, 4u, NULL) ==
             COBOL_SERDE_ERR_NULL_VALUE);
  CSRD_CHECK(cobol_serde_sql_scalar_from_row(row, 0u, COBOL_SERDE_SCALAR_STR,
                                             0u, 0u, 0, NULL, out, 4u,
                                             &is_null) == COBOL_SERDE_OK &&
             is_null == 1);
  CSRD_CHECK(cobol_serde_sql_scalar_from_row(row, 1u, COBOL_SERDE_SCALAR_BOOL,
                                             0u, 0u, 0, NULL, out, 1u,
                                             &is_null) == COBOL_SERDE_OK &&
             out[0] == 1u);
  CSRD_CHECK(cobol_serde_sql_scalar_from_row(row, 2u, COBOL_SERDE_SCALAR_BOOL,
                                             0u, 0u, 0, NULL, out, 1u,
                                             NULL) == COBOL_SERDE_OK &&
             out[0] == 0u);
  CSRD_CHECK(cobol_serde_sql_scalar_from_row(row, 1u, COBOL_SERDE_SCALAR_I64,
                                             18u, 0u, 1, NULL, out, 8u,
                                             NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_scalar_from_row(row, 3u, COBOL_SERDE_SCALAR_F64,
                                             0u, 0u, 0, NULL, out, 8u,
                                             NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_scalar_from_row(row, 4u, COBOL_SERDE_SCALAR_COMP3,
                                             5u, 2u, 1, NULL, out, 3u,
                                             NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_scalar_from_row(row, 5u, COBOL_SERDE_SCALAR_COMP3,
                                             5u, 2u, 1, NULL, out, 3u, NULL) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_scalar_from_row(row, 6u, COBOL_SERDE_SCALAR_STR,
                                             0u, 0u, 0, NULL, out, 4u,
                                             NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_scalar_from_row(row, 7u, COBOL_SERDE_SCALAR_BLOB,
                                             0u, 0u, 0, NULL, out, 2u, NULL) ==
             COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_sql_scalar_from_row(row, 7u, COBOL_SERDE_SCALAR_BLOB,
                                             0u, 0u, 0, NULL, out, 4u,
                                             NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_scalar_from_row(row, 8u, COBOL_SERDE_SCALAR_BLOB,
                                             0u, 0u, 0, NULL, out, 4u,
                                             NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_scalar_from_row(row, 7u, COBOL_SERDE_SCALAR_STR,
                                             0u, 0u, 0, NULL, out, 4u, NULL) ==
             COBOL_SERDE_ERR_TYPE_MISMATCH);

  CSRD_CHECK(cobol_serde_sql_rowset_new(&rset) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rowset_append(rset, row) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rowset_append(rset, row) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_rowset(
                 NULL, 6u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out, 4u,
                 &cnt) == COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_rowset(
                 rset, 6u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out, 4u,
                 NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_rowset(
                 rset, 6u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, NULL,
                 4u, &cnt) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_rowset(
                 rset, 6u, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0u, 0, NULL, out, 4u,
                 &cnt) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_rowset(
                 rset, 6u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, NULL,
                 0u, &cnt) == COBOL_SERDE_ERR_TRUNCATION &&
             cnt == 2u);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_rowset(
                 rset, 6u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out, 4u,
                 &cnt) == COBOL_SERDE_OK &&
             cnt == 2u);
  CSRD_CHECK(cobol_serde_sql_scalar_arr_from_rowset(
                 rset, 0u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out, 4u,
                 &cnt) == COBOL_SERDE_ERR_NULL_VALUE);
  CSRD_CHECK(cobol_serde_sql_rowset_free(rset) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_free(row) == COBOL_SERDE_OK);
  return 0;
}

/**
 * @brief Tests DDL <-> Copybook (`FREE`, `FIXED`, `DCLGEN`, all SQL types &
 * constraints), `SELECT`, `INSERT`, `UPSERT`, `UPDATE` (with indicators,
 * `VARCHAR49`, `REDEFINES`, `BLOB`), and single/multi-row `VALUES` hydration.
 * @return `0` on success, non-zero on failure.
 */
static int test_sql_records_ddl_and_rowsets(void) {
  const char *cpy = "01 TXN-REC.\n"
                    "   05 TXN-ID   PIC X(4).\n"
                    "   05 TXN-ALT  REDEFINES TXN-ID PIC X(4).\n"
                    "   05 TXN-CODE PIC X(2).\n"
                    "      88 CODE-OK VALUE 'OK'.\n"
                    "   05 TXN-AMT  PIC 9(4)V99.\n";
  const char *rich_cpy = "EXEC SQL DECLARE rich_tbl TABLE END-EXEC.\n"
                         "01 RICH-REC.\n"
                         "   05 R-SM    PIC S9(4) COMP.\n"
                         "   05 R-INT   PIC S9(9) COMP-5.\n"
                         "   05 R-BIG   PIC S9(18) COMP.\n"
                         "   05 R-SCMP  PIC S9(4)V99 COMP.\n"
                         "   05 R-FLT   COMP-2.\n"
                         "   05 R-BOOL  BINARY-CHAR.\n"
                         "   05 R-NAT   PIC N(3).\n"
                         "   05 R-VC.\n"
                         "      49 R-VC-LEN  PIC S9(4) COMP.\n"
                         "      49 R-VC-TEXT PIC X(6).\n"
                         "   05 R-NVC.\n"
                         "      49 R-NVC-LEN  PIC S9(4) COMP.\n"
                         "      49 R-NVC-TEXT PIC N(3).\n"
                         "   05 R-ARR   PIC X(2) OCCURS 2.\n"
                         "   05 R-I64   PIC S9(18) COMP-5.\n"
                         "   05 R-RAW   PIC X(2).\n";
  const char *redef_only_cpy = "01 REDEF-ONLY.\n"
                               "   05 RO-F REDEFINES GHOST PIC X(2).\n";
  const char *vc_cpy = "01 VC-REC.\n"
                       "   05 VC-ID PIC X(2).\n"
                       "   05 VC-NOTE.\n"
                       "      49 VC-NOTE-LEN  PIC S9(4) COMP.\n"
                       "      49 VC-NOTE-TEXT PIC X(6).\n";
  struct cobol_serde_type bad_th;
  struct cobol_serde_type stale_th;
  cobol_serde_type_t *th = NULL;
  cobol_serde_type_t *th_rich = NULL;
  cobol_serde_type_t *th_ro = NULL;
  cobol_serde_type_t *th_vc = NULL;
  cobol_serde_type_t *th_from_ddl = NULL;
  cobol_serde_sql_params_t *params = NULL;
  cobol_serde_sql_row_t *row = NULL;
  cobol_serde_sql_row_t *row2 = NULL;
  cobol_serde_sql_rowset_t *rset = NULL;
  cobol_serde_wire_opts_t wopts;
  cobol_serde_u8_t rec[128];
  cobol_serde_u8_t rec_out[128];
  cobol_serde_u8_t rarr[64];
  cobol_serde_u8_t rarr_out[64];
  cobol_serde_i16_t inds[4];
  cobol_serde_i16_t inds_out[4];
  char sql[4096];
  char cpy_out[4096];
  cobol_serde_u32_t slen = 0u;
  cobol_serde_u32_t clen = 0u;
  cobol_serde_u32_t cnt = 0u;
  int d;

  memset(&bad_th, 0, sizeof(bad_th));
  bad_th.magic = 0x44444444u;
  memset(&stale_th, 0, sizeof(stale_th));
  stale_th.magic = CSRD_FREED_MAGIC;
  CSRD_CHECK(cobol_serde_wire_opts_default(&wopts) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_type_parse_cpy(cpy, (cobol_serde_u32_t)strlen(cpy),
                                        COBOL_SERDE_CPY_FREE, NULL,
                                        &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 rich_cpy, (cobol_serde_u32_t)strlen(rich_cpy),
                 COBOL_SERDE_CPY_FREE, NULL, &th_rich) == COBOL_SERDE_OK);
  /* Exercise SCALAR_BLOB column DDL emission (BYTEA vs BLOB) */
  th_rich->fields[th_rich->n_fields - 1u].kind = COBOL_SERDE_SCALAR_BLOB;

  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 redef_only_cpy, (cobol_serde_u32_t)strlen(redef_only_cpy),
                 COBOL_SERDE_CPY_FREE, NULL, &th_ro) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_parse_cpy(
                 vc_cpy, (cobol_serde_u32_t)strlen(vc_cpy),
                 COBOL_SERDE_CPY_FREE, NULL, &th_vc) == COBOL_SERDE_OK);

  /* Type handle & NULL guards on DDL / SELECT / INSERT / UPSERT / UPDATE */
  CSRD_CHECK(cobol_serde_sql_type_to_ddl(NULL, "t", 1u, COBOL_SERDE_SQL_ANSI,
                                         sql, 128u, &slen) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_type_to_ddl(&bad_th, "t", 1u, COBOL_SERDE_SQL_ANSI,
                                         sql, 128u, &slen) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(
      cobol_serde_sql_type_to_ddl(&stale_th, "t", 1u, COBOL_SERDE_SQL_ANSI, sql,
                                  128u, &slen) == COBOL_SERDE_ERR_STALE_HANDLE);
  CSRD_CHECK(cobol_serde_sql_type_to_ddl(th, "t", 1u, COBOL_SERDE_SQL_ANSI, sql,
                                         128u,
                                         NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_type_to_ddl(th, "t", 1u, COBOL_SERDE_SQL_ANSI,
                                         NULL, 16u, &slen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_type_to_ddl(th, "t", 1u, COBOL_SERDE_SQL_ANSI,
                                         NULL, 0u,
                                         &slen) == COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_sql_type_to_ddl(
                 th, "t", 1u, (cobol_serde_sql_dialect_t)-1, sql, 128u,
                 &slen) == COBOL_SERDE_ERR_INVALID_ARG);

  /* Rich DDL across SQLITE & POSTGRES, plus default table resolution */
  CSRD_CHECK(cobol_serde_sql_type_to_ddl(th_rich, NULL, 0u,
                                         COBOL_SERDE_SQL_SQLITE, sql,
                                         sizeof(sql), &slen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_type_to_ddl(th_rich, "t", 0u,
                                         COBOL_SERDE_SQL_POSTGRES, sql,
                                         sizeof(sql), &slen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_type_to_ddl(th, NULL, 0u, COBOL_SERDE_SQL_ANSI,
                                         sql, sizeof(sql),
                                         &slen) == COBOL_SERDE_OK);

  /* All-redefines type exercises empty sbuf finish & 0-byte sb_add */
  memset(rec, 'A', 16u);
  CSRD_CHECK(cobol_serde_sql_rec_to_select_cols(
                 th_ro, NULL, 0u, COBOL_SERDE_SQL_ANSI, sql, sizeof(sql),
                 &slen) == COBOL_SERDE_OK &&
             slen == 0u);
  CSRD_CHECK(cobol_serde_sql_rec_to_insert(
                 th_ro, "ro", 2u, rec, 2u, NULL, 0u, COBOL_SERDE_SQL_ANSI, NULL,
                 COBOL_SERDE_SQL_PARAM_INLINE, sql, sizeof(sql), &slen,
                 NULL) == COBOL_SERDE_OK);

  /* cobol_serde_sql_ddl_to_cpy exhaustive column types, constraints & errors */
  CSRD_CHECK(cobol_serde_sql_ddl_to_cpy(NULL, 10u, COBOL_SERDE_CPY_FREE, 0,
                                        cpy_out, sizeof(cpy_out),
                                        &clen) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_ddl_to_cpy("CREATE TABLE t (a INT)", 22u,
                                        COBOL_SERDE_CPY_FREE, 0, cpy_out,
                                        sizeof(cpy_out),
                                        NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_ddl_to_cpy("CREATE TABLE t (a INT)", 22u,
                                        COBOL_SERDE_CPY_FREE, 0, NULL, 16u,
                                        &clen) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_ddl_to_cpy("CREATE TABLE t (a INT)", 22u,
                                        COBOL_SERDE_CPY_FREE, 0, NULL, 0u,
                                        &clen) == COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_sql_ddl_to_cpy(
                 "CREATE TABLE t", 14u, COBOL_SERDE_CPY_FREE, 0, cpy_out,
                 sizeof(cpy_out), &clen) == COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_ddl_to_cpy("   (a INT)", 10u, COBOL_SERDE_CPY_FREE,
                                        0, cpy_out, sizeof(cpy_out),
                                        &clen) == COBOL_SERDE_ERR_SQL_SYNTAX);
  {
    const char *long_tbl =
        "CREATE TABLE a1234567890123456789012345678901234567890"
        "12345678901234567890123456789 (a INT)";
    CSRD_CHECK(cobol_serde_sql_ddl_to_cpy(
                   long_tbl, (cobol_serde_u32_t)strlen(long_tbl),
                   COBOL_SERDE_CPY_FREE, 0, cpy_out, sizeof(cpy_out),
                   &clen) == COBOL_SERDE_ERR_SQL_SYNTAX);
  }
  CSRD_CHECK(cobol_serde_sql_ddl_to_cpy(
                 "CREATE TABLE t ()", 17u, COBOL_SERDE_CPY_FREE, 0, cpy_out,
                 sizeof(cpy_out), &clen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_ddl_to_cpy(
                 "CREATE TABLE t (a INT", 21u, COBOL_SERDE_CPY_FREE, 0, cpy_out,
                 sizeof(cpy_out), &clen) == COBOL_SERDE_ERR_SQL_SYNTAX);

  {
    const char *full_ddl = "CREATE TABLE [dbo].[acct_master] (\r\n"
                           "\t\"c_sm\" SMALLINT NOT NULL,\n"
                           "  `c_bg` BIGINT,\n"
                           "  [c_in] int,\n"
                           "  c_d1 decimal(10, 2),\n"
                           "  c_d2 DECIMAL(8, 0),\n"
                           "  c_d3 DECIMAL(6),\n"
                           "  c_d4 NUMERIC,\n"
                           "  c_d5 DECIMAL(2, 2),\n"
                           "  c_db DOUBLE PRECISION,\n"
                           "  c_fl FLOAT,\n"
                           "  c_rl REAL,\n"
                           "  c_v1 VARCHAR(20),\n"
                           "  c_v2 VARCHAR,\n"
                           "  c_ch CHAR(8),\n"
                           "  c_nc NCHAR(4),\n"
                           "  c_bl BLOB,\n"
                           "  c_bo BOOLEAN,\n"
                           "  bare_col,\n"
                           "  \"unclosed_q,\n"
                           "  PRIMARY KEY (c_sm),\n"
                           "  CONSTRAINT ck1 CHECK (c_sm > 0),\n"
                           "  FOREIGN KEY (c_in) REFERENCES other(id),\n"
                           "  UNIQUE (c_bg),\n"
                           ");  ";
    CSRD_CHECK(cobol_serde_sql_ddl_to_cpy(
                   full_ddl, (cobol_serde_u32_t)strlen(full_ddl),
                   COBOL_SERDE_CPY_FIXED, 1, cpy_out, sizeof(cpy_out),
                   &clen) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_type_parse_cpy(cpy_out, clen, COBOL_SERDE_CPY_FIXED,
                                          NULL,
                                          &th_from_ddl) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_type_free(th_from_ddl) == COBOL_SERDE_OK);

    CSRD_CHECK(cobol_serde_sql_ddl_to_cpy(
                   full_ddl, (cobol_serde_u32_t)strlen(full_ddl),
                   COBOL_SERDE_CPY_FREE, 0, cpy_out, sizeof(cpy_out),
                   &clen) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_type_parse_cpy(cpy_out, clen, COBOL_SERDE_CPY_FREE,
                                          NULL,
                                          &th_from_ddl) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_type_free(th_from_ddl) == COBOL_SERDE_OK);

    /* Unprefixed table at offset 0 & >63-char col names */
    {
      const char *wide_ddl =
          "tbl(col_1234567890123456789012345678901234567890"
          "1234567890123456789012345 INT, "
          "\"q_12345678901234567890123456789012345678901234567890"
          "123456789012345\" CHAR(2), "
          "c_tl my~type_1234567890123456789012345678901234567890"
          "12345678901234567890)";
      CSRD_CHECK(cobol_serde_sql_ddl_to_cpy(
                     wide_ddl, (cobol_serde_u32_t)strlen(wide_ddl),
                     COBOL_SERDE_CPY_FREE, 0, cpy_out, sizeof(cpy_out),
                     &clen) == COBOL_SERDE_OK);
    }
  }

  /* SELECT cols guards */
  CSRD_CHECK(cobol_serde_sql_rec_to_select_cols(
                 NULL, NULL, 0u, COBOL_SERDE_SQL_ANSI, sql, 128u, &slen) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rec_to_select_cols(
                 th, NULL, 0u, COBOL_SERDE_SQL_ANSI, sql, 128u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_to_select_cols(
                 th, NULL, 0u, COBOL_SERDE_SQL_ANSI, NULL, 8u, &slen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_to_select_cols(
                 th, NULL, 0u, COBOL_SERDE_SQL_ANSI, NULL, 0u, &slen) ==
             COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_sql_rec_to_select_cols(th, "t", 0u,
                                                COBOL_SERDE_SQL_ANSI, sql, 128u,
                                                &slen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rec_to_select_cols(
                 th, "   ", 3u, COBOL_SERDE_SQL_ANSI, sql, 128u, &slen) ==
             COBOL_SERDE_ERR_INVALID_ARG);

  /* VARCHAR49 & NATIONAL VARCHAR49 in csrd_rec_field_to_cell + clamping */
  memset(rec, 0, sizeof(rec));
  /* Set R-VC-LEN = -5 (clamped to 0) and R-NVC-LEN = 99 (clamped to max_d) */
  CSRD_CHECK(cobol_serde_comp_pack_i64(-5, 2u, 1, wopts.big_endian,
                                       rec + th_rich->fields[7].byte_offset) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_comp_pack_i64(99, 2u, 1, wopts.big_endian,
                                       rec + th_rich->fields[8].byte_offset) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rec_to_insert(
                 th_rich, "rich_tbl", 8u, rec, th_rich->record_byte_size, NULL,
                 0u, COBOL_SERDE_SQL_POSTGRES, &wopts,
                 COBOL_SERDE_SQL_PARAM_INLINE, sql, sizeof(sql), &slen,
                 NULL) == COBOL_SERDE_OK);

  /* INSERT, UPSERT, UPDATE across all 6 dialects, indicators & error paths */
  memcpy(rec, "T001OK012550", 12u);
  inds[0] = 0;
  inds[1] = -1;
  inds[2] = 0;

  CSRD_CHECK(cobol_serde_sql_rec_to_insert(
                 NULL, "txns", 4u, rec, 12u, NULL, 0u, COBOL_SERDE_SQL_ANSI,
                 NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql, 256u, &slen,
                 NULL) == COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rec_to_insert(
                 th, "txns", 4u, NULL, 12u, NULL, 0u, COBOL_SERDE_SQL_ANSI,
                 NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql, 256u, &slen,
                 NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_to_insert(
                 th, "txns", 4u, rec, 12u, NULL, 0u, COBOL_SERDE_SQL_ANSI, NULL,
                 COBOL_SERDE_SQL_PARAM_INLINE, sql, 256u, NULL,
                 NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_to_insert(
                 th, "txns", 4u, rec, 12u, NULL, 0u, COBOL_SERDE_SQL_ANSI, NULL,
                 COBOL_SERDE_SQL_PARAM_INLINE, NULL, 16u, &slen,
                 NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_to_insert(
                 th, "txns", 4u, rec, 4u, NULL, 0u, COBOL_SERDE_SQL_ANSI, NULL,
                 COBOL_SERDE_SQL_PARAM_INLINE, sql, 256u, &slen,
                 NULL) == COBOL_SERDE_ERR_BUFFER_TOO_SMALL);
  CSRD_CHECK(cobol_serde_sql_rec_to_insert(
                 th, "txns", 4u, rec, 12u, NULL, 0u, COBOL_SERDE_SQL_ANSI, NULL,
                 COBOL_SERDE_SQL_PARAM_INLINE, NULL, 0u, &slen,
                 NULL) == COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_sql_rec_to_insert(
                 th, "txns", 4u, rec, 12u, inds, 1u, COBOL_SERDE_SQL_ANSI,
                 &wopts, COBOL_SERDE_SQL_PARAM_INLINE, sql, sizeof(sql), &slen,
                 &params) == COBOL_SERDE_OK &&
             params == NULL);
  CSRD_CHECK(cobol_serde_sql_rec_to_insert(
                 th, "txns", 4u, rec, 12u, inds, 3u, COBOL_SERDE_SQL_ANSI,
                 &wopts, COBOL_SERDE_SQL_PARAM_INLINE, sql, sizeof(sql), &slen,
                 &params) == COBOL_SERDE_OK &&
             params == NULL);

  CSRD_CHECK(cobol_serde_sql_rec_to_upsert(
                 NULL, "txns", 4u, "txn_id", 6u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 256u, &slen, NULL) == COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rec_to_upsert(
                 th, "txns", 4u, NULL, 6u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 256u, &slen, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_to_upsert(
                 th, "txns", 4u, "txn_id", 0u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 256u, &slen, NULL) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_sql_rec_to_upsert(
                 th, "txns", 4u, "txn_id", 6u, NULL, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 256u, &slen, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_to_upsert(
                 th, "txns", 4u, "txn_id", 6u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 256u, NULL, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_to_upsert(
                 th, "txns", 4u, "txn_id", 6u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, NULL,
                 16u, &slen, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_to_upsert(
                 th, "txns", 4u, "txn_id", 6u, rec, 4u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 256u, &slen, NULL) == COBOL_SERDE_ERR_BUFFER_TOO_SMALL);
  CSRD_CHECK(cobol_serde_sql_rec_to_upsert(
                 th, "txns", 4u, "txn_id", 6u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, NULL,
                 0u, &slen, NULL) == COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_sql_rec_to_upsert(
                 th, "txns", 4u, "   ", 3u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 256u, &slen, NULL) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_sql_rec_to_upsert(
                 th, "txns", 4u, "   ", 3u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_DB2, NULL, COBOL_SERDE_SQL_PARAM_QMARK, sql,
                 256u, &slen, &params) == COBOL_SERDE_ERR_INVALID_ARG &&
             params == NULL);
  CSRD_CHECK(cobol_serde_sql_rec_to_upsert(
                 th, "txns", 4u, "txn_id", 6u, rec, 12u, inds, 1u,
                 COBOL_SERDE_SQL_DB2, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 sizeof(sql), &slen, &params) == COBOL_SERDE_OK &&
             params == NULL);
  CSRD_CHECK(cobol_serde_sql_rec_to_upsert(
                 th, "txns", 4u, "txn_id", 6u, rec, 12u, inds, 1u,
                 COBOL_SERDE_SQL_DB2, NULL, COBOL_SERDE_SQL_PARAM_QMARK, sql,
                 sizeof(sql), &slen, NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rec_to_upsert(
                 th, "txns", 4u, "txn_id", 6u, rec, 12u, inds, 1u,
                 COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_QMARK,
                 sql, sizeof(sql), &slen, NULL) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_sql_rec_to_update(
                 NULL, "txns", 4u, "txn_id", 6u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 256u, &slen, NULL) == COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rec_to_update(
                 th, "txns", 4u, NULL, 6u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 256u, &slen, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_to_update(
                 th, "txns", 4u, "txn_id", 0u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 256u, &slen, NULL) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_sql_rec_to_update(
                 th, "txns", 4u, "txn_id", 6u, NULL, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 256u, &slen, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_to_update(
                 th, "txns", 4u, "txn_id", 6u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 256u, NULL, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_to_update(
                 th, "txns", 4u, "txn_id", 6u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, NULL,
                 16u, &slen, NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_to_update(
                 th, "txns", 4u, "txn_id", 6u, rec, 4u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
                 256u, &slen, NULL) == COBOL_SERDE_ERR_BUFFER_TOO_SMALL);
  CSRD_CHECK(cobol_serde_sql_rec_to_update(
                 th, "txns", 4u, "txn_id", 6u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_INLINE, NULL,
                 0u, &slen, NULL) == COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_sql_rec_to_update(
                 th, "txns", 4u, "   ", 3u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_QMARK, sql,
                 256u, &slen, &params) == COBOL_SERDE_ERR_INVALID_ARG &&
             params == NULL);
  CSRD_CHECK(cobol_serde_sql_rec_to_update(
                 th, "txns", 4u, "TXN-AMT", 7u, rec, 12u, inds, 1u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_QMARK, sql,
                 sizeof(sql), &slen, NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rec_to_update(
                 th, "txns", 4u, "missing_pk", 10u, rec, 12u, NULL, 0u,
                 COBOL_SERDE_SQL_ANSI, NULL, COBOL_SERDE_SQL_PARAM_QMARK, sql,
                 256u, &slen, &params) == COBOL_SERDE_ERR_NOT_FOUND &&
             params == NULL);

  for (d = 0; d <= 5; d++) {
    cobol_serde_sql_param_mode_t pm = (cobol_serde_sql_param_mode_t)(d % 4);
    params = NULL;
    CSRD_CHECK(cobol_serde_sql_rec_to_upsert(
                   th, "txns", 4u, "txn_id", 6u, rec, 12u, inds, 3u,
                   (cobol_serde_sql_dialect_t)d, &wopts, pm, sql, sizeof(sql),
                   &slen, &params) == COBOL_SERDE_OK);
    if (params) {
      CSRD_CHECK(cobol_serde_sql_params_free(params) == COBOL_SERDE_OK);
      params = NULL;
    }

    inds[0] = (d == 0) ? -1 : 0;
    CSRD_CHECK(cobol_serde_sql_rec_to_update(
                   th, "txns", 4u, "TXN-ID", 6u, rec, 12u, inds, 3u,
                   (cobol_serde_sql_dialect_t)d, &wopts, pm, sql, sizeof(sql),
                   &slen, &params) == COBOL_SERDE_OK);
    if (params) {
      CSRD_CHECK(cobol_serde_sql_params_free(params) == COBOL_SERDE_OK);
      params = NULL;
    }

    CSRD_CHECK(cobol_serde_sql_rec_to_select_cols(
                   th, "t", 1u, (cobol_serde_sql_dialect_t)d, sql, sizeof(sql),
                   &slen) == COBOL_SERDE_OK);
  }

  /* Record <-> sql_row_t & INSERT ... VALUES tuple hydration + VARCHAR49 */
  CSRD_CHECK(cobol_serde_sql_rec_to_row(NULL, rec, 12u, NULL, 0u, NULL, &row) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rec_to_row(th, NULL, 12u, NULL, 0u, NULL, &row) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_to_row(th, rec, 12u, NULL, 0u, NULL, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_to_row(th, rec, 4u, NULL, 0u, &wopts, &row) ==
             COBOL_SERDE_ERR_BUFFER_TOO_SMALL);
  CSRD_CHECK(cobol_serde_sql_rec_to_row(th, rec, 12u, NULL, 0u, &wopts, &row) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(
      cobol_serde_sql_rec_from_row(th, NULL, NULL, 1, rec_out, 12u, NULL, 0u) ==
      COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rec_from_row(th, row, &wopts, 1, rec_out, 12u,
                                          NULL, 0u) == COBOL_SERDE_OK &&
             memcmp(rec, rec_out, 12u) == 0);
  CSRD_CHECK(cobol_serde_sql_row_free(row) == COBOL_SERDE_OK);

  /* INSERT ... VALUES parser: quotes before VALUES, VARCHAR49, indicators, 88
   */
  CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(NULL, "VALUES('a')", 11u, NULL,
                                                 0, rec_out, 12u, NULL, 0u) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(th, NULL, 11u, NULL, 0,
                                                 rec_out, 12u, NULL, 0u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(th, "VALUES('a')", 11u, NULL,
                                                 0, NULL, 12u, NULL, 0u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(th, "SELECT 1", 8u, NULL, 0,
                                                 rec_out, 12u, NULL, 0u) ==
             COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(th, "VALUES", 6u, NULL, 0,
                                                 rec_out, 12u, NULL, 0u) ==
             COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(th, "VALUES_X (1)", 12u, NULL,
                                                 0, rec_out, 12u, NULL, 0u) ==
             COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(
                 th, "VALUES \t\r\n x", 12u, NULL, 0, rec_out, 12u, NULL, 0u) ==
             COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(
                 th, "VALUES ('T001'", 14u, NULL, 0, rec_out, 12u, NULL, 0u) ==
             COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(
                 th, "VALUES ('T001')", 15u, NULL, 0, rec_out, 4u, NULL, 0u) ==
             COBOL_SERDE_ERR_BUFFER_TOO_SMALL);
  CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(
                 th, "VALUES ('T001')", 15u, NULL, 0, rec_out, 12u, NULL, 0u) ==
             COBOL_SERDE_ERR_SQL_SYNTAX);
  /* Level-88 violation vs validate_88 = 0 */
  {
    const char *bad88_sql =
        "INSERT INTO 'VALUES' )values\n('T)01', 'NO', 12.50)";
    CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(
                   th, bad88_sql, (cobol_serde_u32_t)strlen(bad88_sql), &wopts,
                   1, rec_out, 12u, NULL, 0u) == COBOL_SERDE_ERR_ENUM_UNKNOWN);
    CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(
                   th, bad88_sql, (cobol_serde_u32_t)strlen(bad88_sql), &wopts,
                   0, rec_out, 12u, inds_out, 0u) == COBOL_SERDE_OK);
  }
  /* NULL indicators in tuple hydration (ind_cap < act and ind_cap > act) */
  {
    const char *null_sql = "VALUES ('T001', NULL, NULL)";
    CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(
                   th, null_sql, (cobol_serde_u32_t)strlen(null_sql), NULL, 0,
                   rec_out, 12u, inds_out, 2u) == COBOL_SERDE_OK &&
               inds_out[0] == 0 && inds_out[1] == -1);
  }
  /* VARCHAR49 hydration (non-NULL with spaces, empty '', and NULL) */
  CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(
                 th_vc, "VALUES ('A1', 'HI')", 19u, NULL, 0, rec_out, 16u,
                 inds_out, 2u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(
                 th_vc, "VALUES ('A1', '')", 17u, NULL, 0, rec_out, 16u,
                 inds_out, 2u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rec_from_insert_sql(
                 th_vc, "VALUES ('A1', NULL)", 19u, NULL, 0, rec_out, 16u,
                 inds_out, 2u) == COBOL_SERDE_OK &&
             inds_out[1] == -1);

  /* Record array <-> batch INSERT / VALUES & sql_rowset_t */
  memcpy(rarr, "T001OK012550T002OK099900", 24u);
  CSRD_CHECK(cobol_serde_sql_rec_arr_to_insert(
                 NULL, "txns", 4u, rarr, 2u, COBOL_SERDE_SQL_SQLITE, NULL,
                 COBOL_SERDE_SQL_PARAM_INLINE, sql, 512u, &slen,
                 NULL) == COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rec_arr_to_insert(
                 th, "txns", 4u, NULL, 2u, COBOL_SERDE_SQL_SQLITE, NULL,
                 COBOL_SERDE_SQL_PARAM_INLINE, sql, 512u, &slen,
                 NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_arr_to_insert(
                 th, "txns", 4u, rarr, 2u, COBOL_SERDE_SQL_SQLITE, NULL,
                 COBOL_SERDE_SQL_PARAM_INLINE, sql, 512u, NULL,
                 NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_arr_to_insert(
                 th, "txns", 4u, rarr, 2u, COBOL_SERDE_SQL_SQLITE, NULL,
                 COBOL_SERDE_SQL_PARAM_INLINE, NULL, 16u, &slen,
                 NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_arr_to_insert(
                 th, "txns", 4u, rarr, 2u, COBOL_SERDE_SQL_SQLITE, NULL,
                 COBOL_SERDE_SQL_PARAM_INLINE, NULL, 0u, &slen,
                 NULL) == COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_sql_rec_arr_to_insert(
                 th, "txns", 4u, rarr, 0u, COBOL_SERDE_SQL_SQLITE, NULL,
                 COBOL_SERDE_SQL_PARAM_INLINE, sql, 512u, &slen,
                 NULL) == COBOL_SERDE_ERR_INVALID_ARG);

  CSRD_CHECK(cobol_serde_sql_rec_arr_to_insert(
                 th, "txns", 4u, rarr, 2u, COBOL_SERDE_SQL_POSTGRES, &wopts,
                 COBOL_SERDE_SQL_PARAM_DOLLAR, sql, sizeof(sql), &slen,
                 &params) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_params_free(params) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rec_arr_to_insert(
                 th, "txns", 4u, rarr, 2u, COBOL_SERDE_SQL_SQLITE, NULL,
                 COBOL_SERDE_SQL_PARAM_INLINE, sql, sizeof(sql), &slen,
                 &params) == COBOL_SERDE_OK &&
             params == NULL);
  /* Append trailing semicolon/whitespace and test truncation + full parse */
  memcpy(sql + slen, "; \t\r\n", 5u);
  slen += 5u;
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_values_sql(th, sql, slen, &wopts, 1,
                                                     rarr_out, 1u, &cnt) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             cnt == 2u);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_values_sql(th, sql, slen, NULL, 1,
                                                     rarr_out, 4u,
                                                     &cnt) == COBOL_SERDE_OK &&
             cnt == 2u && memcmp(rarr, rarr_out, 24u) == 0);

  /* Values SQL error paths */
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_values_sql(NULL, sql, slen, NULL, 0,
                                                     rarr_out, 2u, &cnt) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_values_sql(th, NULL, slen, NULL, 0,
                                                     rarr_out, 2u, &cnt) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_values_sql(th, sql, slen, NULL, 0,
                                                     rarr_out, 2u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_values_sql(th, sql, slen, NULL, 0,
                                                     NULL, 2u, &cnt) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_values_sql(th, sql, slen, NULL, 0,
                                                     NULL, 0u, &cnt) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             cnt == 2u);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_values_sql(th, "SELECT 1", 8u, NULL,
                                                     0, rarr_out, 2u, &cnt) ==
             COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_values_sql(th, "VALUES ; ", 9u, NULL,
                                                     0, rarr_out, 2u, &cnt) ==
             COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_values_sql(
                 th, "VALUES bogus", 12u, NULL, 0, rarr_out, 2u, &cnt) ==
             COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_values_sql(
                 th, "VALUES ('a)b'", 13u, NULL, 0, rarr_out, 2u, &cnt) ==
             COBOL_SERDE_ERR_SQL_SYNTAX);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_values_sql(
                 th, "VALUES ('a)b', 'OK', 1.0)", 25u, NULL, 1, rarr_out, 2u,
                 &cnt) == COBOL_SERDE_OK &&
             cnt == 1u);

  /* rec_arr_to_rowset & rec_arr_from_rowset guards & truncation */
  CSRD_CHECK(cobol_serde_sql_rec_arr_to_rowset(NULL, rarr, 2u, NULL, &rset) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rec_arr_to_rowset(th, rarr, 2u, NULL, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_arr_to_rowset(th, NULL, 2u, NULL, &rset) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_sql_rec_arr_to_rowset(th, NULL, 0u, &wopts, &rset) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rowset_free(rset) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_sql_rec_arr_to_rowset(th, rarr, 2u, &wopts, &rset) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_rowset(th, NULL, NULL, 1, rarr_out,
                                                 2u, &cnt) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_rowset(NULL, rset, NULL, 1, rarr_out,
                                                 2u, &cnt) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_rowset(th, rset, NULL, 1, rarr_out,
                                                 2u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(
      cobol_serde_sql_rec_arr_from_rowset(th, rset, NULL, 1, NULL, 2u, &cnt) ==
      COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(
      cobol_serde_sql_rec_arr_from_rowset(th, rset, NULL, 1, NULL, 0u, &cnt) ==
          COBOL_SERDE_ERR_TRUNCATION &&
      cnt == 2u);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_rowset(th, rset, &wopts, 1, rarr_out,
                                                 1u, &cnt) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             cnt == 2u);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_rowset(th, rset, NULL, 1, rarr_out,
                                                 4u, &cnt) == COBOL_SERDE_OK &&
             cnt == 2u && memcmp(rarr, rarr_out, 24u) == 0);
  /* Error mid-rowset (row with bad level-88 value) */
  CSRD_CHECK(cobol_serde_sql_row_new(&row2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_set_str(row2, "txn_code", 8u, "XX", 2u, 0) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rowset_append(rset, row2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_free(row2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rec_arr_from_rowset(th, rset, NULL, 1, rarr_out,
                                                 4u, &cnt) ==
             COBOL_SERDE_ERR_ENUM_UNKNOWN);

  CSRD_CHECK(cobol_serde_sql_rowset_free(rset) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th_vc) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th_ro) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th_rich) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
  {
    cobol_serde_u8_t sbuf[8];
    cobol_serde_u32_t qlen = 0u;
    cobol_serde_i32_t is_null_flag = 0;
    memset(sbuf, 'A', sizeof(sbuf));
    CSRD_CHECK(cobol_serde_sql_scalar_from_literal(
                   "NULLX", 5u, COBOL_SERDE_SCALAR_BOOL, 1u, 0u, 0, NULL, sbuf,
                   1u, &is_null_flag) == COBOL_SERDE_ERR_SQL_SYNTAX);
    CSRD_CHECK(cobol_serde_sql_scalar_arr_to_pg_array(
                   COBOL_SERDE_SCALAR_STR, sbuf, 4u, 2u, 0u, 0u, 0, 0, NULL,
                   NULL, 0u, &qlen) == COBOL_SERDE_ERR_TRUNCATION &&
               qlen > 0u);
  }
  return 0;
}

/**
 * @brief Entry point for Module K connectionless SQL serde test suite.
 * @return `0` on full pass, non-zero on failure.
 */
int main(void) {
  int rc = test_sql_handles_rows_rowsets_and_params();
  if (rc != 0) {
    return rc;
  }
  rc = test_sql_scalars_and_scalar_arrays();
  if (rc != 0) {
    return rc;
  }
  rc = test_sql_records_ddl_and_rowsets();
  if (rc != 0) {
    return rc;
  }
  rc = puts("PASS: test_sql_serde");
  return (rc < 0) ? 1 : 0;
}

/** @} */

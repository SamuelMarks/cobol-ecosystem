/**
 * @file test_oom_fault_injection.c
 * @brief Sweeps deterministic allocation failure countdowns (`k = 1..N`) via
 * `cobol_serde_test_set_alloc_fail_after(k)` across every allocation-bearing
 * API in Modules A-M (including SQL row/rowset/params/DDL/INSERT/UPSERT/UPDATE/
 * IN-list/PG-array/VALUES parsing), verifying graceful `COBOL_SERDE_ERR_MEMORY`
 * propagation and zero memory leaks under ASan + UBSan.
 * @defgroup cobol_serde_tests_oom Deterministic OOM Fault-Injection Suite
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
 * @brief Sweeps OOM countdowns across Primitives and Modules A-H (JSON DOM,
 * Object/Array/Dot-path, Serialize/NDJSON, Pointer/JSONPath/Patch, Schema,
 * Incremental Push Parser).
 * @return `0` on success, non-zero on failure.
 */
static int test_oom_modules_a_to_h(void) {
  cobol_serde_i32_t step;
  cobol_serde_error_t rc = COBOL_SERDE_ERR_MEMORY;
  cobol_serde_error_t cleanup_rc;
  cobol_serde_decimal_t dec;

  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(-1) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_decimal_from_str("98.76", 5u, &dec) == COBOL_SERDE_OK);

  /* Sweep Primitives + Modules A-E: Parse -> Obj/Arr mutations -> NDJSON/JCS */
  for (step = 1; step <= 400; step++) {
    char *cstr = NULL;
    cobol_serde_val_t *v1 = NULL;
    cobol_serde_val_t *v2 = NULL;
    cobol_serde_val_t *nd = NULL;
    cobol_serde_obj_t *obj = NULL;
    cobol_serde_arr_t *arr = NULL;
    char buf[512];
    cobol_serde_u32_t len = 0u;

    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    rc = cobol_serde_picx_to_cstr("HELLO  ", 7u, 1, &cstr);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_convert_case("ACCT-BAL-AMT", 12u, COBOL_SERDE_CASE_CAMEL,
                                    buf, sizeof(buf), &len);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_json_parse("{\"b\":[1,2,\"txt\"],\"a\":{\"k\":true}}",
                                  32u, 1, &v1, NULL);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_val_as_object(v1, &obj);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_obj_dotset_decimal(obj, "a.dec", 5u, &dec);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_obj_dotset_str(obj, "a.msg", 5u, "hi ", 3u, 1);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_val_deep_copy(v1, &v2);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_json_serialize(v2, COBOL_SERDE_SER_CANONICAL_JCS, buf,
                                      sizeof(buf), &len);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_ndjson_parse_str("{\"x\":1}\n{\"x\":2}\n", 16u, &nd);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_val_as_array(nd, &arr);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_arr_append_decimal(arr, &dec);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_ndjson_serialize(arr, buf, sizeof(buf), &len);
    }
    cleanup_rc = cobol_serde_test_set_alloc_fail_after(0);
    CSRD_CHECK(cleanup_rc == COBOL_SERDE_OK);
    if (arr) {
      CSRD_CHECK(cobol_serde_arr_free(arr) == COBOL_SERDE_OK);
    }
    if (nd) {
      CSRD_CHECK(cobol_serde_val_free(nd) == COBOL_SERDE_OK);
    }
    if (v2) {
      CSRD_CHECK(cobol_serde_val_free(v2) == COBOL_SERDE_OK);
    }
    if (obj) {
      CSRD_CHECK(cobol_serde_obj_free(obj) == COBOL_SERDE_OK);
    }
    if (v1) {
      CSRD_CHECK(cobol_serde_val_free(v1) == COBOL_SERDE_OK);
    }
    if (cstr) {
      CSRD_CHECK(cobol_serde_cstr_free(cstr) == COBOL_SERDE_OK);
    }
    if (rc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(rc == COBOL_SERDE_ERR_MEMORY);
  }
  CSRD_CHECK(rc == COBOL_SERDE_OK);

  /* Sweep Modules F-H: Pointer, JSONPath, Patch, Schema & Push Parser */
  for (step = 1; step <= 400; step++) {
    cobol_serde_push_t *push = NULL;
    cobol_serde_val_t *v = NULL;
    cobol_serde_val_t *v_chg = NULL;
    cobol_serde_val_t *patch = NULL;
    cobol_serde_val_t *merged = NULL;
    cobol_serde_val_t *qr = NULL;
    char buf[128];
    cobol_serde_u32_t len = 0u;

    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    rc = cobol_serde_ptr_escape("a/b~c", 5u, 0, buf, sizeof(buf), &len);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_ptr_unescape(buf, len, 0, buf, sizeof(buf), &len);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_push_new(&push);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_push_feed(push, "{\"items\":[1,2],\"k\":\"v\"}", 23u);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_push_finish(push, &v);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_json_parse("{\"items\":[1,3],\"k\":\"w\"}", 23u, 0,
                                  &v_chg, NULL);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_diff_patch(v, v_chg, &patch);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_merge_patch(v, v_chg, &merged);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_path_query(v, "$.items[*]", 10u, &qr);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_schema_validate_str("{\"type\":\"object\"}", 17u,
                                           "{\"x\":1}", 7u);
    }
    cleanup_rc = cobol_serde_test_set_alloc_fail_after(0);
    CSRD_CHECK(cleanup_rc == COBOL_SERDE_OK);
    if (qr) {
      CSRD_CHECK(cobol_serde_val_free(qr) == COBOL_SERDE_OK);
    }
    if (merged) {
      CSRD_CHECK(cobol_serde_val_free(merged) == COBOL_SERDE_OK);
    }
    if (patch) {
      CSRD_CHECK(cobol_serde_val_free(patch) == COBOL_SERDE_OK);
    }
    if (v_chg) {
      CSRD_CHECK(cobol_serde_val_free(v_chg) == COBOL_SERDE_OK);
    }
    if (v) {
      CSRD_CHECK(cobol_serde_val_free(v) == COBOL_SERDE_OK);
    }
    if (push) {
      CSRD_CHECK(cobol_serde_push_free(push) == COBOL_SERDE_OK);
    }
    if (rc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(rc == COBOL_SERDE_ERR_MEMORY);
  }
  CSRD_CHECK(rc == COBOL_SERDE_OK);
  return 0;
}

/**
 * @brief Sweeps OOM countdowns across Modules I, J, L, and M (Enum/Level-88,
 * Copybook Record/NDJSON/Patch/Form/Schema, Interop, Legacy COMMAREA/DISPLAY).
 * @return `0` on success, non-zero on failure.
 */
static int test_oom_modules_i_j_l_m(void) {
  const char *cpy = "01 ORD-REC.\n"
                    "   05 ORD-ID   PIC X(4).\n"
                    "   05 ORD-STAT PIC X(2).\n"
                    "      88 ST-OK VALUE 'OK'.\n"
                    "      88 ST-NO VALUE 'NO'.\n"
                    "   05 ORD-AMT  PIC S9(5)V99 COMP-3.\n";
  cobol_serde_i32_t step;
  cobol_serde_error_t rc = COBOL_SERDE_ERR_MEMORY;
  cobol_serde_error_t cleanup_rc;

  /* Sweep Module I: Imperative Enum + Copybook Level-88 + JSON array serde */
  for (step = 1; step <= 350; step++) {
    cobol_serde_enum_t *enm = NULL;
    cobol_serde_enum_t *enm2 = NULL;
    cobol_serde_val_t *earr = NULL;
    const cobol_serde_i32_t codes[2] = {0, 1};
    cobol_serde_i32_t codes_out[2];
    cobol_serde_u32_t cnt = 0u;
    cobol_serde_u8_t fbytes[4];
    char sbuf[32];

    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    rc = cobol_serde_enum_new("Status", 6u, 0, &enm2);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_enum_add_variant(enm2, "S-A", 3u, "alpha", 5u, 10, 0);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_enum_add_alias(enm2, 0u, "a", 1u);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_enum_from_copybook(cpy, (cobol_serde_u32_t)strlen(cpy),
                                          "ORD-STAT", 8u, COBOL_SERDE_CPY_FREE,
                                          COBOL_SERDE_CASE_SNAKE, &enm);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_enum_add_alias(enm, 0u, "good", 4u);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_enum_field_from_str(enm, "good", 4u, NULL, fbytes, 2u);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_enum_field_to_str(enm, fbytes, 2u, NULL, sbuf,
                                         sizeof(sbuf), &cnt);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_enum_arr_to_json(enm, codes, 2u, &earr);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_enum_arr_from_json(enm, earr, codes_out, 2u, &cnt);
    }
    cleanup_rc = cobol_serde_test_set_alloc_fail_after(0);
    CSRD_CHECK(cleanup_rc == COBOL_SERDE_OK);
    if (earr) {
      CSRD_CHECK(cobol_serde_val_free(earr) == COBOL_SERDE_OK);
    }
    if (enm) {
      CSRD_CHECK(cobol_serde_enum_free(enm) == COBOL_SERDE_OK);
    }
    if (enm2) {
      CSRD_CHECK(cobol_serde_enum_free(enm2) == COBOL_SERDE_OK);
    }
    if (rc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(rc == COBOL_SERDE_ERR_MEMORY);
  }
  CSRD_CHECK(rc == COBOL_SERDE_OK);

  /* Sweep Module J + G + L + M: Record/Form/Patch/NDJSON/Schema/COMMAREA */
  for (step = 1; step <= 600; step++) {
    cobol_serde_type_t *th = NULL;
    cobol_serde_u8_t rec[32];
    cobol_serde_u8_t rarr[64];
    char out[2048];
    cobol_serde_u32_t olen = 0u;
    cobol_serde_u32_t cnt = 0u;
    cobol_serde_commarea_t ca;

    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    rc = cobol_serde_type_parse_cpy(cpy, (cobol_serde_u32_t)strlen(cpy),
                                    COBOL_SERDE_CPY_FREE, NULL, &th);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_type_to_json_schema(th, out, sizeof(out), &olen);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_rec_from_json_str(
          th, "{\"ordId\":\"R001\",\"ordStat\":\"OK\",\"ordAmt\":42.50}", 46u,
          NULL, 1, rec, 10u, NULL, 0u);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_rec_apply_merge_patch(th, rec, 10u, "{\"ordAmt\":50.00}",
                                             16u, NULL, 1);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_rec_to_form(th, rec, 10u, NULL, out, sizeof(out), &olen);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_rec_from_form(th, out, olen, NULL, 1, rec, 10u);
    }
    if (rc == COBOL_SERDE_OK) {
      memcpy(rarr, rec, 10u);
      memcpy(rarr + 10u, rec, 10u);
      rc = cobol_serde_rec_arr_to_ndjson(th, rarr, 2u, NULL, out, sizeof(out),
                                         &olen);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_rec_arr_from_ndjson(th, out, olen, NULL, 1, rarr, 2u,
                                           &cnt);
    }
    if (rc == COBOL_SERDE_OK) {
      memset(&ca, 0, sizeof(ca));
      ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SLICE_APPEND;
      memcpy(ca.in_buf, "{\"m\":1}", 7u);
      ca.in_len = 7u;
      rc = cobol_serde_commarea_dispatch(&ca);
    }
    if (rc == COBOL_SERDE_OK) {
      ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_JSON_PARSE;
      rc = cobol_serde_commarea_dispatch(&ca);
    }
    if (rc == COBOL_SERDE_OK) {
      ca.handle_slot = ca.out_slot;
      ca.handle_gen = ca.out_gen;
      ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_MERGE_PATCH;
      memcpy(ca.in_buf, "{\"m\":2}", 7u);
      ca.in_len = 7u;
      rc = cobol_serde_commarea_dispatch(&ca);
    }
    if (rc == COBOL_SERDE_OK) {
      ca.handle_slot = ca.out_slot;
      ca.handle_gen = ca.out_gen;
      ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_JSON_SERIALIZE;
      rc = cobol_serde_commarea_dispatch(&ca);
    }
    cleanup_rc = cobol_serde_test_set_alloc_fail_after(0);
    CSRD_CHECK(cleanup_rc == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_legacy_reset() == COBOL_SERDE_OK);
    if (th) {
      CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
    }
    if (rc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(rc == COBOL_SERDE_ERR_MEMORY);
  }
  CSRD_CHECK(rc == COBOL_SERDE_OK);
  return 0;
}

/**
 * @brief Sweeps OOM countdowns exhaustively across Module K SQL (`sql_row_t`,
 * `sql_rowset_t`, `sql_params_t`, identifier quoting, scalar literals,
 * `IN (...)` lists, PostgreSQL `ARRAY[...]` / brace-list, DDL <-> Copybook,
 * `SELECT`, `INSERT`, `UPSERT` including Db2 `MERGE`, `UPDATE`, and `VALUES`).
 * @return `0` on success, non-zero on failure.
 */
static int test_oom_module_k_sql(void) {
  const char *cpy = "01 ORD-REC.\n"
                    "   05 ORD-ID   PIC X(4).\n"
                    "   05 ORD-STAT PIC X(2).\n"
                    "      88 ST-OK VALUE 'OK'.\n"
                    "   05 ORD-AMT  PIC S9(5)V99 COMP-3.\n"
                    "   05 ORD-NOTE.\n"
                    "      49 ORD-NOTE-LEN  PIC S9(4) COMP.\n"
                    "      49 ORD-NOTE-TEXT PIC X(8).\n";
  cobol_serde_type_t *th = NULL;
  cobol_serde_decimal_t dec;
  cobol_serde_u8_t rec[32];
  cobol_serde_u8_t rarr[64];
  cobol_serde_i32_t step;
  cobol_serde_error_t rc = COBOL_SERDE_ERR_MEMORY;
  cobol_serde_error_t cleanup_rc;

  CSRD_CHECK(cobol_serde_decimal_from_str("42.50", 5u, &dec) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_type_parse_cpy(cpy, (cobol_serde_u32_t)strlen(cpy),
                                        COBOL_SERDE_CPY_FREE, NULL,
                                        &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_rec_from_json_str(
                 th,
                 "{\"ordId\":\"R001\",\"ordStat\":\"OK\",\"ordAmt\":42.50,"
                 "\"ordNote\":\"FAST\"}",
                 63u, NULL, 1, rec, th->record_byte_size, NULL,
                 0u) == COBOL_SERDE_OK);
  memcpy(rarr, rec, th->record_byte_size);
  memcpy(rarr + th->record_byte_size, rec, th->record_byte_size);

  /* Sweep K1: sql_row_t (>8 cols + all 6 cell kinds + JSON) & sql_rowset_t */
  for (step = 1; step <= 450; step++) {
    cobol_serde_sql_row_t *r1 = NULL;
    cobol_serde_sql_row_t *r2 = NULL;
    cobol_serde_sql_row_t *r3 = NULL;
    cobol_serde_sql_rowset_t *rs1 = NULL;
    cobol_serde_sql_rowset_t *rs2 = NULL;
    cobol_serde_val_t *jv = NULL;
    cobol_serde_val_t *ja = NULL;
    const cobol_serde_u8_t bdata[4] = {1u, 2u, 3u, 4u};
    int k;

    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    rc = cobol_serde_sql_row_new(&r1);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_row_set_null(r1, "c0", 2u);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_row_set_i64(r1, "c1", 2u, 123);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_row_set_f64(r1, "c2", 2u, 1.5);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_row_set_decimal(r1, "c3", 2u, &dec);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_row_set_str(r1, "c4", 2u, "hello", 5u, 0);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_row_set_blob(r1, "c5", 2u, bdata, 4u);
    }
    for (k = 0; k < 5 && rc == COBOL_SERDE_OK; k++) {
      char cn[3];
      cn[0] = 'x';
      cn[1] = (char)('0' + k);
      cn[2] = '\0';
      rc = cobol_serde_sql_row_set_i64(r1, cn, 2u, k);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_row_to_json_val(r1, &jv);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_row_from_json_val(jv, &r2);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rowset_new(&rs1);
    }
    for (k = 0; k < 9 && rc == COBOL_SERDE_OK; k++) {
      rc = cobol_serde_sql_rowset_append(rs1, r1);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rowset_at(rs1, 0u, &r3);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rowset_to_json_val(rs1, &ja);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rowset_from_json_val(ja, &rs2);
    }
    cleanup_rc = cobol_serde_test_set_alloc_fail_after(0);
    CSRD_CHECK(cleanup_rc == COBOL_SERDE_OK);
    if (rs2) {
      CSRD_CHECK(cobol_serde_sql_rowset_free(rs2) == COBOL_SERDE_OK);
    }
    if (ja) {
      CSRD_CHECK(cobol_serde_val_free(ja) == COBOL_SERDE_OK);
    }
    if (r3) {
      CSRD_CHECK(cobol_serde_sql_row_free(r3) == COBOL_SERDE_OK);
    }
    if (rs1) {
      CSRD_CHECK(cobol_serde_sql_rowset_free(rs1) == COBOL_SERDE_OK);
    }
    if (r2) {
      CSRD_CHECK(cobol_serde_sql_row_free(r2) == COBOL_SERDE_OK);
    }
    if (jv) {
      CSRD_CHECK(cobol_serde_val_free(jv) == COBOL_SERDE_OK);
    }
    if (r1) {
      CSRD_CHECK(cobol_serde_sql_row_free(r1) == COBOL_SERDE_OK);
    }
    if (rc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(rc == COBOL_SERDE_ERR_MEMORY);
  }
  CSRD_CHECK(rc == COBOL_SERDE_OK);

  /* Sweep K2: quote_ident, scalar literals, IN-list (>8 params), PG arrays */
  for (step = 1; step <= 450; step++) {
    cobol_serde_sql_params_t *pm1 = NULL;
    cobol_serde_sql_params_t *pm2 = NULL;
    cobol_serde_sql_row_t *srow = NULL;
    char long_id[80];
    char sarr[160];
    char sql[1024];
    cobol_serde_u8_t out[160];
    cobol_serde_u32_t slen = 0u;
    cobol_serde_u32_t cnt = 0u;
    int k;

    memset(long_id, '"', 72u);
    for (k = 0; k < 20; k++) {
      memcpy(sarr + k * 8, "A\"B\\C'D ", 8u);
    }

    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    rc = cobol_serde_sql_quote_ident(long_id, 72u, COBOL_SERDE_SQL_POSTGRES,
                                     sql, sizeof(sql), &slen);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_scalar_to_literal(
          COBOL_SERDE_SCALAR_STR, (const cobol_serde_u8_t *)sarr, 140u, 0u, 0u,
          0, 0, COBOL_SERDE_SQL_POSTGRES, NULL, sql, sizeof(sql), &slen);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_scalar_from_literal(
          sql, slen, COBOL_SERDE_SCALAR_STR, 0u, 0u, 0, NULL, out, 140u, NULL);
    }
    if (rc == COBOL_SERDE_OK) {
      double fv = 3.25;
      rc = cobol_serde_sql_scalar_to_literal(
          COBOL_SERDE_SCALAR_F64, (const cobol_serde_u8_t *)&fv, 8u, 0u, 0u, 0,
          0, COBOL_SERDE_SQL_POSTGRES, NULL, sql, sizeof(sql), &slen);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_scalar_to_literal(
          COBOL_SERDE_SCALAR_BLOB, (const cobol_serde_u8_t *)sarr, 70u, 0u, 0u,
          0, 0, COBOL_SERDE_SQL_POSTGRES, NULL, sql, sizeof(sql), &slen);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_scalar_from_literal(
          sql, slen, COBOL_SERDE_SCALAR_BLOB, 0u, 0u, 0, NULL, out, 70u, NULL);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_scalar_from_literal(
          "TRUE", 4u, COBOL_SERDE_SCALAR_BOOL, 0u, 0u, 0, NULL, out, 1u, NULL);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_scalar_from_literal(
          "FALSE", 5u, COBOL_SERDE_SCALAR_BOOL, 0u, 0u, 0, NULL, out, 1u, NULL);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_scalar_from_literal("1", 1u, COBOL_SERDE_SCALAR_BOOL,
                                               0u, 0u, 0, NULL, out, 1u, NULL);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_row_new(&srow);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_row_set_decimal(srow, "d", 1u, &dec);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_scalar_from_row(srow, 0u, COBOL_SERDE_SCALAR_COMP3,
                                           5u, 2u, 1, NULL, out, 4u, NULL);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_scalar_arr_to_in_list(
          COBOL_SERDE_SCALAR_STR, (const cobol_serde_u8_t *)sarr, 8u, 20u, 0u,
          0u, 0, COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_INLINE,
          sql, sizeof(sql), &slen, NULL);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_scalar_arr_to_in_list(
          COBOL_SERDE_SCALAR_STR, (const cobol_serde_u8_t *)sarr, 8u, 10u, 0u,
          0u, 0, COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_DOLLAR,
          sql, sizeof(sql), &slen, &pm1);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_scalar_arr_to_in_list(
          COBOL_SERDE_SCALAR_I64, (const cobol_serde_u8_t *)sarr, 8u, 2u, 18u,
          0u, 1, COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_QMARK,
          sql, sizeof(sql), &slen, &pm2);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_scalar_arr_to_pg_array(
          COBOL_SERDE_SCALAR_STR, (const cobol_serde_u8_t *)sarr, 8u, 20u, 0u,
          0u, 0, 1, NULL, sql, sizeof(sql), &slen);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_scalar_arr_from_pg_array(
          sql, slen, COBOL_SERDE_SCALAR_STR, 8u, 0u, 0u, 0, NULL, out, 20u,
          &cnt);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_scalar_arr_from_pg_array(
          "'{USD,EUR}'", 11u, COBOL_SERDE_SCALAR_STR, 4u, 0u, 0u, 0, NULL, out,
          4u, &cnt);
    }
    cleanup_rc = cobol_serde_test_set_alloc_fail_after(0);
    CSRD_CHECK(cleanup_rc == COBOL_SERDE_OK);
    if (srow) {
      CSRD_CHECK(cobol_serde_sql_row_free(srow) == COBOL_SERDE_OK);
    }
    if (pm2) {
      CSRD_CHECK(cobol_serde_sql_params_free(pm2) == COBOL_SERDE_OK);
    }
    if (pm1) {
      CSRD_CHECK(cobol_serde_sql_params_free(pm1) == COBOL_SERDE_OK);
    }
    if (rc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(rc == COBOL_SERDE_ERR_MEMORY);
  }
  CSRD_CHECK(rc == COBOL_SERDE_OK);

  /* Sweep K3: DDL <-> Copybook, SELECT, INSERT, UPSERT (PG/MySQL/Db2), UPDATE,
   * Row/Rowset, and INSERT ... VALUES / multi-row VALUES parsing */
  for (step = 1; step <= 600; step++) {
    cobol_serde_sql_params_t *pm_ins = NULL;
    cobol_serde_sql_params_t *pm_ups = NULL;
    cobol_serde_sql_params_t *pm_db2 = NULL;
    cobol_serde_sql_params_t *pm_upd = NULL;
    cobol_serde_sql_params_t *pm_bat = NULL;
    cobol_serde_sql_row_t *row = NULL;
    cobol_serde_sql_rowset_t *rset = NULL;
    char sql[2048];
    char cpy_buf[2048];
    cobol_serde_u8_t rec_out[32];
    cobol_serde_u8_t rarr_out[64];
    cobol_serde_u32_t slen = 0u;
    cobol_serde_u32_t clen = 0u;
    cobol_serde_u32_t cnt = 0u;

    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    rc = cobol_serde_sql_type_to_ddl(th, NULL, 0u, COBOL_SERDE_SQL_POSTGRES,
                                     sql, sizeof(sql), &slen);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_ddl_to_cpy(sql, slen, COBOL_SERDE_CPY_FREE, 1,
                                      cpy_buf, sizeof(cpy_buf), &clen);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rec_to_select_cols(
          th, "o", 1u, COBOL_SERDE_SQL_POSTGRES, sql, sizeof(sql), &slen);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rec_to_insert(
          th, "orders", 6u, rec, th->record_byte_size, NULL, 0u,
          COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_DOLLAR, sql,
          sizeof(sql), &slen, &pm_ins);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rec_to_upsert(
          th, "orders", 6u, "ord_id", 6u, rec, th->record_byte_size, NULL, 0u,
          COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_DOLLAR, sql,
          sizeof(sql), &slen, &pm_ups);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rec_to_upsert(
          th, "orders", 6u, "ord_id", 6u, rec, th->record_byte_size, NULL, 0u,
          COBOL_SERDE_SQL_DB2, NULL, COBOL_SERDE_SQL_PARAM_QMARK, sql,
          sizeof(sql), &slen, &pm_db2);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rec_to_update(
          th, "orders", 6u, "ord_note", 8u, rec, th->record_byte_size, NULL, 0u,
          COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_DOLLAR, sql,
          sizeof(sql), &slen, &pm_upd);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rec_to_insert(
          th, "orders", 6u, rec, th->record_byte_size, NULL, 0u,
          COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
          sizeof(sql), &slen, NULL);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rec_from_insert_sql(th, sql, slen, NULL, 1, rec_out,
                                               th->record_byte_size, NULL, 0u);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rec_arr_to_insert(
          th, "orders", 6u, rarr, 2u, COBOL_SERDE_SQL_POSTGRES, NULL,
          COBOL_SERDE_SQL_PARAM_DOLLAR, sql, sizeof(sql), &slen, &pm_bat);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rec_arr_to_insert(
          th, "orders", 6u, rarr, 2u, COBOL_SERDE_SQL_POSTGRES, NULL,
          COBOL_SERDE_SQL_PARAM_INLINE, sql, sizeof(sql), &slen, NULL);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rec_arr_from_values_sql(th, sql, slen, NULL, 1,
                                                   rarr_out, 2u, &cnt);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rec_to_row(th, rec, th->record_byte_size, NULL, 0u,
                                      NULL, &row);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rec_from_row(th, row, NULL, 1, rec_out,
                                        th->record_byte_size, NULL, 0u);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rec_arr_to_rowset(th, rarr, 2u, NULL, &rset);
    }
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_sql_rec_arr_from_rowset(th, rset, NULL, 1, rarr_out, 2u,
                                               &cnt);
    }
    cleanup_rc = cobol_serde_test_set_alloc_fail_after(0);
    CSRD_CHECK(cleanup_rc == COBOL_SERDE_OK);
    if (rset) {
      CSRD_CHECK(cobol_serde_sql_rowset_free(rset) == COBOL_SERDE_OK);
    }
    if (row) {
      CSRD_CHECK(cobol_serde_sql_row_free(row) == COBOL_SERDE_OK);
    }
    if (pm_bat) {
      CSRD_CHECK(cobol_serde_sql_params_free(pm_bat) == COBOL_SERDE_OK);
    }
    if (pm_upd) {
      CSRD_CHECK(cobol_serde_sql_params_free(pm_upd) == COBOL_SERDE_OK);
    }
    if (pm_db2) {
      CSRD_CHECK(cobol_serde_sql_params_free(pm_db2) == COBOL_SERDE_OK);
    }
    if (pm_ups) {
      CSRD_CHECK(cobol_serde_sql_params_free(pm_ups) == COBOL_SERDE_OK);
    }
    if (pm_ins) {
      CSRD_CHECK(cobol_serde_sql_params_free(pm_ins) == COBOL_SERDE_OK);
    }
    if (rc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(rc == COBOL_SERDE_ERR_MEMORY);
  }
  CSRD_CHECK(rc == COBOL_SERDE_OK);

  /* Sweep K1b: dedicated rowset_to_json_val & rowset_from_json_val OOM */
  {
    cobol_serde_sql_row_t *rp = NULL;
    cobol_serde_sql_rowset_t *rsp = NULL;
    CSRD_CHECK(cobol_serde_sql_row_new(&rp) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_row_set_i64(rp, "k", 1u, 7) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_row_set_str(rp, "s", 1u, "v", 1u, 0) ==
               COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_rowset_new(&rsp) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_rowset_append(rsp, rp) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_rowset_append(rsp, rp) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_row_free(rp) == COBOL_SERDE_OK);

    for (step = 1; step <= 120; step++) {
      cobol_serde_val_t *ja = NULL;
      cobol_serde_sql_rowset_t *rs_out = NULL;
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
      rc = cobol_serde_sql_rowset_to_json_val(rsp, &ja);
      if (rc == COBOL_SERDE_OK) {
        rc = cobol_serde_sql_rowset_from_json_val(ja, &rs_out);
      }
      cleanup_rc = cobol_serde_test_set_alloc_fail_after(0);
      CSRD_CHECK(cleanup_rc == COBOL_SERDE_OK);
      if (rs_out) {
        CSRD_CHECK(cobol_serde_sql_rowset_free(rs_out) == COBOL_SERDE_OK);
      }
      if (ja) {
        CSRD_CHECK(cobol_serde_val_free(ja) == COBOL_SERDE_OK);
      }
      if (rc == COBOL_SERDE_OK) {
        break;
      }
      CSRD_CHECK(rc == COBOL_SERDE_ERR_MEMORY);
    }
    CSRD_CHECK(rc == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_rowset_free(rsp) == COBOL_SERDE_OK);
  }

  /* Sweep K4: exact sbuf separator-boundary OOMs (in_list, pg_array, insert,
   * Db2 & PG INLINE upsert, update WHERE, and batch insert) */
  {
    const char *w_cpy = "01 W-REC.\n"
                        "   05 F1 PIC X(111).\n"
                        "   05 F2 PIC X(4).\n";
    cobol_serde_type_t *wth = NULL;
    cobol_serde_u8_t wrec[256];
    cobol_serde_u8_t in_arr[260];
    cobol_serde_u8_t pg_arr[264];

    memset(wrec, 'A', sizeof(wrec));
    memset(in_arr, 'A', sizeof(in_arr));
    memset(pg_arr, 'A', sizeof(pg_arr));
    CSRD_CHECK(cobol_serde_type_parse_cpy(
                   w_cpy, (cobol_serde_u32_t)strlen(w_cpy),
                   COBOL_SERDE_CPY_FREE, NULL, &wth) == COBOL_SERDE_OK);

    for (step = 1; step <= 250; step++) {
      char sql[1024];
      cobol_serde_u32_t slen = 0u;
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
      rc = cobol_serde_sql_scalar_arr_to_in_list(
          COBOL_SERDE_SCALAR_STR, in_arr, 125u, 2u, 0u, 0u, 0,
          COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
          sizeof(sql), &slen, NULL);
      if (rc == COBOL_SERDE_OK) {
        rc = cobol_serde_sql_scalar_arr_to_pg_array(
            COBOL_SERDE_SCALAR_STR, pg_arr, 130u, 2u, 0u, 0u, 0, 0, NULL, sql,
            sizeof(sql), &slen);
      }
      if (rc == COBOL_SERDE_OK) {
        rc = cobol_serde_sql_rec_to_insert(
            wth, "t", 1u, wrec, wth->record_byte_size, NULL, 0u,
            COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
            sizeof(sql), &slen, NULL);
      }
      if (rc == COBOL_SERDE_OK) {
        rc = cobol_serde_sql_rec_to_upsert(
            wth, "t", 1u, "f1", 2u, wrec, wth->record_byte_size, NULL, 0u,
            COBOL_SERDE_SQL_DB2, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
            sizeof(sql), &slen, NULL);
      }
      if (rc == COBOL_SERDE_OK) {
        rc = cobol_serde_sql_rec_to_upsert(
            wth, "t", 1u, "f1", 2u, wrec, wth->record_byte_size, NULL, 0u,
            COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
            sizeof(sql), &slen, NULL);
      }
      if (rc == COBOL_SERDE_OK) {
        rc = cobol_serde_sql_rec_to_update(
            wth, "t", 1u, "f2", 2u, wrec, wth->record_byte_size, NULL, 0u,
            COBOL_SERDE_SQL_POSTGRES, NULL, COBOL_SERDE_SQL_PARAM_INLINE, sql,
            sizeof(sql), &slen, NULL);
      }
      if (rc == COBOL_SERDE_OK) {
        rc = cobol_serde_sql_rec_arr_to_insert(
            wth, "t", 1u, wrec, 2u, COBOL_SERDE_SQL_POSTGRES, NULL,
            COBOL_SERDE_SQL_PARAM_INLINE, sql, sizeof(sql), &slen, NULL);
      }
      cleanup_rc = cobol_serde_test_set_alloc_fail_after(0);
      CSRD_CHECK(cleanup_rc == COBOL_SERDE_OK);
      if (rc == COBOL_SERDE_OK) {
        break;
      }
      CSRD_CHECK(rc == COBOL_SERDE_ERR_MEMORY);
    }
    CSRD_CHECK(rc == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_type_free(wth) == COBOL_SERDE_OK);
  }

  CSRD_CHECK(cobol_serde_type_free(th) == COBOL_SERDE_OK);
  return 0;
}

/**
 * @brief Entry point for deterministic OOM fault-injection suite.
 * @return `0` on full pass, non-zero on failure.
 */
int main(void) {
  int rc = test_oom_modules_a_to_h();
  if (rc != 0) {
    return rc;
  }
  rc = test_oom_modules_i_j_l_m();
  if (rc != 0) {
    return rc;
  }
  rc = test_oom_module_k_sql();
  if (rc != 0) {
    return rc;
  }
  rc = puts("PASS: test_oom_fault_injection");
  return (rc < 0) ? 1 : 0;
}

/** @} */

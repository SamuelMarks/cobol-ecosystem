/**
 * @file test_interop_and_legacy.c
 * @brief Unit tests for Modules L & M: Zero-copy `JSON_Value *` borrow/adopt/
 * take, `cdd_type_info` & `cdd_enum_info` borrowing, 256-slot generation
 * registry (`STALE_HANDLE`, `REGISTRY_FULL`), binary `commarea_dispatch`, pure
 * ASCII `display_dispatch`, and `comm60_bind`/`comm60_exec`.
 * @defgroup cobol_serde_tests_legacy Interop & Legacy Dispatcher Suite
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
 * @brief Tests zero-copy `wrap_raw_json`, `borrow_raw_json`, `take_raw_json`,
 * `borrow_cdd_type_info`, `borrow_cdd_enum_info`, all 9 handle kinds in the
 * 256-slot registry, guard errors, and registry exhaustion.
 * @return `0` on success, non-zero on failure.
 */
static int test_zero_copy_interop_and_registry(void) {
  JSON_Value *raw = NULL;
  const void *borrowed_ptr = NULL;
  void *taken_ptr = NULL;
  cobol_serde_val_t *vhdl = NULL;
  cobol_serde_obj_t *ohdl = NULL;
  cobol_serde_arr_t *ahdl = NULL;
  cobol_serde_push_t *phdl = NULL;
  cobol_serde_type_t *th = NULL;
  cobol_serde_enum_t *eh = NULL;
  cobol_serde_sql_row_t *rhdl = NULL;
  cobol_serde_sql_rowset_t *rshdl = NULL;
  cobol_serde_sql_params_t *pmhdl = NULL;
  struct cobol_serde_val fake_val;
  struct cobol_serde_type fake_type;
  struct cobol_serde_enum fake_enum;
  cobol_serde_val_t *slots[257];
  cobol_serde_u32_t slot = 0u;
  cobol_serde_u32_t gen = 0u;
  void *resolved = NULL;
  size_t i;

  /* Guard checks on wrap_raw_json, borrow_raw_json, take_raw_json */
  CSRD_CHECK(cdd_json_parse_string("{\"rest\":true}", &raw) == CDD_C_SUCCESS);
  CSRD_CHECK(cobol_serde_wrap_raw_json(raw, 0, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_wrap_raw_json(NULL, 0, &vhdl) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_borrow_raw_json(NULL, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_borrow_raw_json(NULL, &borrowed_ptr) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_take_raw_json(NULL, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_take_raw_json(NULL, &taken_ptr) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);

  memset(&fake_val, 0, sizeof(fake_val));
  fake_val.magic = CSRD_FREED_MAGIC;
  CSRD_CHECK(cobol_serde_borrow_raw_json(&fake_val, &borrowed_ptr) ==
             COBOL_SERDE_ERR_STALE_HANDLE);
  CSRD_CHECK(cobol_serde_take_raw_json(&fake_val, &taken_ptr) ==
             COBOL_SERDE_ERR_STALE_HANDLE);

  /* Wrap borrowed vs owned JSON_Value * */
  CSRD_CHECK(cobol_serde_wrap_raw_json(raw, 0, &vhdl) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_borrow_raw_json(vhdl, &borrowed_ptr) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(borrowed_ptr == (const void *)raw);
  CSRD_CHECK(cobol_serde_take_raw_json(vhdl, &taken_ptr) ==
             COBOL_SERDE_ERR_STALE_HANDLE);
  CSRD_CHECK(cobol_serde_val_free(vhdl) == COBOL_SERDE_OK);

  /* Wrap owned -> register in slot -> take_raw_json vacates slot -> free raw */
  CSRD_CHECK(cobol_serde_legacy_reset() == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_wrap_raw_json(raw, 1, &vhdl) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, vhdl, &slot,
                                          &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_take_raw_json(vhdl, &taken_ptr) == COBOL_SERDE_OK);
  CSRD_CHECK(taken_ptr == (void *)raw);
  CSRD_CHECK(
      cobol_serde_handle_from_slot(COBOL_SERDE_HDL_VAL, slot, gen, &resolved) ==
      COBOL_SERDE_ERR_STALE_HANDLE);

  /* Also take_raw_json when unregistered (slot == 0) */
  CSRD_CHECK(cobol_serde_wrap_raw_json(raw, 1, &vhdl) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_take_raw_json(vhdl, &taken_ptr) == COBOL_SERDE_OK);
  CSRD_CHECK(cdd_json_value_free(raw) == CDD_C_SUCCESS);

  /* Borrow cdd_type_info and cdd_enum_info + NULL / invalid / stale guards */
  CSRD_CHECK(cobol_serde_borrow_cdd_type_info(NULL, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_borrow_cdd_type_info(NULL, &borrowed_ptr) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  memset(&fake_type, 0, sizeof(fake_type));
  fake_type.magic = CSRD_FREED_MAGIC;
  CSRD_CHECK(cobol_serde_borrow_cdd_type_info(&fake_type, &borrowed_ptr) ==
             COBOL_SERDE_ERR_STALE_HANDLE);
  fake_type.magic = 0x12345678u;
  CSRD_CHECK(cobol_serde_borrow_cdd_type_info(&fake_type, &borrowed_ptr) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);

  CSRD_CHECK(cobol_serde_type_parse_cpy("01 R.\n 05 A PIC X(2).\n", 22u,
                                        COBOL_SERDE_CPY_FREE, NULL,
                                        &th) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_borrow_cdd_type_info(th, &borrowed_ptr) ==
                 COBOL_SERDE_OK &&
             borrowed_ptr != NULL);

  CSRD_CHECK(cobol_serde_borrow_cdd_enum_info(NULL, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_borrow_cdd_enum_info(NULL, &borrowed_ptr) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  memset(&fake_enum, 0, sizeof(fake_enum));
  fake_enum.magic = CSRD_FREED_MAGIC;
  CSRD_CHECK(cobol_serde_borrow_cdd_enum_info(&fake_enum, &borrowed_ptr) ==
             COBOL_SERDE_ERR_STALE_HANDLE);
  fake_enum.magic = 0x12345678u;
  CSRD_CHECK(cobol_serde_borrow_cdd_enum_info(&fake_enum, &borrowed_ptr) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);

  CSRD_CHECK(cobol_serde_enum_new("E", 1u, 0, &eh) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_enum_add_variant(eh, "V1", 2u, "v1", 2u, 1, 0) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_borrow_cdd_enum_info(eh, &borrowed_ptr) ==
                 COBOL_SERDE_OK &&
             borrowed_ptr != NULL);

  /* Exercise all 9 handle kinds in slot_from_handle, handle_from_slot,
   * OP_HANDLE_FREE, and legacy_reset */
  CSRD_CHECK(cobol_serde_legacy_reset() == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_json_parse("{\"a\":[1]}", 9u, 0, &vhdl, NULL) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_as_object(vhdl, &ohdl) == COBOL_SERDE_OK);
  {
    cobol_serde_val_t *av = NULL;
    CSRD_CHECK(cobol_serde_obj_get_val(ohdl, "a", 1u, &av) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_val_as_array(av, &ahdl) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_val_free(av) == COBOL_SERDE_OK);
  }
  CSRD_CHECK(cobol_serde_push_new(&phdl) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_row_new(&rhdl) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_sql_rowset_new(&rshdl) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_sql_params_new(&pmhdl) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, vhdl, &slot,
                                          &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_OBJ, ohdl, &slot,
                                          &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_ARR, ahdl, &slot,
                                          &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_PUSH, phdl, &slot,
                                          &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_TYPE, th, &slot,
                                          &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_ENUM, eh, &slot,
                                          &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_SQL_ROW, rhdl, &slot,
                                          &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_SQL_ROWSET, rshdl,
                                          &slot, &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_SQL_PARAMS, pmhdl,
                                          &slot, &gen) == COBOL_SERDE_OK);

  /* Guard branches on slot_register, slot_lookup, and vacate_slot */
  CSRD_CHECK(
      cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, vhdl, NULL, &gen) ==
      COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(
      cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, vhdl, &slot, NULL) ==
      COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(
      cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, NULL, &slot, &gen) ==
      COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_slot_from_handle((cobol_serde_handle_kind_t)99, vhdl,
                                          &slot,
                                          &gen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, &fake_val, &slot,
                                          &gen) ==
             COBOL_SERDE_ERR_STALE_HANDLE);
  CSRD_CHECK(
      cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, eh, &slot, &gen) ==
      COBOL_SERDE_ERR_INVALID_HANDLE);

  /* Out-of-range cur_slot & vacated cur_slot re-registration branches */
  CSRD_CHECK(csrd_legacy_vacate_slot((cobol_serde_handle_kind_t)0, 1u) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(csrd_legacy_vacate_slot((cobol_serde_handle_kind_t)99, 1u) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(csrd_legacy_vacate_slot(COBOL_SERDE_HDL_VAL, 0u) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(csrd_legacy_vacate_slot(COBOL_SERDE_HDL_VAL, 300u) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(csrd_legacy_vacate_slot(COBOL_SERDE_HDL_VAL, vhdl->slot) ==
             COBOL_SERDE_OK);
  /* Re-register when vhdl->slot == 1 but table slot was vacated */
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, vhdl, &slot,
                                          &gen) == COBOL_SERDE_OK);
  /* Re-register when vhdl->slot > 256 */
  CSRD_CHECK(csrd_legacy_vacate_slot(COBOL_SERDE_HDL_VAL, slot) ==
             COBOL_SERDE_OK);
  vhdl->slot = 300u;
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, vhdl, &slot,
                                          &gen) == COBOL_SERDE_OK);

  /* Lookup guard branches */
  CSRD_CHECK(cobol_serde_handle_from_slot(COBOL_SERDE_HDL_VAL, 1u, gen, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_handle_from_slot((cobol_serde_handle_kind_t)0, 1u, gen,
                                          &resolved) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_handle_from_slot((cobol_serde_handle_kind_t)99, 1u,
                                          gen, &resolved) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(
      cobol_serde_handle_from_slot(COBOL_SERDE_HDL_VAL, 0u, gen, &resolved) ==
      COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(
      cobol_serde_handle_from_slot(COBOL_SERDE_HDL_VAL, 257u, gen, &resolved) ==
      COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(
      cobol_serde_handle_from_slot(COBOL_SERDE_HDL_VAL, 1u, 0u, &resolved) ==
      COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(
      cobol_serde_handle_from_slot(COBOL_SERDE_HDL_VAL, 250u, 1u, &resolved) ==
      COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(cobol_serde_handle_from_slot(COBOL_SERDE_HDL_VAL, slot, gen + 99u,
                                          &resolved) ==
             COBOL_SERDE_ERR_STALE_HANDLE);
  CSRD_CHECK(cobol_serde_handle_from_slot(COBOL_SERDE_HDL_VAL, slot, gen,
                                          &resolved) == COBOL_SERDE_OK &&
             resolved == (void *)vhdl);

  /* Reset destroys all 9 active handle kinds cleanly */
  CSRD_CHECK(cobol_serde_legacy_reset() == COBOL_SERDE_OK);

  /* 256-slot registry exhaustion (`REGISTRY_FULL`) & `STALE_HANDLE` */
  for (i = 0u; i < 256u; i++) {
    CSRD_CHECK(cobol_serde_val_new_null(&slots[i]) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, slots[i],
                                            &slot, &gen) == COBOL_SERDE_OK);
    CSRD_CHECK(slot == (cobol_serde_u32_t)(i + 1u));
  }
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, slots[0], &slot,
                                          &gen) == COBOL_SERDE_OK &&
             slot == 1u);

  CSRD_CHECK(cobol_serde_val_new_null(&slots[256]) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, slots[256],
                                          &slot, &gen) ==
             COBOL_SERDE_ERR_REGISTRY_FULL);
  CSRD_CHECK(cobol_serde_val_free(slots[256]) == COBOL_SERDE_OK);

  /* OP_JSON_PARSE when HDL_VAL registry is full -> frees parsed handle */
  {
    cobol_serde_commarea_t ca;
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_JSON_PARSE;
    memcpy(ca.in_buf, "{}", 2u);
    ca.in_len = 2u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) ==
               COBOL_SERDE_ERR_REGISTRY_FULL);
  }

  CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, slots[0], &slot,
                                          &gen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_val_free(slots[0]) == COBOL_SERDE_OK);
  CSRD_CHECK(
      cobol_serde_handle_from_slot(COBOL_SERDE_HDL_VAL, slot, gen, &resolved) ==
      COBOL_SERDE_ERR_STALE_HANDLE);

  CSRD_CHECK(cobol_serde_legacy_reset() == COBOL_SERDE_OK);
  return 0;
}

/**
 * @brief Exercises all 21 opcodes, error paths, >512B multi-slice staging, OOM
 * countdowns, `display_dispatch` edge cases, and `comm60_bind`/`comm60_exec`.
 * @return `0` on success, non-zero on failure.
 */
static int test_commarea_display_and_comm60(void) {
  cobol_serde_commarea_t ca;
  char disp[COBOL_SERDE_DISPLAY_CA_BYTE_SIZE];
  cobol_serde_u32_t v_slot = 0u;
  cobol_serde_u32_t v_gen = 0u;
  cobol_serde_u32_t t_slot = 0u;
  cobol_serde_u32_t t_gen = 0u;
  cobol_serde_u32_t big_slot = 0u;
  cobol_serde_u32_t big_gen = 0u;
  cobol_serde_u32_t e_slot = 0u;
  cobol_serde_u32_t e_gen = 0u;
  cobol_serde_i32_t step;
  size_t i;

  CSRD_CHECK(cobol_serde_commarea_dispatch(NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);

  /* OP_VERSION (1) */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_VERSION;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK &&
             ca.out_len > 0u);

  /* OP_SLICE_APPEND edge cases: in_len==0 all spaces, in_len>512 clamping,
   * multi-chunk >1024B growth, and OOM */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SLICE_APPEND;
  memset(ca.in_buf, ' ', sizeof(ca.in_buf));
  ca.in_len = 0u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK &&
             ca.total_len == 0u);

  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_legacy_reset() == COBOL_SERDE_OK);
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SLICE_APPEND;
  memcpy(ca.in_buf, "abc", 3u);
  ca.in_len = 3u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_ERR_MEMORY);
  CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);

  /* Grow g_stage_in past 1024 bytes (3 * 512 = 1536 bytes) */
  for (i = 0u; i < 3u; i++) {
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SLICE_APPEND;
    memset(ca.in_buf, 'a', sizeof(ca.in_buf));
    ca.in_len = 999u; /* clamps to 512 */
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);
  }
  CSRD_CHECK(cobol_serde_legacy_reset() == COBOL_SERDE_OK);

  /* OP_JSON_PARSE (2): syntax error + trimmed in_len==0 + >512B JSON */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_JSON_PARSE;
  memcpy(ca.in_buf, "{bad", 4u);
  ca.in_len = 4u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_ERR_PARSE);

  /* Stage JSON via OP_SLICE_APPEND and consume via OP_JSON_PARSE */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SLICE_APPEND;
  memcpy(ca.in_buf, "{\"staged\":1}", 12u);
  ca.in_len = 12u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);

  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_JSON_PARSE;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_legacy_reset() == COBOL_SERDE_OK);

  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_JSON_PARSE;
  memset(ca.in_buf, ' ', sizeof(ca.in_buf));
  memcpy(ca.in_buf, "{\"user\":\"HOPPER\",\"id\":60,\"empty\":\"\"}", 36u);
  ca.in_len = 0u; /* exercises trim_if_zero == 1 */
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);
  v_slot = ca.out_slot;
  v_gen = ca.out_gen;

  /* OP_JSON_SERIALIZE (3): invalid slot + OOM sweep + success */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_JSON_SERIALIZE;
  ca.handle_slot = 99u;
  ca.handle_gen = 1u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

  for (step = 1; step <= 20; step++) {
    cobol_serde_error_t orc;
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_JSON_SERIALIZE;
    ca.handle_slot = v_slot;
    ca.handle_gen = v_gen;
    ca.arg_i32 = (cobol_serde_i32_t)COBOL_SERDE_SER_CANONICAL_JCS;
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    orc = cobol_serde_commarea_dispatch(&ca);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    if (orc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
  }

  /* Build >512-byte JSON string in a handle so csrd_store_text_out & SLICE_READ
   * cover >512B truncation + multi-slice reading + exact-end & OOB offsets */
  {
    cobol_serde_val_t *big_v = NULL;
    char big_str[600];
    cobol_serde_u32_t bs = 0u;
    cobol_serde_u32_t bg = 0u;
    memset(big_str, 'Z', sizeof(big_str));
    CSRD_CHECK(cobol_serde_val_new_str(big_str, 600u, 0, &big_v) ==
               COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, big_v, &bs,
                                            &bg) == COBOL_SERDE_OK);
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_JSON_SERIALIZE;
    ca.handle_slot = bs;
    ca.handle_gen = bg;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK &&
               ca.out_len == 512u && ca.total_len == 602u);

    /* OP_SLICE_READ: offset 0 (>512 rem), offset 602 (0 rem), offset 999 (OOB)
     */
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SLICE_READ;
    ca.slice_offset = 0u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK &&
               ca.out_len == 512u);

    ca.slice_offset = 602u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK &&
               ca.out_len == 0u);

    ca.slice_offset = 603u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) ==
               COBOL_SERDE_ERR_OUT_OF_BOUNDS);
  }

  /* OP_JSONPATH_GET_STR (5) & OP_PTR_GET_STR (6): bad slot, not found, empty
   * string, OOM sweeps, and success */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_JSONPATH_GET_STR;
  ca.handle_slot = 99u;
  ca.handle_gen = 1u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

  ca.handle_slot = v_slot;
  ca.handle_gen = v_gen;
  memcpy(ca.in_buf, "$.missing", 9u);
  ca.in_len = 9u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_ERR_NOT_FOUND);

  memcpy(ca.in_buf, "$.empty", 7u);
  ca.in_len = 7u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK &&
             ca.out_len == 0u);

  for (step = 1; step <= 20; step++) {
    cobol_serde_error_t orc;
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_JSONPATH_GET_STR;
    ca.handle_slot = v_slot;
    ca.handle_gen = v_gen;
    memcpy(ca.in_buf, "$.user", 6u);
    ca.in_len = 6u;
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    orc = cobol_serde_commarea_dispatch(&ca);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    if (orc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
  }
  CSRD_CHECK(memcmp(ca.out_buf, "HOPPER", 6u) == 0);

  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_PTR_GET_STR;
  ca.handle_slot = 99u;
  ca.handle_gen = 1u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

  ca.handle_slot = v_slot;
  ca.handle_gen = v_gen;
  memcpy(ca.in_buf, "/missing", 8u);
  ca.in_len = 8u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_ERR_NOT_FOUND);

  for (step = 1; step <= 20; step++) {
    cobol_serde_error_t orc;
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_PTR_GET_STR;
    ca.handle_slot = v_slot;
    ca.handle_gen = v_gen;
    memcpy(ca.in_buf, "/id", 3u);
    ca.in_len = 3u;
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    orc = cobol_serde_commarea_dispatch(&ca);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    if (orc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
  }
  CSRD_CHECK(memcmp(ca.out_buf, "60", 2u) == 0);

  /* OP_TYPE_PARSE (7): syntax error, REGISTRY_FULL, small & >512B types */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_TYPE_PARSE;
  ca.arg_i32 = (cobol_serde_i32_t)COBOL_SERDE_CPY_FREE;
  memcpy(ca.in_buf, "BAD CPY", 7u);
  ca.in_len = 7u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) ==
             COBOL_SERDE_ERR_TYPE_DEF_SYNTAX);

  {
    cobol_serde_type_t *tslots[256];
    cobol_serde_u32_t ts = 0u;
    cobol_serde_u32_t tg = 0u;
    for (i = 0u; i < 256u; i++) {
      CSRD_CHECK(cobol_serde_type_parse_cpy("01 R. 05 A PIC X.", 17u,
                                            COBOL_SERDE_CPY_FREE, NULL,
                                            &tslots[i]) == COBOL_SERDE_OK);
      CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_TYPE, tslots[i],
                                              &ts, &tg) == COBOL_SERDE_OK);
    }
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_TYPE_PARSE;
    ca.arg_i32 = (cobol_serde_i32_t)COBOL_SERDE_CPY_FREE;
    memcpy(ca.in_buf, "01 R. 05 A PIC X.", 17u);
    ca.in_len = 17u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) ==
               COBOL_SERDE_ERR_REGISTRY_FULL);
    for (i = 0u; i < 256u; i++) {
      CSRD_CHECK(cobol_serde_type_free(tslots[i]) == COBOL_SERDE_OK);
    }
  }

  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_TYPE_PARSE;
  ca.arg_i32 = (cobol_serde_i32_t)COBOL_SERDE_CPY_FREE;
  {
    const char *cpy =
        "01 P.\n 05 K PIC X(2).\n    88 K-A VALUE 'AA'.\n 05 V PIC 9(2).\n";
    memcpy(ca.in_buf, cpy, strlen(cpy));
    ca.in_len = (cobol_serde_u32_t)strlen(cpy);
  }
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);
  t_slot = ca.out_slot;
  t_gen = ca.out_gen;

  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_TYPE_PARSE;
  ca.arg_i32 = (cobol_serde_i32_t)COBOL_SERDE_CPY_FREE;
  memcpy(ca.in_buf, "01 BIG. 05 X PIC X(600).", 24u);
  ca.in_len = 24u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);
  big_slot = ca.out_slot;
  big_gen = ca.out_gen;

  /* OP_REC_TO_JSON (8): bad slot, >512B BUFFER_TOO_SMALL, in_len==0, OOM sweep
   */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_REC_TO_JSON;
  ca.handle_slot = 99u;
  ca.handle_gen = 1u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_REC_TO_JSON;
  ca.handle_slot = big_slot;
  ca.handle_gen = big_gen;
  ca.in_len = 0u; /* record_byte_size 600 > 512 -> BUFFER_TOO_SMALL */
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) ==
             COBOL_SERDE_ERR_BUFFER_TOO_SMALL);

  for (step = 1; step <= 30; step++) {
    cobol_serde_error_t orc;
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_REC_TO_JSON;
    ca.handle_slot = t_slot;
    ca.handle_gen = t_gen;
    memcpy(ca.in_buf, "AA42", 4u);
    ca.in_len = 0u; /* exercises in_len == 0 && record_byte_size <= 512 */
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
    orc = cobol_serde_commarea_dispatch(&ca);
    CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
    if (orc == COBOL_SERDE_OK) {
      break;
    }
    CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
  }

  /* Also exercise OP_REC_TO_JSON with explicit in_len > 0 */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_REC_TO_JSON;
  ca.handle_slot = t_slot;
  ca.handle_gen = t_gen;
  memcpy(ca.in_buf, "AA42", 4u);
  ca.in_len = 4u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);

  /* OP_REC_FROM_JSON (9): bad slot, bad JSON, valid JSON */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_REC_FROM_JSON;
  ca.handle_slot = 99u;
  ca.handle_gen = 1u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

  ca.handle_slot = t_slot;
  ca.handle_gen = t_gen;
  memcpy(ca.in_buf, "{bad", 4u);
  ca.in_len = 4u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_ERR_PARSE);

  memcpy(ca.in_buf, "{\"K\":\"AA\",\"V\":99}", 17u);
  ca.in_len = 17u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK &&
             memcmp(ca.out_buf, "AA99", 4u) == 0);

  /* OP_ENUM_FROM_CPY (10): not found, REGISTRY_FULL, success */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_ENUM_FROM_CPY;
  memcpy(ca.in_buf, "01 E. 05 K PIC X(2).", 20u);
  ca.in_len = 20u;
  memset(ca.out_buf, ' ', sizeof(ca.out_buf));
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_ERR_NOT_FOUND);

  {
    cobol_serde_enum_t *eslots[256];
    cobol_serde_u32_t es = 0u;
    cobol_serde_u32_t eg = 0u;
    for (i = 0u; i < 256u; i++) {
      CSRD_CHECK(cobol_serde_enum_new("E", 1u, 0, &eslots[i]) ==
                 COBOL_SERDE_OK);
      CSRD_CHECK(cobol_serde_slot_from_handle(COBOL_SERDE_HDL_ENUM, eslots[i],
                                              &es, &eg) == COBOL_SERDE_OK);
    }
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_ENUM_FROM_CPY;
    {
      const char *ecpy = "01 E.\n 05 K PIC X(2).\n    88 K-A VALUE 'AA'.\n";
      memcpy(ca.in_buf, ecpy, strlen(ecpy));
      ca.in_len = (cobol_serde_u32_t)strlen(ecpy);
      memset(ca.out_buf, ' ', sizeof(ca.out_buf));
    }
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) ==
               COBOL_SERDE_ERR_REGISTRY_FULL);
    for (i = 0u; i < 256u; i++) {
      CSRD_CHECK(cobol_serde_enum_free(eslots[i]) == COBOL_SERDE_OK);
    }
  }

  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_ENUM_FROM_CPY;
  ca.arg_i32 = (cobol_serde_i32_t)COBOL_SERDE_CASE_SNAKE;
  {
    const char *ecpy = "01 E.\n 05 K PIC X(2).\n    88 K-A VALUE 'AA'.\n";
    memcpy(ca.in_buf, ecpy, strlen(ecpy));
    ca.in_len = (cobol_serde_u32_t)strlen(ecpy);
    memset(ca.out_buf, ' ', sizeof(ca.out_buf));
  }
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);
  e_slot = ca.out_slot;
  e_gen = ca.out_gen;

  /* OP_ENUM_TO_STR (11) & OP_ENUM_FROM_STR (12): bad slot + valid slot */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_ENUM_TO_STR;
  ca.handle_slot = 99u;
  ca.handle_gen = 1u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

  ca.handle_slot = e_slot;
  ca.handle_gen = e_gen;
  ca.arg_i32 = 0;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK &&
             memcmp(ca.out_buf, "k_a", 3u) == 0);

  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_ENUM_FROM_STR;
  ca.handle_slot = 99u;
  ca.handle_gen = 1u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

  ca.handle_slot = e_slot;
  ca.handle_gen = e_gen;
  memcpy(ca.in_buf, "k_a", 3u);
  ca.in_len = 3u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK &&
             ca.arg_i32 == 0);

  /* OP_SQL_SCALAR_TO_LIT (13): STR vs ZONED, signed & is_null flags */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SQL_SCALAR_TO_LIT;
  ca.arg_i32 = (cobol_serde_i32_t)COBOL_SERDE_SCALAR_STR;
  memcpy(ca.in_buf, "OK", 2u);
  ca.in_len = 2u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK &&
             memcmp(ca.out_buf, "'OK'", 4u) == 0);

  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SQL_SCALAR_TO_LIT;
  ca.arg_i32 = (cobol_serde_i32_t)COBOL_SERDE_SCALAR_ZONED;
  ca.arg2_i32 = (cobol_serde_i32_t)((3u << 16) | 3u); /* sgn=1, is_null=1 */
  memcpy(ca.in_buf, "123", 3u);
  ca.in_len = 3u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK &&
             memcmp(ca.out_buf, "NULL", 4u) == 0);

  /* OP_SQL_SCALAR_FROM_LIT (14): out_len==0, out_len==4, out_len>512, sgn=1 */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SQL_SCALAR_FROM_LIT;
  ca.arg_i32 = (cobol_serde_i32_t)COBOL_SERDE_SCALAR_STR;
  ca.arg2_i32 = 1; /* sgn = 1 */
  ca.out_len = 4u;
  memcpy(ca.in_buf, "'OK'", 4u);
  ca.in_len = 4u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK &&
             memcmp(ca.out_buf, "OK  ", 4u) == 0);

  ca.out_len = 999u; /* > 512 clamps to 512 */
  ca.arg2_i32 = 0;   /* sgn = 0 */
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);

  ca.out_len = 0u; /* == 0 defaults to 512 */
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);

  /* OP_SQL_REC_TO_INSERT (15): bad slot, empty tbl, >512B error, in_len==0 */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SQL_REC_TO_INSERT;
  ca.handle_slot = 99u;
  ca.handle_gen = 1u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SQL_REC_TO_INSERT;
  ca.handle_slot = big_slot;
  ca.handle_gen = big_gen;
  memset(ca.out_buf, ' ', sizeof(ca.out_buf)); /* tlen == 0 -> "TBL" */
  ca.in_len = 0u;                              /* 600 > 512 -> error */
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) ==
             COBOL_SERDE_ERR_BUFFER_TOO_SMALL);

  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SQL_REC_TO_INSERT;
  ca.handle_slot = t_slot;
  ca.handle_gen = t_gen;
  ca.arg_i32 = (cobol_serde_i32_t)COBOL_SERDE_SQL_SQLITE;
  memset(ca.out_buf, ' ', sizeof(ca.out_buf));
  memcpy(ca.out_buf, "items", 5u);
  memcpy(ca.in_buf, "AA12", 4u);
  ca.in_len = 0u; /* exercises in_len == 0 && record_byte_size <= 512 */
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);

  memset(ca.out_buf, ' ', sizeof(ca.out_buf));
  memcpy(ca.out_buf, "items", 5u);
  ca.in_len = 4u; /* exercises in_len > 0 */
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);

  /* OP_SQL_REC_FROM_INSERT (16): bad slot, bad SQL, valid SQL */
  {
    char saved_sql[256];
    cobol_serde_u32_t saved_len = ca.out_len;
    memcpy(saved_sql, ca.out_buf, (size_t)saved_len);

    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SQL_REC_FROM_INSERT;
    ca.handle_slot = 99u;
    ca.handle_gen = 1u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

    ca.handle_slot = t_slot;
    ca.handle_gen = t_gen;
    memcpy(ca.in_buf, "BAD SQL", 7u);
    ca.in_len = 7u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

    memcpy(ca.in_buf, saved_sql, (size_t)saved_len);
    ca.in_len = saved_len;
    ca.arg_i32 = 1;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK &&
               memcmp(ca.out_buf, "AA12", 4u) == 0);
  }

  /* OP_SQL_SARR_TO_IN (17): error (count==0) & valid */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SQL_SARR_TO_IN;
  ca.arg_i32 = (cobol_serde_i32_t)COBOL_SERDE_SCALAR_STR;
  ca.arg2_i32 = 0;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_ERR_INVALID_ARG);

  ca.arg2_i32 = (cobol_serde_i32_t)((2u << 16) | 2u);
  memcpy(ca.in_buf, "AABB", 4u);
  ca.in_len = 999u; /* exercises csrd_select_input in_len > 512 clamping */
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK &&
             memcmp(ca.out_buf, "('AA', 'BB')", 12u) == 0);

  /* OP_SQL_RARR_TO_INSERT (18): bad slot, error (count==0), named & empty tbl
   */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SQL_RARR_TO_INSERT;
  ca.handle_slot = 99u;
  ca.handle_gen = 1u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

  ca.handle_slot = t_slot;
  ca.handle_gen = t_gen;
  ca.arg_i32 = (cobol_serde_i32_t)COBOL_SERDE_SQL_SQLITE;
  ca.arg2_i32 = 0; /* 0 rows -> INVALID_ARG */
  memset(ca.out_buf, ' ', sizeof(ca.out_buf));
  memcpy(ca.out_buf, "items", 5u);
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_ERR_INVALID_ARG);

  ca.arg2_i32 = 2;
  memset(ca.out_buf, ' ', sizeof(ca.out_buf)); /* empty tbl -> "TBL" */
  memcpy(ca.in_buf, "AA11AA22", 8u);
  ca.in_len = 8u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);

  /* OP_MERGE_PATCH (22), OP_SCHEMA_VALIDATE (23), OP_SQL_RARR_ROWSET (24) */
  {
    cobol_serde_u32_t doc_s = 0u;
    cobol_serde_u32_t doc_g = 0u;
    cobol_serde_u32_t sch_s = 0u;
    cobol_serde_u32_t sch_g = 0u;
    cobol_serde_u32_t mrg_s = 0u;
    cobol_serde_u32_t mrg_g = 0u;
    char big_rec[600];

    /* Parse baseline doc & schema */
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_JSON_PARSE;
    memcpy(ca.in_buf, "{\"k\":\"v\",\"n\":1}", 15u);
    ca.in_len = 15u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);
    doc_s = ca.out_slot;
    doc_g = ca.out_gen;

    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_JSON_PARSE;
    memcpy(
        ca.in_buf,
        "{\"type\":\"object\",\"properties\":{\"n\":{\"type\":\"integer\"}}}",
        55u);
    ca.in_len = 55u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);
    sch_s = ca.out_slot;
    sch_g = ca.out_gen;

    /* OP_MERGE_PATCH: bad slot, bad patch JSON, OOM sweep, REGISTRY_FULL, ok */
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_MERGE_PATCH;
    ca.handle_slot = 99u;
    ca.handle_gen = 1u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

    ca.handle_slot = doc_s;
    ca.handle_gen = doc_g;
    memcpy(ca.in_buf, "{bad", 4u);
    ca.in_len = 4u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_ERR_PARSE);

    for (step = 1; step <= 30; step++) {
      cobol_serde_error_t orc;
      memset(&ca, 0, sizeof(ca));
      ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_MERGE_PATCH;
      ca.handle_slot = doc_s;
      ca.handle_gen = doc_g;
      memcpy(ca.in_buf, "{\"n\":2}", 7u);
      ca.in_len = 7u;
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
      orc = cobol_serde_commarea_dispatch(&ca);
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
      if (orc == COBOL_SERDE_OK) {
        mrg_s = ca.out_slot;
        mrg_g = ca.out_gen;
        break;
      }
      CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
    }
    CSRD_CHECK(mrg_s != 0u);

    /* OP_MERGE_PATCH when HDL_VAL registry is full */
    {
      cobol_serde_val_t *fill[256];
      size_t filled = 0u;
      for (i = 0u; i < 256u; i++) {
        cobol_serde_u32_t fs = 0u;
        cobol_serde_u32_t fg = 0u;
        cobol_serde_val_t *fv = NULL;
        CSRD_CHECK(cobol_serde_val_new_null(&fv) == COBOL_SERDE_OK);
        if (cobol_serde_slot_from_handle(COBOL_SERDE_HDL_VAL, fv, &fs, &fg) ==
            COBOL_SERDE_OK) {
          fill[filled++] = fv;
        } else {
          CSRD_CHECK(cobol_serde_val_free(fv) == COBOL_SERDE_OK);
          break;
        }
      }
      memset(&ca, 0, sizeof(ca));
      ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_MERGE_PATCH;
      ca.handle_slot = doc_s;
      ca.handle_gen = doc_g;
      memcpy(ca.in_buf, "{\"n\":3}", 7u);
      ca.in_len = 7u;
      CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) ==
                 COBOL_SERDE_ERR_REGISTRY_FULL);
      for (i = 0u; i < filled; i++) {
        CSRD_CHECK(cobol_serde_val_free(fill[i]) == COBOL_SERDE_OK);
      }
    }

    /* OP_SCHEMA_VALIDATE: bad handle_slot, bad aux_slot, invalid doc, valid */
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SCHEMA_VALIDATE;
    ca.handle_slot = 99u;
    ca.handle_gen = 1u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

    ca.handle_slot = mrg_s;
    ca.handle_gen = mrg_g;
    ca.aux_slot = 99u;
    ca.aux_gen = 1u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

    ca.aux_slot = sch_s;
    ca.aux_gen = sch_g;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);

    /* Create invalid doc {"n":"bad"} and verify SCHEMA_INVALID */
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_MERGE_PATCH;
    ca.handle_slot = doc_s;
    ca.handle_gen = doc_g;
    memcpy(ca.in_buf, "{\"n\":\"bad\"}", 11u);
    ca.in_len = 11u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SCHEMA_VALIDATE;
    ca.handle_slot = ca.out_slot;
    ca.handle_gen = ca.out_gen;
    ca.aux_slot = sch_s;
    ca.aux_gen = sch_g;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) ==
               COBOL_SERDE_ERR_SCHEMA_INVALID);

    /* OP_SQL_RARR_ROWSET: bad slot, rcnt==0, >512B truncation, OOM, and ok */
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SQL_RARR_ROWSET;
    ca.handle_slot = 99u;
    ca.handle_gen = 1u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

    ca.handle_slot = t_slot;
    ca.handle_gen = t_gen;
    ca.arg2_i32 = 0;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK &&
               ca.arg_i32 == 0);

    /* Stage 600B input for big_slot (record_byte_size 600 -> max_rows == 0) */
    memset(big_rec, 'X', sizeof(big_rec));
    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SLICE_APPEND;
    memcpy(ca.in_buf, big_rec, 512u);
    ca.in_len = 512u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);
    memcpy(ca.in_buf, big_rec + 512u, 88u);
    ca.in_len = 88u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);

    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SQL_RARR_ROWSET;
    ca.handle_slot = big_slot;
    ca.handle_gen = big_gen;
    ca.arg2_i32 = 1;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

    for (step = 1; step <= 200; step++) {
      cobol_serde_error_t orc;
      memset(&ca, 0, sizeof(ca));
      ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_SQL_RARR_ROWSET;
      ca.handle_slot = t_slot;
      ca.handle_gen = t_gen;
      ca.arg_i32 = 1;
      ca.arg2_i32 = 2;
      memcpy(ca.in_buf, "AA11AA22", 8u);
      ca.in_len = 8u;
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(step) == COBOL_SERDE_OK);
      orc = cobol_serde_commarea_dispatch(&ca);
      CSRD_CHECK(cobol_serde_test_set_alloc_fail_after(0) == COBOL_SERDE_OK);
      if (orc == COBOL_SERDE_OK) {
        break;
      }
      CSRD_CHECK(orc == COBOL_SERDE_ERR_MEMORY);
    }
    CSRD_CHECK(ca.arg_i32 == 2 && ca.out_len == 8u &&
               memcmp(ca.out_buf, "AA11AA22", 8u) == 0);
  }

  /* OP_HANDLE_FREE (4) across all 9 handle kinds + bad slot */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_HANDLE_FREE;
  ca.arg_i32 = (cobol_serde_i32_t)COBOL_SERDE_HDL_VAL;
  ca.handle_slot = 99u;
  ca.handle_gen = 1u;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) != COBOL_SERDE_OK);

  ca.handle_slot = v_slot;
  ca.handle_gen = v_gen;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);

  /* Also free OBJ, ARR, PUSH, TYPE, ENUM, SQL_ROW, SQL_ROWSET, SQL_PARAMS via
   * OP_HANDLE_FREE so csrd_destroy_by_kind hits every case via COMMAREA */
  {
    cobol_serde_val_t *tv = NULL;
    cobol_serde_obj_t *to = NULL;
    cobol_serde_arr_t *ta = NULL;
    cobol_serde_push_t *tp = NULL;
    cobol_serde_sql_row_t *tr = NULL;
    cobol_serde_sql_rowset_t *trs = NULL;
    cobol_serde_sql_params_t *tpm = NULL;
    void *hdls[8];
    cobol_serde_handle_kind_t kinds[8];
    size_t k;

    CSRD_CHECK(cobol_serde_json_parse("{\"a\":[1]}", 9u, 0, &tv, NULL) ==
               COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_val_as_object(tv, &to) == COBOL_SERDE_OK);
    {
      cobol_serde_val_t *av = NULL;
      CSRD_CHECK(cobol_serde_obj_get_val(to, "a", 1u, &av) == COBOL_SERDE_OK);
      CSRD_CHECK(cobol_serde_val_as_array(av, &ta) == COBOL_SERDE_OK);
      CSRD_CHECK(cobol_serde_val_free(av) == COBOL_SERDE_OK);
    }
    CSRD_CHECK(cobol_serde_push_new(&tp) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_row_new(&tr) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_sql_rowset_new(&trs) == COBOL_SERDE_OK);
    CSRD_CHECK(csrd_sql_params_new(&tpm) == COBOL_SERDE_OK);

    kinds[0] = COBOL_SERDE_HDL_OBJ;
    hdls[0] = to;
    kinds[1] = COBOL_SERDE_HDL_ARR;
    hdls[1] = ta;
    kinds[2] = COBOL_SERDE_HDL_VAL;
    hdls[2] = tv;
    kinds[3] = COBOL_SERDE_HDL_PUSH;
    hdls[3] = tp;
    kinds[4] = COBOL_SERDE_HDL_SQL_ROW;
    hdls[4] = tr;
    kinds[5] = COBOL_SERDE_HDL_SQL_ROWSET;
    hdls[5] = trs;
    kinds[6] = COBOL_SERDE_HDL_SQL_PARAMS;
    hdls[6] = tpm;
    kinds[7] = COBOL_SERDE_HDL_ENUM;
    hdls[7] = NULL;

    for (k = 0u; k < 7u; k++) {
      cobol_serde_u32_t s = 0u;
      cobol_serde_u32_t g = 0u;
      CSRD_CHECK(cobol_serde_slot_from_handle(kinds[k], hdls[k], &s, &g) ==
                 COBOL_SERDE_OK);
      memset(&ca, 0, sizeof(ca));
      ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_HANDLE_FREE;
      ca.arg_i32 = (cobol_serde_i32_t)kinds[k];
      ca.handle_slot = s;
      ca.handle_gen = g;
      CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);
    }

    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_HANDLE_FREE;
    ca.arg_i32 = (cobol_serde_i32_t)COBOL_SERDE_HDL_ENUM;
    ca.handle_slot = e_slot;
    ca.handle_gen = e_gen;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);

    memset(&ca, 0, sizeof(ca));
    ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_HANDLE_FREE;
    ca.arg_i32 = (cobol_serde_i32_t)COBOL_SERDE_HDL_TYPE;
    ca.handle_slot = t_slot;
    ca.handle_gen = t_gen;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);
  }

  /* OP_RESET (21) and INVALID_OPCODE */
  memset(&ca, 0, sizeof(ca));
  ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_RESET;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) == COBOL_SERDE_OK);

  ca.opcode = 999;
  CSRD_CHECK(cobol_serde_commarea_dispatch(&ca) ==
             COBOL_SERDE_ERR_INVALID_OPCODE);

  /* Pure ASCII USAGE DISPLAY (`1152` bytes) + COBOL-60 COMMON bridge */
  CSRD_CHECK(cobol_serde_display_dispatch(NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  memset(disp, ' ', sizeof(disp));
  memcpy(disp, "BADMAGIC", 8u);
  CSRD_CHECK(cobol_serde_display_dispatch(disp) ==
             COBOL_SERDE_ERR_INVALID_HANDLE);
  CSRD_CHECK(memcmp(disp + 12, "0027", 4u) == 0);

  /* Bad unsigned digits (< '0' and > '9') in opcode -> DECIMAL_SYNTAX */
  memset(disp, ' ', sizeof(disp));
  memcpy(disp, "CSRDCA01", 8u);
  memcpy(disp + 8, "00X1", 4u);
  CSRD_CHECK(cobol_serde_display_dispatch(disp) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  memcpy(disp + 8, "00!1", 4u);
  CSRD_CHECK(cobol_serde_display_dispatch(disp) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);

  /* Bad sign character & bad digit after sign in s64 field */
  memset(disp, ' ', sizeof(disp));
  memcpy(disp, "CSRDCA01", 8u);
  memcpy(disp + 8, "0001", 4u);
  disp[44] = '?';
  CSRD_CHECK(cobol_serde_display_dispatch(disp) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);

  disp[44] = '-';
  disp[45] = 'Z';
  CSRD_CHECK(cobol_serde_display_dispatch(disp) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);

  /* Valid display_dispatch exercising '+', '-', ' ', and '0' sign bytes */
  CSRD_CHECK(cobol_serde_comm60_bind(NULL, 0u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_comm60_exec() == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_comm60_bind(disp, 100u) ==
             COBOL_SERDE_ERR_BUFFER_TOO_SMALL);

  memset(disp, ' ', sizeof(disp));
  memcpy(disp, "CSRDCA01", 8u);
  memcpy(disp + 8, "0001", 4u); /* OP_VERSION */
  memcpy(disp + 44, "+0000000005", 11u);
  memcpy(disp + 55, " 0000000000", 11u);
  memcpy(disp + 96, "-0000000000000000042", 20u);
  CSRD_CHECK(cobol_serde_display_dispatch(disp) == COBOL_SERDE_OK);

  memcpy(disp + 44, "-0000000005", 11u);
  memcpy(disp + 55, "00000000000", 11u);
  CSRD_CHECK(cobol_serde_comm60_bind(disp, (cobol_serde_u32_t)sizeof(disp)) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_comm60_exec() == COBOL_SERDE_OK);
  CSRD_CHECK(memcmp(disp + 12, "0000", 4u) == 0);
  CSRD_CHECK(disp[44] == '-' && disp[96] == '-');
  CSRD_CHECK(cobol_serde_comm60_bind(NULL, 0u) == COBOL_SERDE_OK);
  {
    cobol_serde_commarea_t nul_ca;
    memset(&nul_ca, 0, sizeof(nul_ca));
    nul_ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_JSON_PARSE;
    memcpy(nul_ca.in_buf, "{\"a\":1}", 7u);
    nul_ca.in_len = 0u;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&nul_ca) == COBOL_SERDE_OK);
    nul_ca.opcode = (cobol_serde_i32_t)COBOL_SERDE_OP_RESET;
    CSRD_CHECK(cobol_serde_commarea_dispatch(&nul_ca) == COBOL_SERDE_OK);
  }
  return 0;
}

/**
 * @brief Entry point for Modules L & M interop and legacy test suite.
 * @return `0` on full pass, non-zero on failure.
 */
int main(void) {
  int rc = test_zero_copy_interop_and_registry();
  if (rc != 0) {
    return rc;
  }
  rc = test_commarea_display_and_comm60();
  if (rc != 0) {
    return rc;
  }
  rc = puts("PASS: test_interop_and_legacy");
  return (rc < 0) ? 1 : 0;
}

/** @} */

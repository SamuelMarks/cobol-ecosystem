# Memory Management, Handle Lifecycle & OOM Fault-Injection Guide

`cobol-serde` enforces strict, deterministic C89 ownership rules verified under **AddressSanitizer + UndefinedBehaviorSanitizer** (`-DCOBOL_SERDE_ENABLE_ASAN=ON`), **Valgrind** (`--leak-check=full --error-exitcode=1`), and exhaustive **deterministic OOM countdown sweeps** (`tests/c/test_oom_fault_injection.c`).

---

## 1. Unified Allocator Routing (`src/cobol_serde_alloc.c`)

100% of heap allocations across `cobol-serde` and `../cdd-c`'s `json_dom` engine route through a single unified hook pair:

1. `csrd_malloc`, `csrd_calloc`, `csrd_realloc`, `csrd_strdup`, `csrd_strndup`, and `csrd_free` delegate directly to `c_cdd_do_malloc` / `c_cdd_do_calloc` / `c_cdd_do_realloc` / `c_cdd_do_free`.
2. On first entry (`csrd_ensure_alloc_hooks`), `cobol-serde` registers `csrd_json_malloc_cb` and `csrd_json_free_cb` via `cdd_json_set_allocation_functions`, routing every internal `JSON_Value`, `JSON_Object`, `JSON_Array`, and JCS/Schema temporary allocation through `c_cdd_do_malloc`.
3. Every `csrd_malloc(0)` / `csrd_calloc(0, 0)` normalizes size to `>= 1` byte so ISO C89 implementation-defined `malloc(0)` behavior never produces spurious `NULL` pointers on AIX, z/OS XL C, or musl.

---

## 2. Handle Ownership Matrix

| Handle Type | Constructor(s) | Destructor | Underlying Resource Ownership |
| :--- | :--- | :--- | :--- |
| `cobol_serde_val_t` (`CSRD-VAL-HDL`) | `json_parse*`, `val_new_*`, `val_deep_copy`, `ptr_get`, `path_get`, `path_query`, `merge_patch`, `apply_patch`, `diff_patch`, `push_finish`, `rec_to_json_val`, `rec_arr_to_json_val`, `enum_arr_to_json`, `sql_row_to_json_val`, `sql_rowset_to_json_val`, `wrap_raw_json` | `cobol_serde_val_free` (`CSRD-VAL-FREE`) or `cobol_serde_take_raw_json` | Frees wrapped `JSON_Value *` **iff `is_owned == 1`**; always frees the handle wrapper struct. Note: `ptr_get`, `path_get`, `obj_val_at`, `obj_get_val`, `obj_dotget_val`, and `arr_get_val` return **borrowed** (`is_owned == 0`) child views into the parent DOM tree — keep the root `val_t` alive while reading child views, and still call `val_free` on the child view handle shell! |
| `cobol_serde_obj_t` (`CSRD-OBJ-HDL`) | `val_as_object`, `obj_get_obj`, `arr_get_obj` | `cobol_serde_obj_free` (`CSRD-OBJ-FREE`) | Non-owning view over a `JSON_Object *` inside a parent `val_t`. Frees only the `obj_t` shell; parent `val_t` owns the DOM nodes. |
| `cobol_serde_arr_t` (`CSRD-ARR-HDL`) | `val_as_array`, `obj_get_arr`, `arr_get_arr` | `cobol_serde_arr_free` (`CSRD-ARR-FREE`) | Non-owning view over a `JSON_Array *` inside a parent `val_t`. Frees only the `arr_t` shell. |
| `cobol_serde_push_t` (`CSRD-PUSH-HDL`) | `push_new` | `cobol_serde_push_free` (`CSRD-PUSH-FREE`) | Owns incremental `cdd_json_push_parser` state. Once `push_finish` succeeds, ownership of the completed `JSON_Value *` transfers to `*out_val`; still call `push_free` on `push_t`. |
| `cobol_serde_type_t` (`CSRD-TYPE-HDL`) | `type_parse_cpy`, `type_parse_file` | `cobol_serde_type_free` (`CSRD-TYPE-FREE`) | Owns all parsed Copybook field names, wire/SQL names, level-`88` condition strings, and `cdd_type_info` arrays. Reusable across any number of threads/calls once parsed. |
| `cobol_serde_enum_t` (`CSRD-ENUM-HDL`) | `enum_new`, `enum_from_copybook` | `cobol_serde_enum_free` (`CSRD-ENUM-FREE`) | Owns all variant names, wire strings, alias arrays, `THRU` literals, and `cdd_enum_info` metadata. |
| `cobol_serde_sql_row_t` (`CSRD-ROW-HDL`) | `sql_row_new`, `sql_rec_to_row`, `sql_rowset_at`, `sql_row_from_json_val` | `cobol_serde_sql_row_free` (`CSRD-SQL-ROW-FREE`) | Deep-copies and owns all column names and string/BLOB cell buffers (`sql_rowset_append` deep-copies the row, and `sql_rowset_at` returns a fresh owned `sql_row_t` copy). |
| `cobol_serde_sql_rowset_t` (`CSRD-ROWSET-HDL`) | `sql_rowset_new`, `sql_rec_arr_to_rowset`, `sql_rowset_from_json_val` | `cobol_serde_sql_rowset_free` (`CSRD-SQL-RSET-FRE`) | Owns all appended row entries and their cells. |
| `cobol_serde_sql_params_t` (`CSRD-PARAMS-HDL`) | `sql_scalar_arr_to_in_list`, `sql_rec_to_{insert,upsert,update}`, `sql_rec_arr_to_insert` (when `param_mode != INLINE`) | `cobol_serde_sql_params_free` (`CSRD-SQL-PRM-FREE`) | Owns all bound parameter cells (`NULL` is written to `*out_params` when `param_mode == INLINE`). |

---

## 3. Poisoning, Zero-Scrubbing & Use-After-Free Protection

1. **C89 Struct Poisoning**: Every destructor stamps `handle->magic = CSRD_FREED_MAGIC` (`0xDEAD4353u`) and zeroes internal raw pointers before calling `csrd_free(handle)`. If an un-scrubbed C pointer is mistakenly passed a second time before its memory is reused, `magic == CSRD_FREED_MAGIC` immediately returns `COBOL_SERDE_ERR_STALE_HANDLE` (`28`).
2. **COBOL SDK Envelope Scrubbing**: `CSRD-SCRUB-HDL` resets `CSRD-*-PTR` to `NULL`, `CSRD-*-SLOT` to `0`, and `CSRD-*-GEN` to `0` while keeping the 8-byte envelope tag (`"CSRDVL01"`, etc.) valid so the handle variable can be safely reused in subsequent `CSRD-JSON-PARSE` / `CSRD-TYPE-PARSE` calls.
3. **256-Slot Generation-Counted Legacy Registry**:
   - Each of the 9 handle kinds has 256 slots (`g_slots[9][256]`).
   - Every newly allocated handle receives a globally monotonic 32-bit generation counter (`g_csrd_gen_seq`, wrapping `0xFFFFFFFF -> 1` so `0` is never a live generation).
   - When slot `s` is freed via `COBOL_SERDE_OP_HANDLE_FREE` (or via its C destructor when `handle->slot != 0`), `g_slots[kind][s - 1].ptr` is set to `NULL`. Even after slot `s` is later recycled for a new handle with generation `g' > g`, any legacy caller presenting the old `(s, g)` pair receives `COBOL_SERDE_ERR_STALE_HANDLE` (`28`) — completely eliminating ABA use-after-free bugs in pre-pointer `COBOL-60`..`COBOL-85` programs.
   - `cobol_serde_legacy_reset()` (`CSRD-OP-RESET = 0021`) deterministically frees all live registered handles and releases internal multi-slice staging buffers (`g_stage_in`, `g_stage_out`).

---

## 4. Deterministic OOM Fault-Injection Testing

`cobol_serde_test_set_alloc_fail_after(k)` sets `g_cdd_alloc_fail = k` in `c_cdd`:

- Passing `k = 1` causes the **very next** heap allocation (whether inside `src/cobol_serde_*.c`, `c_cdd/reflect.c`, or `c_cdd/json_dom.c`) to return `NULL` / `CDD_C_ERROR_MEMORY`.
- Passing `k = N` allows `N - 1` allocations to succeed before failing the `N`-th allocation, exercising every intermediate partial-allocation rollback branch across multi-step parsers, Copybook AST builders, and SQL rowsethydrators.
- Passing `k = 0` disables fault injection and restores normal heap allocation.

Pattern used in `tests/c/test_oom_fault_injection.c`:

```c
int k;
for (k = 1; k <= 256; k++) {
  cobol_serde_error_t rc = cobol_serde_test_set_alloc_fail_after(k);
  assert(rc == COBOL_SERDE_OK);
  rc = run_workload_once();
  if (rc == COBOL_SERDE_OK) {
    /* Workload needed < k allocations; every prior OOM branch 1..(k-1) was hit! */
    rc = cobol_serde_test_set_alloc_fail_after(0);
    break;
  }
  assert(rc == COBOL_SERDE_ERR_MEMORY);
}
```

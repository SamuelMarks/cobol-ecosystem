# Unified Error Catalog & Diagnostic Recovery

`cobol-serde` enforces a **single unified error enumeration** across the entire C89 and COBOL surface ([`include/cobol_serde_error.h`](../include/cobol_serde_error.h), [`copybooks/free/cobol_serde_errors.cpy`](../copybooks/free/cobol_serde_errors.cpy), [`copybooks/fixed/cobol_serde_errors.cpy`](../copybooks/fixed/cobol_serde_errors.cpy)). Zero ad-hoc `int` return codes, zero `errno`-only side channels, and zero `abort()`/`exit()`/`STOP RUN` panics exist anywhere in library or shim code.

---

## 1. Complete 33-Variant Error Table (`0..32`)

Codes `0..7` align 1:1 with upstream `cdd_c_error_t` (`../cdd-c/include/cdd_c_error.h`), while `8..32` provide fine-grained domain diagnostics:

| Value | C89 `cobol_serde_error_t` | COBOL `01 CSRD-ERROR` Level-`88` | Meaning & Typical Trigger |
| :---: | :--- | :--- | :--- |
| `0` | `COBOL_SERDE_OK` | `CSRD-OK` | Operation succeeded (`CDD_C_SUCCESS`). |
| `1` | `COBOL_SERDE_ERR_MEMORY` | `CSRD-ERR-MEMORY` | Heap allocation failed (`CDD_C_ERROR_MEMORY` or OOM injection). |
| `2` | `COBOL_SERDE_ERR_INVALID_ARG` | `CSRD-ERR-INVALID-ARG` | Out-of-range enum selector, negative countdown, or invalid stride/width. |
| `3` | `COBOL_SERDE_ERR_IO` | `CSRD-ERR-IO` | File open/read/write failure in `*_file` APIs. |
| `4` | `COBOL_SERDE_ERR_SYSTEM` | `CSRD-ERR-SYSTEM` | Operating-system or runtime failure. |
| `5` | `COBOL_SERDE_ERR_NOT_FOUND` | `CSRD-ERR-NOT-FOUND` | Missing JSON object key, Pointer target, JSONPath match, or Copybook field. |
| `6` | `COBOL_SERDE_ERR_PARSE` | `CSRD-ERR-PARSE` | Malformed JSON, NDJSON, or hex BLOB input syntax. |
| `7` | `COBOL_SERDE_ERR_NOT_SUPPORTED` | `CSRD-ERR-NOT-SUPPORTED` | Unsupported dialect/feature combination. |
| `8` | `COBOL_SERDE_ERR_TYPE_MISMATCH` | `CSRD-ERR-TYPE-MISMATCH` | JSON/SQL value kind does not match requested getter or COBOL `PIC` type. |
| `9` | `COBOL_SERDE_ERR_OUT_OF_BOUNDS` | `CSRD-ERR-OUT-OF-BOUNDS` | Array, object member, SQL row, or column index `>= count`. |
| `10` | `COBOL_SERDE_ERR_DUP_KEY` | `CSRD-ERR-DUP-KEY` | Duplicate JSON object key when `reject_duplicate_keys != 0` or duplicate variant. |
| `11` | `COBOL_SERDE_ERR_DEPTH_LIMIT` | `CSRD-ERR-DEPTH-LIMIT` | JSON container nesting exceeds `opts->max_depth`. |
| `12` | `COBOL_SERDE_ERR_SCHEMA_INVALID` | `CSRD-ERR-SCHEMA-INVALID` | Instance failed JSON Schema Draft 2020-12 or reflection validation. |
| `13` | `COBOL_SERDE_ERR_PATCH_FAILED` | `CSRD-ERR-PATCH-FAILED` | RFC 6902 `test` assertion failed or invalid patch operation/path. |
| `14` | `COBOL_SERDE_ERR_POINTER_SYNTAX` | `CSRD-ERR-POINTER-SYNTAX` | RFC 6901 JSON Pointer lacks leading `/` or has invalid `~` escape. |
| `15` | `COBOL_SERDE_ERR_JSONPATH_SYNTAX` | `CSRD-ERR-JSONPATH_SYNTAX`* (`CSRD-ERR-JSONPATH-SYNTAX`) | Malformed RFC 9535 JSONPath selector expression. |
| `16` | `COBOL_SERDE_ERR_PUSH_INCOMPLETE` | `CSRD-ERR-PUSH-INCOMPLETE` | `push_finish` called before a complete root JSON value was fed. |
| `17` | `COBOL_SERDE_ERR_NUMERIC_OVERFLOW` | `CSRD-ERR-NUMERIC-OVERFLOW` | Value exceeds `int64`/`uint64`/`int128`, `PIC 9(p)` digit count, or 38-digit cap. |
| `18` | `COBOL_SERDE_ERR_DECIMAL_SYNTAX` | `CSRD-ERR-DECIMAL-SYNTAX` | Malformed decimal string, invalid `COMP-3` BCD nibble (`> 9`), or bad Zoned byte. |
| `19` | `COBOL_SERDE_ERR_DECIMAL_INEXACT` | `CSRD-ERR-DECIMAL-INEXACT` | Non-zero fractional digits lost under `COBOL_SERDE_ROUND_ERROR_IF_INEXACT`. |
| `20` | `COBOL_SERDE_ERR_CODEPAGE` | `CSRD-ERR-CODEPAGE` | Invalid RFC 3629 UTF-8, unpaired UTF-16 surrogate, or unmappable EBCDIC codepoint. |
| `21` | `COBOL_SERDE_ERR_TYPE_DEF_SYNTAX` | `CSRD-ERR-TYPE-DEF-SYNTAX` | Empty or syntactically invalid COBOL Copybook / `TYPEDEF` / `CLASS-ID` / DDL. |
| `22` | `COBOL_SERDE_ERR_ENUM_UNKNOWN` | `CSRD-ERR-ENUM-UNKNOWN` | Unmapped enum wire string/integer (no `@cdd(other)`) or violated level-`88` domain. |
| `23` | `COBOL_SERDE_ERR_SQL_SYNTAX` | `CSRD-ERR-SQL-SYNTAX` | Malformed SQL literal, `INSERT ... VALUES` tuple, `ARRAY[...]` text, or `CREATE TABLE`. |
| `24` | `COBOL_SERDE_ERR_FORM_SYNTAX` | `CSRD-ERR-FORM-SYNTAX` | Truncated `%XX` percent-escape or malformed `x-www-form-urlencoded` pair. |
| `25` | `COBOL_SERDE_ERR_NULL_VALUE` | `CSRD-ERR-NULL-VALUE` | JSON `null` or SQL `NULL` encountered for non-nullable COBOL field without indicator. |
| `26` | `COBOL_SERDE_ERR_NULL_POINTER` | `CSRD-ERR-NULL-POINTER` | `NULL` passed for a required C pointer parameter. |
| `27` | `COBOL_SERDE_ERR_INVALID_HANDLE` | `CSRD-ERR-INVALID-HANDLE` | `NULL` handle, corrupted COBOL 8-byte envelope tag, or wrong handle magic type. |
| `28` | `COBOL_SERDE_ERR_STALE_HANDLE` | `CSRD-ERR-STALE-HANDLE` | Freed handle (`0xDEAD4353`), stale slot generation, or `take_raw_json` on borrowed val. |
| `29` | `COBOL_SERDE_ERR_TRUNCATION` | `CSRD-ERR-TRUNCATION` | Caller `PIC X` or `OCCURS` capacity smaller than output; exact required size in `*out_len`. |
| `30` | `COBOL_SERDE_ERR_BUFFER_TOO_SMALL` | `CSRD-ERR-BUFFER-TOO-SMALL` | Wire record buffer smaller than `record_byte_size`. |
| `31` | `COBOL_SERDE_ERR_REGISTRY_FULL` | `CSRD-ERR-REGISTRY-FULL` | All 256 slots for the handle kind are concurrently occupied in the legacy registry. |
| `32` | `COBOL_SERDE_ERR_INVALID_OPCODE` | `CSRD-ERR-INVALID-OPCODE` | Unrecognized `opcode` (`< 1` or `> 21`) in `commarea_dispatch` / `display_dispatch`. |

---

## 2. Structured Parse Diagnostics (`cobol_serde_diag_t` & `01 CSRD-ERROR`)

When `cobol_serde_json_parse`, `cobol_serde_json_parse_opts`, or `cobol_serde_json_parse_file` encounters invalid JSON (or `CSRD-JSON-PARSE` / `CSRD-JSON-PARSE-O` is called from COBOL), exact source location metadata is populated automatically:

- **`CSRD-ERR-CODE`** (`PIC S9(9) COMP-5`): Numeric `cobol_serde_error_t` value (`6` for syntax error, `10` for duplicate key, `11` for depth limit).
- **`CSRD-ERR-LINE`** (`PIC 9(9) COMP-5`): 1-based line number of the offending token.
- **`CSRD-ERR-COL`** (`PIC 9(9) COMP-5`): 1-based column number on that line.
- **`CSRD-ERR-OFFSET`** (`PIC 9(9) COMP-5`): 0-based byte offset from the start of the input buffer.
- **`CSRD-ERR-OP`** (`PIC X(32)`): Exact SDK subprogram name (e.g. `"CSRD-JSON-PARSE"`).
- **`CSRD-ERR-MSG`** (`PIC X(128)`): Human-readable description formatted via `cobol_serde_strerror`.

---

## 3. Lossless Truncation Recovery (`COBOL_SERDE_ERR_TRUNCATION`)

COBOL `PIC X(N)` and `OCCURS M TIMES` buffers have fixed capacities in `WORKING-STORAGE`, whereas JSON/SQL payloads can be arbitrarily large (`> 64` KB). Whenever an output buffer is smaller than the serialized result:

1. `cobol-serde` writes as much prefix data as fits into `out_buf` (never overflowing `buf_cap`),
2. Writes the **exact unpadded byte length (or element/row count) required** into `*out_len` (`LS-OUT-LEN` / `LS-OUT-CNT`), and
3. Returns `COBOL_SERDE_ERR_TRUNCATION` (`29` / `CSRD-ERR-TRUNCATION`).

Callers in ISO `COBOL-2002+` (`ALLOCATE` based storage) or C89 can inspect `*out_len`, allocate an exact-sized buffer, and retry; callers using `CSRD-DISP-CA` (`COBOL-60`..`COBOL-85`) can stream arbitrary-length outputs in 512-byte windows via `CSRD-OP-SLICE-READ` (`0020`) using `CSRD-CA-SLICE-OFF` up to `CSRD-CA-TOTAL-LEN`.

---

## 4. Error Preservation Across Cleanup (`cobol_serde_keep_err`)

Because `check_no_discard_void_clang.py` forbids discarding any return value (including `(void)` casts on cleanup calls like `csrd_free` or `cobol_serde_val_free`), cleanup paths always chain statuses via `cobol_serde_keep_err(primary_rc, cleanup_rc)`, guaranteeing that the root-cause `primary_rc` is never masked by a subsequent `COBOL_SERDE_OK` destructor return.

# `cobol-serde` Architecture

`cobol-serde` is designed around four strict architectural invariants:

1. **Connectionless Pure Codec Boundary**: Zero `parson` dependency and zero database-driver linkage (`libpq`, `sqlite3`, `mysqlclient`, `odbc`, `db2cli` are never linked). All JSON DOM, reflection, Copybook/`DCLGEN` wire layout, `COMP-3`/Zoned/EBCDIC transcoding, level-`88` enum mapping, and multi-dialect SQL synthesis execute purely in memory over [`../cdd-c`](../cdd-c) (`c_cdd`).
2. **Single Shared `c_cdd` ABI Across the COBOL Ecosystem**: `CMakeLists.txt` guards `../cdd-c` inclusion with `if(NOT TARGET c_cdd)` while isolating sanitizer/coverage/shared flags, enabling `cobol-serde`, `../cobol-abstract-http`, `../cobol-orm`, and `../cobol-rest-framework` to link into a single process with zero duplicate symbols.
3. **Universal 10-Standard COBOL Reach (`1960`–`2023`)**: Modern dialects (`COBOL-2002`..`COBOL-2023`, IBM Enterprise, Micro Focus) use direct `USAGE POINTER` handles, while pre-pointer dialects (`COBOL-60`..`COBOL-85`) use a 256-slot generation-counted registry over either a 1088-byte binary `COMMAREA`, an endian-independent 1152-byte pure ASCII `USAGE DISPLAY` block (`CSRD-DISP-CA`), or a `COBOL-60` `COMMON` storage `PERFORM` bridge.
4. **Zero-Panic Strong Typing**: Every C89 function returns `cobol_serde_error_t` marked `COBOL_SERDE_NO_DISCARD`, every handle is a distinct incomplete C struct stamped with a 32-bit magic constant and monotonic 32-bit generation ID, and every COBOL SDK subprogram validates 8-byte envelope tags before dereferencing pointers.

---

## 1. Four-Layer Stack

```mermaid
flowchart TD
    Callers["COBOL Callers (COBOL-60 .. COBOL-2023, IBM Enterprise, Micro Focus)"]
    L4["Layer 4: Idiomatic COBOL SDK & Era Adapters (copybooks/, cobol/free/, cobol/fixed/, cobol/era/)"]
    L3["Layer 3: Reproducible cdd-c Generated FFI Bindings (ffi/, generated/free/, generated/fixed/, src/generated/)"]
    L2["Layer 2: Strict ISO C89 Strongly-Typed Facade Modules A-M (include/, src/)"]
    L1["Layer 1: Upstream cdd-c Engine (Target: c_cdd — c_cdd/json_dom.h + c_cdd/reflect.h)"]

    Callers --> L4
    L4 --> L3
    L4 --> L2
    L3 --> L2
    L2 --> L1
```

| Layer | Directories | Responsibilities |
| :--- | :--- | :--- |
| **Layer 1: `c_cdd` Engine** | `../cdd-c/include/c_cdd/` | RFC 8259 JSON DOM, RFC 8785 JCS, NDJSON, RFC 6901 Pointer, RFC 9535 JSONPath, RFC 7396/6902 Patch, Draft 2020-12 Schema, Push parser, and struct/enum RTTI (`cdd_type_info`, `cdd_enum_info`). |
| **Layer 2: ISO C89 FFI Facade** | [`include/`](include/), [`src/`](src/) | 263 `COBOL_SERDE_NO_DISCARD` C89 functions (Modules A–M), 9 magic+generation handle types, 38-digit decimal + `COMP-3`/Zoned/`COMP` codecs, UTF-8/UTF-16/EBCDIC transcoders, Copybook/`DCLGEN` parser, connectionless SQL engine, zero-copy C89 interop, and legacy dispatchers. |
| **Layer 3: Generated Bindings** | [`ffi/`](ffi/), [`generated/`](generated/), [`src/generated/`](src/generated/) | Lossless `libclang` IR (`ffi/cobol_serde_ffi.json`) -> `cdd-c bind -l cobol --generate-tests` -> Free & Fixed-80 Copybooks, 1:1 `CALL` wrappers, Doxygen-complete C89 shims, and `BYTE-LENGTH == sizeof` ABI tests. |
| **Layer 4: COBOL SDK & Era Bridges** | [`copybooks/`](copybooks/), [`cobol/`](cobol/) | 86 public `CSRD-*` subprograms (plus 4 internal handle/error helpers) compiled in both `-free` and `-fixed`, `01 CSRD-ERROR` envelope, ISO-2002 OO classes (`CsrdJson`, `CsrdRecordCodec`, `CsrdEnumCodec`, `CsrdSqlCodec`), and `COBOL-60`..`COBOL-2023` dialect adapters. |

---

## 2. Cross-Repository Interop Contracts

### 2.1 Zero-Copy `JSON_Value *` Handoff with `../cobol-rest-framework`

When `../cobol-rest-framework` (wrapping `../c-rest-framework`) parses an incoming HTTP JSON body into a `JSON_Value *` (`c_rest_request_parse_json`), re-serializing to text just to cross into COBOL would waste CPU and allocations. Module L ([`src/cobol_serde_interop.c`](src/cobol_serde_interop.c)) eliminates all copying:

| Function | Ownership Semantics | Typical Caller |
| :--- | :--- | :--- |
| `cobol_serde_wrap_raw_json(raw_ptr, take_ownership, &val)` | Wraps live `JSON_Value *` in a `cobol_serde_val_t`. When `take_ownership == 0`, `val->is_owned = 0` (borrowed); `cobol_serde_val_free(val)` releases only the wrapper shell without freeing `raw_ptr`. When `take_ownership != 0`, `cobol_serde_val_free(val)` also frees `raw_ptr`. | Inbound REST request handler wrapping `req->json_body`. |
| `cobol_serde_borrow_raw_json(val, &raw_ptr)` | Exposes `const JSON_Value *` inside `val` without mutating ownership. | Schema/OpenAPI middleware inspecting a COBOL-built DOM tree. |
| `cobol_serde_take_raw_json(val, &raw_ptr)` | Extracts owned `JSON_Value *`, vacates any legacy slot, scrubs `val->magic = CSRD_FREED_MAGIC`, and frees the wrapper shell. Fails with `COBOL_SERDE_ERR_STALE_HANDLE` if `val` was borrowed (`is_owned == 0`). | Outbound REST response (`c_rest_response_json_obj`) taking ownership of a COBOL-built DOM tree. |
| `cobol_serde_borrow_cdd_type_info(type_hdl, &ti_ptr)` | Borrows `const struct cdd_type_info *` synthesized from a COBOL Copybook. | OpenAPI 3.2 route schema generator. |
| `cobol_serde_borrow_cdd_enum_info(enm_hdl, &ei_ptr)` | Borrows `const struct cdd_enum_info *` synthesized from COBOL level-`88` items. | Path/query parameter enum validator. |

### 2.2 Connectionless Boundary with `../cobol-orm`

`cobol-serde` never opens sockets or links database client libraries. Instead, Module K ([`src/cobol_serde_sql.c`](src/cobol_serde_sql.c)) exposes three driver-agnostic C89/COBOL bridge handles:

- **`cobol_serde_sql_params_t` (`CSRD-PARAMS-HDL`)**: Ordered typed bind-parameter vector (`NULL`, `I64`, `F64`, 38-digit `DECIMAL`, UTF-8 `STR`, `BLOB`) populated whenever `param_mode` is `QMARK` (`?`), `DOLLAR` (`$1..$N`), or `COLON` (`:1..:N`). `cobol-orm` iterates `cobol_serde_sql_params_count` + `cobol_serde_sql_params_get_*` to bind prepared statements on SQLite, PostgreSQL, MySQL, ODBC, or IBM Db2 CLI.
- **`cobol_serde_sql_row_t` (`CSRD-ROW-HDL`)**: Single driver-agnostic database row map. `cobol-orm` populates columns from a live cursor (`sql_row_set_*`) and calls `cobol_serde_sql_rec_from_row` (`CSRD-SQL-ROW-REC`) to hydrate a raw COBOL `01` record (packing `COMP-3`, Zoned Decimal, `COMP`, UTF-16, or EBCDIC and setting `DCLGEN` null indicators).
- **`cobol_serde_sql_rowset_t` (`CSRD-ROWSET-HDL`)**: Ordered collection of `sql_row_t` rows hydrated in bulk into contiguous COBOL `OCCURS` record tables (`cobol_serde_sql_rec_arr_from_rowset` / `CSRD-SQL-RST-RARR`) or single-column scalar arrays (`cobol_serde_sql_scalar_arr_from_rowset` / `CSRD-SQL-RSET-SAR`).

---

## 3. Nine Magic-Tagged + Generation-Counted Handle Types

Raw `void *` handle aliasing is forbidden across the public C89 API. Each of the 9 opaque handles is backed by a distinct struct stamped with a 32-bit C magic constant, a monotonic 32-bit generation counter (`>= 1`), a 1-based legacy slot (`0` when unbound), and an 8-byte COBOL Copybook envelope tag:

| # | C89 Handle Typedef | C89 32-Bit Magic | ASCII | COBOL Envelope Record | COBOL 8-Byte Tag | Wrapped Resource |
| :---: | :--- | :---: | :---: | :--- | :---: | :--- |
| 1 | `cobol_serde_val_t` | `0x4353564Cu` | `'CSVL'` | `01 CSRD-VAL-HDL` | `"CSRDVL01"` | `JSON_Value *` (+ `is_owned` flag) |
| 2 | `cobol_serde_obj_t` | `0x43534F42u` | `'CSOB'` | `01 CSRD-OBJ-HDL` | `"CSRDOB01"` | Borrowed `JSON_Object *` view |
| 3 | `cobol_serde_arr_t` | `0x43534152u` | `'CSAR'` | `01 CSRD-ARR-HDL` | `"CSRDAR01"` | Borrowed `JSON_Array *` view |
| 4 | `cobol_serde_push_t` | `0x43535053u` | `'CSPS'` | `01 CSRD-PUSH-HDL` | `"CSRDPS01"` | `struct cdd_json_push_parser` |
| 5 | `cobol_serde_type_t` | `0x43535459u` | `'CSTY'` | `01 CSRD-TYPE-HDL` | `"CSRDTY01"` | Copybook / `01` / `TYPEDEF` / `CLASS-ID` + `cdd_type_info` |
| 6 | `cobol_serde_enum_t` | `0x4353454Eu` | `'CSEN'` | `01 CSRD-ENUM-HDL` | `"CSRDEN01"` | `cdd_enum_info` + Level-`88` `VALUE`/`THRU` & aliases |
| 7 | `cobol_serde_sql_row_t` | `0x43535257u` | `'CSRW'` | `01 CSRD-ROW-HDL` | `"CSRDRW01"` | Driver-agnostic typed SQL column-value row |
| 8 | `cobol_serde_sql_rowset_t` | `0x43535253u` | `'CSRS'` | `01 CSRD-ROWSET-HDL` | `"CSRDRS01"` | Ordered dynamic array of `sql_row_t` rows |
| 9 | `cobol_serde_sql_params_t` | `0x4353504Du` | `'CSPM'` | `01 CSRD-PARAMS-HDL` | `"CSRDPM01"` | Ordered typed SQL bind-parameter vector |

When any handle is freed, its `magic` field is overwritten with `CSRD_FREED_MAGIC` (`0xDEAD4353u`) prior to `csrd_free`, and its COBOL `CSRD-*-PTR` is scrubbed to `NULL` (`CSRD-SCRUB-HDL`). Passing a wrong handle type returns `COBOL_SERDE_ERR_INVALID_HANDLE` (`27`); passing a freed handle or stale slot generation returns `COBOL_SERDE_ERR_STALE_HANDLE` (`28`).

---

## 4. Cross-Platform ABI Layout Table (`LP64` / `LLP64` / `ILP32`)

All 7 C89 POD structs crossing the FFI boundary use fixed-width integer typedefs (`cobol_serde_i32_t`, `u32_t`, `i64_t`, `u64_t`, `u8_t`) with explicit padding fields so their byte sizes and field offsets are **identical** across Linux/macOS 64-bit (`LP64`), Windows x64 (`LLP64`), and 32-bit x86/ARM/z/OS AMODE 31 (`ILP32`), verified in both `tests/c/test_abi_layout.c` and `generated/{free,fixed}/cobol_serde_test.cbl`:

| Structure / Record | C89 Typedef | COBOL Record | `LP64` Size | `LLP64` Size | `ILP32` Size | Alignment | Notes |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: | :--- |
| Parse Options | `cobol_serde_parse_opts_t` | `CSRD-PARSE-OPTS-REC` | `16` B | `16` B | `16` B | `4` B | `3 x i32` + `1 x u32` |
| Parse Diagnostics | `cobol_serde_diag_t` | `CSRD-DIAG-REC` | `24` B | `24` B | `24` B | `4` B | `err_code` + `line`/`col`/`offset`/`detail_len`/`reserved` |
| 128-Bit Integer | `cobol_serde_i128_t` | `CSRD-I128-REC` | `16` B | `16` B | `16` B | `8` B | `u64 low` + `i64 high` (1:1 with `cdd_int128_t`) |
| 38-Digit Decimal | `cobol_serde_decimal_t` | `CSRD-DECIMAL-REC` | `44` B | `44` B | `44` B | `1` B | `4` header bytes + `digits[38]` + `reserved[2]` |
| Wire Options | `cobol_serde_wire_opts_t` | `CSRD-WIRE-OPTS-REC` | `16` B | `16` B | `16` B | `4` B | `codepage`, `big_endian`, `round_mode`, `naming_case` |
| Type Metadata | `cobol_serde_type_info_t` | `CSRD-TYPE-INFO-REC` | `16` B | `16` B | `16` B | `4` B | `record_byte_size`, `field_count`, `occurs_max`, `flags` |
| Binary COMMAREA | `cobol_serde_commarea_t` |Generated `COBOL-SERDE-COMMAREA` | `1088` B | `1088` B | `1088` B | `8` B | `48` B (`12 x 4B`) + `8` B (`val_i64` @ off `48`) + `8` B + `512` B + `512` B |
| ASCII Display CA | `char[1152]` | `CSRD-DISP-CA` | `1152` B | `1152` B | `1152` B | `1` B | Pure `PIC X` / `PIC 9` `USAGE DISPLAY` (`128` B header + `2 x 512` B) |
| Unified Error | — | `01 CSRD-ERROR` | `188` B | `188` B | `188` B | `4` B | `8` B tag + `5 x 4` B `COMP-5` + `32` B `OP` + `128` B `MSG` |
| SDK Handle | — | `01 CSRD-*-HDL` | `24` B | `24` B | `20` B | `8`/`4` B | `8` B tag + `4` B `SLOT` + `4` B `GEN` + `USAGE POINTER` (`8` B on 64-bit, `4` B on 32-bit) |

---

## 5. Dual Transport Architecture (`USAGE POINTER` vs. `DISPLAY COMMAREA` & `COMMON`)

### 5.1 Modern Pointer Transport (`COBOL-2002`..`COBOL-2023`, IBM Enterprise, Micro Focus)
Callers `COPY "cobol_serde.cpy"` (or `cobol_serde_ibm.cpy`) and `CALL "CSRD-*"` subprograms in `cobol/{free,fixed}/cobol_serde_lib.cbl`. Each `01 CSRD-*-HDL` envelope carries both a direct `USAGE POINTER` (`CSRD-*-PTR`) and optional `(SLOT, GEN)` fields. If `PTR` is `NULL` while `SLOT > 0`, `CSRD-SYNC-PTR` transparently resolves the pointer from the 256-slot registry via `cobol_serde_handle_from_slot`, allowing seamless handoff between legacy `COBOL-85` modules and modern `COBOL-2023` modules inside the same run unit!

### 5.2 Classical `USAGE DISPLAY` Dispatcher (`COBOL-68`, `COBOL-74`, `COBOL-85`)
Dialects prior to `COBOL-2002` lack `USAGE POINTER`, `BY VALUE`, and `IS TYPEDEF`. They include [`copybooks/era/cobol_serde_display_ca.cpy`](copybooks/era/cobol_serde_display_ca.cpy) (`01 CSRD-DISP-CA`, 1152 bytes of pure ASCII `PIC X` and `PIC 9` digits with zero endianness sensitivity) and invoke:

```cobol
CALL "cobol_serde_display_dispatch" USING CSRD-DISP-CA.
```

All 9 handle kinds are tracked inside `g_slots[9][256]` ([`src/cobol_serde_legacy.c`](src/cobol_serde_legacy.c)) as `(CSRD-CA-HDL-SLOT, CSRD-CA-HDL-GEN)` integer pairs. Payloads larger than the 512-byte inline `CSRD-CA-IN-BUF` / `CSRD-CA-OUT-BUF` slices stream cleanly via `CSRD-OP-SLICE-APPEND` (`0019`) and `CSRD-OP-SLICE-READ` (`0020`).

### 5.3 Early CODASYL `COMMON` Storage Adapter (`COBOL-60`..`COBOL-65`)
April 1960 CODASYL COBOL predates `CALL ... USING` subprogram linkage, structuring programs around shared `COMMON` storage and `PERFORM <para> THRU <para-end>`. `cobol_serde_comm60_bind` registers the address of `CSRD-DISP-CA` once at startup, after which pure `COBOL-60` paragraphs populate `CSRD-CA-OPCODE` (`0001`..`0021`) and `PERFORM EXEC-BRIDGE THRU EXEC-BRIDGE-END` invoking zero-argument `cobol_serde_comm60_exec()`.

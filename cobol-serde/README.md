# `cobol-serde`

[![C89 Strict](https://img.shields.io/badge/C-ISO%20C89%20pedantic-blue)](#quality-gates--verification)
[![COBOL Standards](https://img.shields.io/badge/COBOL-60%20..%202023%20(10%2F10)-brightgreen)](#10-standard-cobol-compatibility-matrix)
[![Doc Coverage](https://img.shields.io/badge/doc%20coverage-100%25-brightgreen)](#quality-gates--verification)
[![Line Coverage](https://img.shields.io/badge/line%20coverage-100%25%20(13864%2F13864)-brightgreen)](#quality-gates--verification)
[![Branch Coverage](https://img.shields.io/badge/branch%20coverage-100%25%20(7386%2F7386)-brightgreen)](#quality-gates--verification)
[![Function Coverage](https://img.shields.io/badge/function%20coverage-100%25%20(867%2F867)-brightgreen)](#quality-gates--verification)
[![License](https://img.shields.io/badge/license-Apache--2.0%20OR%20MIT-blue)](#license)

**`cobol-serde`** is a connectionless, zero-panic, strongly-typed multi-standard COBOL serialization and deserialization FFI & SDK built over [`cdd-c`](../cdd-c) (`c_cdd`: `json_dom.h` + `reflect.h`) spanning **all 10 historical and modern COBOL standards (`COBOL-60` through `COBOL-2023`)**, plus strict **IBM Enterprise COBOL** (`-std=ibm-strict`) and **Micro Focus** (`-std=mf-strict`) profiles.

It provides unified, lossless wire codecs across **JSON**, **COBOL Copybook / `01` Record / `TYPEDEF` / `CLASS-ID` / Form-Urlencoded**, **Enum & Level-`88` Conditions**, and **Connectionless Multi-Dialect SQL**, with zero `parson` dependency and zero database-driver linkage.

---

## Table of Contents

- [Ecosystem Architecture & DAG](#ecosystem-architecture--dag)
- [Four-Pillar Capability Summary](#four-pillar-capability-summary)
- [10-Standard COBOL Compatibility Matrix](#10-standard-cobol-compatibility-matrix)
- [Quickstart](#quickstart)
- [Runnable Examples](#runnable-examples)
- [CMake Build Options](#cmake-build-options)
- [Quality Gates & Verification](#quality-gates--verification)
- [Documentation Suite](#documentation-suite)
- [License](#license)

---

## Ecosystem Architecture & DAG

`cobol-serde` wraps `../cdd-c` target `c_cdd` (`if(NOT TARGET c_cdd)` deduplicated) so it composes into a single unified CMake superbuild and in-memory ABI alongside [`../cobol-abstract-http`](../cobol-abstract-http), [`../cobol-orm`](../cobol-orm), and [`../cobol-rest-framework`](../cobol-rest-framework):

```text
                       ../cdd-c (Target: c_cdd — json_dom.h + reflect.h)
                         /                     |                      \
                        v                      v                       v
              ../cobol-serde        ../cobol-abstract-http       ../cobol-orm
              (Connectionless        (HTTP/1.1-3, OAuth2,        (Live DB Drivers,
               JSON, Record,          WS, SSE, Modalities)        Pools, TX, Migs;
               Enum & SQL Serde)                                  interops w/ serde)
                        \                      |                      /
                         \                     v                     /
                          -------> ../cobol-rest-framework <--------
                                   (Wraps ../c-rest-framework)
```

- **Zero-Copy REST Handoff (`../cobol-rest-framework`)**: Borrowed (`take_ownership = 0`) and owned (`take_ownership = 1`) `JSON_Value *` handle wrapping (`cobol_serde_wrap_raw_json`, `cobol_serde_borrow_raw_json`, `cobol_serde_take_raw_json`) exchanges parsed JSON DOM trees, `application/x-www-form-urlencoded` bodies, query/path enums, and Draft 2020-12 / OpenAPI 3.2 schemas without re-serializing strings.
- **Connectionless ORM Boundary (`../cobol-orm`)**: `cobol-serde` owns all pure data codecs, Copybook/`DCLGEN` reflection, `COMP-3`/Zoned/EBCDIC transcoding, SQL DDL/DML text generation, and driver-agnostic `cobol_serde_sql_row_t` / `sql_rowset_t` / `sql_params_t` containers, while live database connections, pools, transactions, and migrations live cleanly in `../cobol-orm`.

---

## Four-Pillar Capability Summary

1. **To/Fro JSON (Modules A–H)**:
   - Full DOM (`JSON_Value`, `JSON_Object`, `JSON_Array`), configurable comment/trailing-comma/dup-key/max-depth parser options, and 1-based line/column + 0-based byte-offset diagnostics (`CSRD-ERROR`).
   - Exact 64-bit, 128-bit (`cobol_serde_i128_t`), and lossless 38-digit fixed-point decimal (`cobol_serde_decimal_t` / `raw_num_str`) numbers with zero IEEE-754 rounding error.
   - Compact, Pretty, **RFC 8785 JCS Canonical**, and **NDJSON** (JSON Lines) serialization.
   - **RFC 6901 JSON Pointer**, **RFC 9535 JSONPath** (`get` & `query`), **RFC 7396 JSON Merge Patch**, **RFC 6902 JSON Patch** (`apply` & `diff`), **Draft 2020-12 / OpenAPI 3.2 JSON Schema** validation, and **Non-Blocking Incremental Push Streaming**.
2. **To/Fro `{Struct / Class / 01 Record / Typedef}` & JSON / Form-Urlencoded (Module J)**:
   - Runtime parser for Free and Fixed-80 COBOL `01` Copybooks, `IS TYPEDEF STRONG` types, `CLASS-ID` `OBJECT` storage, and IBM Db2 `DCLGEN` (`EXEC SQL DECLARE ...`, `49`-level `VARCHAR`, null indicator arrays), including nested groups, `REDEFINES`, `66 RENAMES`, `OCCURS`, and `OCCURS DEPENDING ON`.
   - Bidirectional serialization for **single records**, **`OCCURS` arrays of records** (JSON arrays & NDJSON), **`OCCURS` arrays of scalars**, **standalone scalars**, in-place **RFC 6902 / 7396 record patching**, and **`application/x-www-form-urlencoded`** bodies/query strings.
   - Full mainframe wire fidelity: `COMP-3` (`PACKED-DECIMAL`), Zoned Decimal (ASCII & EBCDIC overpunch/separate), `COMP` (big-endian) / `COMP-5` (native), `PIC N` (`UTF-16BE`/`UTF-16LE`), `PIC U` (strict RFC 3629 `UTF-8`), and `IBM037`/`IBM1047`/`IBM500`/`IBM1140` (Euro `U+20AC`) EBCDIC.
3. **To/Fro `{Enum / Level-88 Condition}` & `str` / `int` (Module I)**:
   - Imperative enum builders and direct Copybook level-`88` extractors (`VALUE` literals and `THRU` ranges).
   - Wire naming case styles (`camelCase`, `PascalCase`, `snake_case`, `SCREAMING_SNAKE_CASE`, `kebab-case`, `COBOL-HYPHEN-CASE`), deserialization aliases, `@cdd(other)` unknown-variant fallbacks, raw COBOL wire field inspection/hydration (`CSRD-ENUM-FLD-STR` / `CSRD-ENUM-STR-FLD`), domain validation (`CSRD-ENUM-VAL-FLD`), and enum arrays <-> JSON string arrays.
4. **Connectionless To/Fro SQL & `{Record | Record[] | Scalar[] | Scalar}` (Module K)**:
   - Supports **6 SQL dialects** (`SQLITE`, `POSTGRES`, `MYSQL`, `DB2`, `ODBC`, `ANSI_SQL`) in both **inline SQL-injection-safe literal mode** and **parameterized mode** (`?`, `$1..$N`, `:1..:N` + `cobol_serde_sql_params_t`).
   - **Scalar <-> SQL**: Escaped string/national/hex-blob/`COMP-3` literals and `sql_row_t` column extraction.
   - **Array of Scalar <-> SQL**: `WHERE col IN (...)` lists, PostgreSQL/ISO `ARRAY[...]` & `'{...}'` literals, and single-column `sql_rowset_t` hydration into `OCCURS` arrays.
   - **Single `01` Record <-> SQL**: Bidirectional `CREATE TABLE` DDL <-> Copybook/`DCLGEN`, `INSERT`, dialect-native `UPSERT` (`ON CONFLICT` / `ON DUPLICATE KEY` / Db2 `MERGE INTO`), `UPDATE`, `SELECT` projections, `INSERT ... VALUES` tuple parsing, and `sql_row_t` roundtrips.
   - **Array of `01` Records <-> SQL**: Multi-row batch `INSERT INTO ... VALUES (...), (...)`, multi-row `VALUES` dump parsing, and bulk `sql_rowset_t` <-> `OCCURS` table hydration.

---

## 10-Standard COBOL Compatibility Matrix

| Standard | Year | Format | Copybook Entry Point | Compiler Profile | Transport & Idioms | CTest Target |
| :--- | :---: | :--- | :--- | :--- | :--- | :--- |
| **COBOL-60** | 1960 | Fixed-80 | `copybooks/era/cobol60/csrd60-com.cpy` | `config/dialects/cobol60.conf` | `COMMON` storage `PERFORM` bridge (`comm60_bind`/`exec`), `REMARKS.` | `cobol_era_60` |
| **COBOL-61** | 1961 | Fixed-80 | `copybooks/era/cobol61/csrd61-com.cpy` | `config/dialects/cobol61.conf` | 1152B pure `USAGE DISPLAY` `CSRD-DISP-CA`, `REDEFINES`, `PERFORM THRU` | `cobol_era_61` |
| **COBOL-61 Extended** | 1962 | Fixed-80 | `copybooks/era/cobol61x/csrd61x-com.cpy` | `config/dialects/cobol61ext.conf` | 1152B `USAGE DISPLAY` `CSRD-DISP-CA`, `66 RENAMES ... THRU`, `COMPUTE` | `cobol_era_61x` |
| **COBOL-65** | 1965 | Fixed-80 | `copybooks/era/cobol65/csrd65-com.cpy` | `config/dialects/cobol65.conf` | 1152B `USAGE DISPLAY` `CSRD-DISP-CA`, `OCCURS INDEXED BY`, `SEARCH`/`SET` | `cobol_era_65` |
| **COBOL-68** | 1968 | Fixed-80 | `copybooks/era/cobol68/csrd68.cpy` | `config/dialects/cobol68.conf` | ANS X3.23-1968 `COPY`, `77` items, `ASCENDING KEY` + `SEARCH ALL` | `cobol_era_68` |
| **COBOL-74** | 1974 | Fixed-80 | `copybooks/era/cobol74/csrd74.cpy` | `config/dialects/cobol74.conf` | ANS X3.23-1974 `OCCURS DEPENDING ON`, `INSPECT`/`STRING`/`UNSTRING`, `COMP-3` | `cobol_era_74` |
| **COBOL-85** | 1985 | Fixed-80 | `copybooks/era/cobol85/csrd85.cpy` | `config/dialects/cobol85.conf`, `-std=cobol85` | ANS X3.23-1985 `EVALUATE`, `END-*`, ref-mod, JSONPath, Patch, Schema, SQL `rowset` | `cobol_era_85`, `cobol_ansi85_strict_syntax` |
| **COBOL-2002** | 2002 | Fixed-80 | `copybooks/era/cobol2002/csrd2002-typedefs.cpy` | `config/dialects/cobol2002.conf`, `-std=cobol2002` | `IS TYPEDEF`, `TYPE` clauses, `USAGE POINTER`, `PIC N` UTF-16BE, `FUNCTION-ID`, `CLASS-ID` | `cobol_era_2002`, `cobol_iso2002_strict_syntax` |
| **COBOL-2014** | 2014 | Free | `copybooks/era/cobol2014/csrd2014.cpy` | `config/dialects/cobol2014.conf`, `-std=cobol2014` | `FLOAT-DECIMAL-16`/`34`, `FUNCTION TRIM`, `USAGE BINARY-LONG`, dynamic arrays | `cobol_era_2014`, `cobol_iso2014_strict_syntax` |
| **COBOL-2023** | 2023 | Free | `copybooks/era/cobol2023/csrd2023.cpy` | `config/dialects/cobol2023.conf` | `PIC U` UTF-8, hybrid ISO `JSON GENERATE`/`PARSE` + `CSRD-*` Schema/JCS/SQL | `cobol_era_2023` |
| **IBM Enterprise** | — | Fixed-80 | `copybooks/fixed/cobol_serde_ibm.cpy` | `-fixed -std=ibm-strict` | `COMP-5`, `USAGE POINTER`, `cobol_serde_lib.cbl`, z/OS 8-char symbol map | `cobol_ibm_strict_syntax` |
| **Micro Focus** | — | Fixed-80 | `copybooks/fixed/cobol_serde_ibm.cpy` | `-fixed -std=mf-strict` | Strict 72-column Fixed-80 enterprise SDK & `DCLGEN` Copybooks | `cobol_mf_strict_syntax` |

---

## Quickstart

### Build & Run Tests

```sh
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build -j4
ctest --test-dir build --output-on-failure
```

Regenerate or verify zero-drift `cdd-c` FFI bindings:

```sh
./scripts/generate_bindings.sh          # Regenerate ffi/, generated/{free,fixed}/, src/generated/
./scripts/generate_bindings.sh --check  # Fail if committed FFI files drift from cdd-c
```

### Free-Format COBOL SDK Snippet

```cobol
>>SOURCE FORMAT IS FREE
IDENTIFICATION DIVISION.
PROGRAM-ID. DEMO-FREE.
DATA DIVISION.
WORKING-STORAGE SECTION.
COPY "cobol_serde.cpy".
01 WS-JSON     PIC X(64) VALUE "{""acct"":""A100"",""ccy"":""USD""}".
01 WS-JLEN     PIC 9(9) COMP-5 VALUE 64.
01 WS-TRIM     PIC S9(9) COMP-5 VALUE 1.
01 WS-OUT      PIC X(128) VALUE SPACES.
01 WS-CAP      PIC 9(9) COMP-5 VALUE 128.
01 WS-OLEN     PIC 9(9) COMP-5 VALUE 0.
PROCEDURE DIVISION.
MAIN-PARA.
    CALL "CSRD-JSON-PARSE"
        USING WS-JSON WS-JLEN WS-TRIM CSRD-VAL-HDL CSRD-ERROR
    END-CALL
    CALL "CSRD-JSON-JCS"
        USING CSRD-VAL-HDL WS-OUT WS-CAP WS-OLEN CSRD-ERROR
    END-CALL
    CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
    GOBACK.
END PROGRAM DEMO-FREE.
```

---

## Runnable Examples

All 8 runnable examples (4 Free-format + 4 strict 72-column Fixed-80) are built automatically by CMake and verified via CTest:

| Free-Format Source | Strict Fixed-80 Source | CTest Targets | Demonstrated Capabilities |
| :--- | :--- | :--- | :--- |
| [`examples/free/quickstart_json_and_enum.cbl`](examples/free/quickstart_json_and_enum.cbl) | [`examples/fixed/quickstart_json_and_enum.cbl`](examples/fixed/quickstart_json_and_enum.cbl) | `example_free_quickstart`, `example_fixed_quickstart` | JSON DOM, RFC 9535 JSONPath, RFC 6902 Patch, Draft 2020-12 Schema, Level-`88` Enum <-> `str` |
| [`examples/free/record_and_array_json_form.cbl`](examples/free/record_and_array_json_form.cbl) | [`examples/fixed/record_and_array_json_form.cbl`](examples/fixed/record_and_array_json_form.cbl) | `example_free_record_form`, `example_fixed_record_form` | Mainframe `DCLGEN` `01` record & `OCCURS` table (`COMP-3`, Zoned, `IBM037` EBCDIC) <-> JSON, NDJSON & Form |
| [`examples/free/sql_serde_all_shapes.cbl`](examples/free/sql_serde_all_shapes.cbl) | [`examples/fixed/sql_serde_all_shapes.cbl`](examples/fixed/sql_serde_all_shapes.cbl) | `example_free_sql_serde`, `example_fixed_sql_serde` | Connectionless PostgreSQL/Db2/SQLite SQL serde across Scalars, `IN`/`ARRAY[...]`, `DDL`/`INSERT`/`UPSERT`/`row_t` & batch `rowset_t` |
| [`examples/free/streaming_push_and_jcs.cbl`](examples/free/streaming_push_and_jcs.cbl) | [`examples/fixed/streaming_push_and_jcs.cbl`](examples/fixed/streaming_push_and_jcs.cbl) | `example_free_stream_jcs`, `example_fixed_stream_jcs` | Incremental chunked non-blocking JSON push parser & RFC 8785 JCS canonical output |

---

## CMake Build Options

| Option | Default | Description |
| :--- | :---: | :--- |
| `COBOL_SERDE_CDD_C_DIR` | `../cdd-c` | Path to local `cdd-c` checkout (falls back to `FetchContent` when absent) |
| `COBOL_SERDE_BUILD_TESTS` | `ON` | Build C89 unit/ABI/OOM suites and GnuCOBOL Free/Fixed/10-Era test targets |
| `COBOL_SERDE_BUILD_EXAMPLES` | `ON` | Build all 8 Free-format and Fixed-80 runnable COBOL examples |
| `COBOL_SERDE_BUILD_FREE` | `ON` | Compile Free-format COBOL SDK module (`cobol_serde_lib_free.o`) and suites |
| `COBOL_SERDE_BUILD_FIXED` | `ON` | Compile strict Fixed-80 COBOL SDK module (`cobol_serde_lib_fixed.o`) and suites |
| `COBOL_SERDE_ENABLE_COVERAGE` | `OFF` | Instrument C89 targets with `--coverage -O0 -g` for `gcovr` / `llvm-cov` |
| `COBOL_SERDE_ENABLE_ASAN` | `OFF` | Enable `-fsanitize=address,undefined` across C89 libraries and tests |
| `COBOL_SERDE_STRICT_LINT` | `ON` | Enforce `-std=c90 -pedantic -Wall -Wextra -Werror -Wconversion ...` (MSVC `/W4 /WX`) |

---

## Quality Gates & Verification

- **100.0% test coverage** (function `867/867`, line `13864/13864`, branch `7386/7386`) enforced across C89 (`src/*.c`, `src/generated/*.c` via `gcovr` + deterministic OOM fault-injection countdowns), COBOL (`csrd-inst` + `csrd-cov-check` + `scripts/check_cobol_coverage.py` across SDK, Tools, and all 10 COBOL standards), and Python (`pytest` + `coverage.py --branch --fail-under=100` across `scripts/*.py`).
- **100.0% documentation coverage** (`arg`, `function`, `class`, `file`, `module`) enforced via `Doxygen` (`WARN_AS_ERROR = YES`), `scripts/check_c_docs.py`, `scripts/check_py_docs.py`, `bin/csrd-doc-check`, and `scripts/check_cobol_docs.py`.
- **Strong Typing & Zero Panics**: Single unified `cobol_serde_error_t` <-> `01 CSRD-ERROR` enum, `COBOL_SERDE_NO_DISCARD` on 100% of C functions (`check_enum_returns_clang.py` + `check_no_discard_void_clang.py`), 9 magic+generation handle types (`bin/csrd-type-check`), and zero `STOP RUN` / `abort()` / `exit()` library panics (`bin/csrd-lint`).

Run the full verification pipeline locally via `Makefile`:

```sh
make check-all
```

---

## Documentation Suite

- [ARCHITECTURE.md](ARCHITECTURE.md) — 4-layer architecture, `cobol-orm` & `cobol-rest-framework` interop, 9 magic+gen handles, LP64/LLP64/ILP32 ABI layouts, and legacy `COMMAREA` / `COMMON` transports.
- [USAGE.md](USAGE.md) — End-to-end recipes for Free-format, Fixed-80, IBM Enterprise, and `COBOL-60`..`COBOL-2023` across all 4 serde pillars.
- [docs/API_REFERENCE.md](docs/API_REFERENCE.md) — Complete C89 Modules A–M & COBOL `CSRD-*` SDK reference, including the `<= 8`-character z/OS external symbol alias table for all 86 public SDK subprograms.
- [docs/DIALECTS.md](docs/DIALECTS.md) — Idioms, compiler `.conf` profiles, restrictions, and transport mechanics for `COBOL-60` through `COBOL-2023`, IBM Enterprise, and Micro Focus.
- [docs/SQL_AND_RECORD_SERDE.md](docs/SQL_AND_RECORD_SERDE.md) — Copybook/`TYPEDEF`/`CLASS-ID`/`DCLGEN` reflection, `COMP-3`/Zoned/EBCDIC/UTF-16/UTF-8 wire codecs, Record/Array/Form serde, and 6-dialect connectionless SQL serde.
- [docs/ENUM_AND_88_SERDE.md](docs/ENUM_AND_88_SERDE.md) — Imperative & Copybook level-`88` `VALUE`/`THRU` descriptors, wire case styles, aliases, `@cdd(other)` fallbacks, and enum arrays.
- [docs/ERRORS.md](docs/ERRORS.md) — Complete catalog of all 33 `cobol_serde_error_t` / `01 CSRD-ERROR` codes, line/column/offset diagnostics, and truncation recovery.
- [docs/MEMORY.md](docs/MEMORY.md) — Handle ownership, borrowed vs owned `JSON_Value *` rules, zero-scrubbing, 256-slot generation registry, and deterministic OOM fault-injection testing.

---

## License

Licensed under either of:

- Apache License, Version 2.0 ([LICENSE-APACHE](LICENSE-APACHE) or <http://www.apache.org/licenses/LICENSE-2.0>)
- MIT license ([LICENSE-MIT](LICENSE-MIT) or <http://opensource.org/licenses/MIT>)

at your option.

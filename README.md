# `cobol-ecosystem`

[![COBOL Standards](https://img.shields.io/badge/COBOL-60%20..%202023%20(10%2F10)-blue)](#10-standard-cobol-compatibility-matrix)
[![Enterprise Profiles](https://img.shields.io/badge/Enterprise-IBM--strict%20%7C%20MF--strict-informational)](#10-standard-cobol-compatibility-matrix)
[![C89 & COBOL-85 Core](https://img.shields.io/badge/Core-ISO%20C89%20%2B%20ANSI%20COBOL--85-blue)](ARCHITECTURE.md)
[![Doc Coverage](https://img.shields.io/badge/doc%20coverage-100%25-brightgreen)](#quality-gates--verification)
[![Test Coverage](https://img.shields.io/badge/test%20coverage-100%25%20(fn%2C%20line%2C%20branch)-brightgreen)](#quality-gates--verification)
[![License](https://img.shields.io/badge/license-Apache--2.0%20OR%20MIT-blue)](#license)
[![CI & Release](https://github.com/SamuelMarks/cobol-ecosystem/actions/workflows/ci.yml/badge.svg)](https://github.com/SamuelMarks/cobol-ecosystem/actions/workflows/ci.yml)

**`cobol-ecosystem`** is a unified monorepo of four production-grade, zero-panic, strongly-typed COBOL SDKs, code generators, and ISO C89 FFI bridges that bring **JSON/OpenAPI schema code generation**, **lossless multi-format serialization**, **HTTP/1.1–3, OAuth 2.0, WebSockets, SSE & async concurrency**, and **multi-driver relational ORM persistence** to **every standardized generation of COBOL (`COBOL-60` through `COBOL-2023`)**—plus strict **IBM Enterprise COBOL** (`-std=ibm-strict`) and **Micro Focus COBOL** (`-std=mf-strict`).

---

## Table of Contents

- [Ecosystem Projects at a Glance](#ecosystem-projects-at-a-glance)
- [High-Level Architecture](#high-level-architecture)
- [Key Capabilities by Subproject](#key-capabilities-by-subproject)
  - [1. `cdd-cobol` — Pure ANSI COBOL-85 Schema Codegen & Surgical Sync](#1-cdd-cobol--pure-ansi-cobol-85-schema-codegen--surgical-sync)
  - [2. `cobol-serde` — Connectionless 4-Pillar Serialization & Reflection](#2-cobol-serde--connectionless-4-pillar-serialization--reflection)
  - [3. `cobol-abstract-http` — Multi-Protocol Networking & Concurrency](#3-cobol-abstract-http--multi-protocol-networking--concurrency)
  - [4. `cobol-orm` — Multi-Driver Relational ORM & Copybook CRUD](#4-cobol-orm--multi-driver-relational-orm--copybook-crud)
- [10-Standard COBOL Compatibility Matrix](#10-standard-cobol-compatibility-matrix)
- [Quickstart](#quickstart)
- [Runnable Examples Catalog](#runnable-examples-catalog)
- [Quality Gates & Verification](#quality-gates--verification)
- [Repository Layout](#repository-layout)
- [Documentation Index](#documentation-index)
- [License](#license)

---

## Ecosystem Projects at a Glance

| Subproject | Purpose | Core Stack | Upstream C Engine | Build & Artifacts |
| :--- | :--- | :--- | :--- | :--- |
| **[`cdd-cobol/`](cdd-cobol/)** | Bidirectional JSON / Draft 2020-12 Schema <-> COBOL UDT generation, native COBOL `to_json`/`from_json` emission, and trivia-preserving surgical CST sync (`emit`, `parse`, `serde`, `sync`) | Pure ANSI COBOL-85 | None (100% standalone COBOL) | `Makefile` -> `build/libcddcobol.a`, `bin/cdd-cobol` |
| **[`cobol-serde/`](cobol-serde/)** | Connectionless JSON DOM/JCS/NDJSON/JSONPath/Patch/Schema/Push, Copybook/`01`-Record/Form serde, Level-`88` Enum codecs, and 6-dialect connectionless SQL serde | ISO C89 + Dual Free/Fixed COBOL + 10-Era adapters | [`cdd-c`](https://github.com/SamuelMarks/cdd-c) (`c_cdd`) | CMake + `Makefile` -> `libcobol_serde`, `libcobol_serde_ffi`, `CSRD-*` (86 subprograms) |
| **[`cobol-abstract-http/`](cobol-abstract-http/)** | HTTP/1.1–3 REST client, Multipart, Cookie Jars, Basic/Bearer/OAuth 2.0, RFC 6455 WebSockets, W3C SSE, Multi/Futures, EventLoop, ThreadPool, Coroutines, Actors & Process IPC | ISO C89 + Dual-format COBOL-85 core + 10-Era facades | [`c-abstract-http`](https://github.com/SamuelMarks/c-abstract-http) (+ `cdd-c`) | CMake + `Makefile` -> `libcobol_abstract_http`, `CAH*` SDK & `bin/cah-*` tools |
| **[`cobol-orm/`](cobol-orm/)** | Live relational ORM (SQLite, `memory://`, PostgreSQL, MySQL, Generic ODBC 3.52, IBM Db2 CLI), pools, transactions/savepoints, LRU statements, 5-dialect SQL AST, Copybook CRUD & migrations | ISO C89 + Dual Free/Fixed COBOL + 10-Era adapters | [`c-orm`](https://github.com/SamuelMarks/c-orm) (+ `cdd-c`) | CMake -> `libcobol_orm`, `libcobol_orm_ffi`, `CORM-*` (21 wrappers + 87 raw APIs), `pkg-config` |

---

## High-Level Architecture

Each subproject maintains strict boundary discipline: **`cdd-cobol`** runs purely in ANSI COBOL-85 with zero C dependencies; **`cobol-serde`** handles all pure, connectionless wire formats over a deduplicated `c_cdd` ABI (`if(NOT TARGET c_cdd)`); **`cobol-abstract-http`** owns network transports and concurrency modalities; and **`cobol-orm`** owns live database connections, pools, transactions, and migrations.

```mermaid
flowchart TB
    CDD["cdd-cobol\n(Pure ANSI COBOL-85)\nJSON Schema <-> COBOL UDTs &\nTrivia-Preserving Surgical Sync"]

    subgraph FFI_STACK["ISO C89 FFI + 10-Standard COBOL SDKs (COBOL-60 .. COBOL-2023)"]
        SERDE["cobol-serde\nConnectionless JSON, Record,\nLevel-88 Enum & 6-Dialect SQL"]
        HTTP["cobol-abstract-http\nHTTP/1.1-3, OAuth 2.0, WS, SSE,\nEventLoop, Threads, Coros, Actors, IPC"]
        ORM["cobol-orm\nSQLite, Postgres, MySQL, ODBC, Db2,\nPools, TX, AST, Copybook CRUD & Migs"]
    end

    APP["COBOL Services, Mainframe Batch & cobol-rest-framework\n(Free-Format | Strict Fixed-80 IBM/MF | Historical COMMAREA)"]

    CDD -. "Emits & syncs .cpy / .cbl UDTs" .-> APP
    SERDE -. "Zero-copy JSON_Value* &\nDriver-agnostic SQL containers" .-> ORM
    SERDE --> APP
    HTTP --> APP
    ORM --> APP
```

See [ARCHITECTURE.md](ARCHITECTURE.md) for deep technical blueprints, 11 Mermaid diagrams, binary ABI tables (`LP64`/`LLP64`/`ILP32`), handle lifecycle state machines, and self-hosted quality-gate internals.

---

## Key Capabilities by Subproject

### 1. `cdd-cobol` — Pure ANSI COBOL-85 Schema Codegen & Surgical Sync
- **Four Orthogonal Operations (CLI & SDK)**:
  - `emit` (`CDDEMIT`): JSON Schema (Draft 2020-12 / OpenAPI 3.x) or raw sample JSON -> 100% doc-covered COBOL `01` records, COBOL-2002+ `IS TYPEDEF STRONG`, or `CLASS-ID` classes across all 10 dialects.
  - `parse` (`CDDPARS`): COBOL copybook or source -> Draft 2020-12 JSON Schema (with optional `x-cobol` metadata) or sample JSON.
  - `serde` (`CDDSERD`): Generate dialect-idiomatic pure-COBOL `to_json` / `from_json` routines (`PERFORM` sections, `CALL` subprograms, `FUNCTION-ID` UDFs, OO `METHOD-ID`, or COBOL-2023 `JSON GENERATE`/`JSON PARSE`).
  - `sync` (`CDDSYN`): Lossless Red/Green CST surgical synchronization updating fields and serde routines while preserving **100% of comments, `REMARKS.`/`NOTE`, columns 1–6 sequence numbers, columns 73–80 identification areas, blank lines, and LF/CRLF endings** (with `* @json-name` and `* @cdd-keep` annotations).
- **Zero External Runtime Dependencies**: Builds solely with `cobc` into `build/libcddcobol.a` and `bin/cdd-cobol`, plus self-hosted quality tools (`cdd-doc-check`, `cdd-type-check`, `cdd-inst`, `cdd-cov-check`).

### 2. `cobol-serde` — Connectionless 4-Pillar Serialization & Reflection
- **Pillar 1 — JSON (Modules A–H)**: Full DOM, configurable parser diagnostics (1-based line/column + 0-based byte offset), 64-bit / 128-bit / lossless 38-digit fixed-point decimals, Compact / Pretty / **RFC 8785 JCS Canonical** / **NDJSON**, **RFC 6901 JSON Pointer**, **RFC 9535 JSONPath**, **RFC 7396 Merge Patch**, **RFC 6902 JSON Patch** (`apply` & `diff`), **Draft 2020-12 / OpenAPI 3.2 Schema** validation, and **Non-Blocking Push Streaming**.
- **Pillar 2 — Record, Array & Form Serde (Module J)**: Runtime reflection over Free/Fixed-80 `01` Copybooks, `IS TYPEDEF STRONG`, `CLASS-ID`, and IBM Db2 `DCLGEN` (`REDEFINES`, `66 RENAMES`, `OCCURS`, `OCCURS DEPENDING ON`, `49`-level `VARCHAR`, null indicators). Bidirectional serialization for single records, `OCCURS` tables, scalar arrays, standalone scalars, in-place record patching, and `application/x-www-form-urlencoded`. Full mainframe wire fidelity: `COMP-3`, Zoned Decimal, `COMP`/`COMP-5`, `PIC N` (`UTF-16BE`/`LE`), `PIC U` (`UTF-8`), and `IBM037`/`IBM1047`/`IBM500`/`IBM1140` (Euro) EBCDIC.
- **Pillar 3 — Enum & Level-`88` Codecs (Module I)**: Imperative builders and Copybook level-`88` (`VALUE` & `THRU`) extractors supporting 6 wire case styles, aliases, `@cdd(other)` unknown-variant fallbacks, wire-field validation/hydration, and enum arrays.
- **Pillar 4 — Connectionless Multi-Dialect SQL (Module K)**: 6 SQL dialects (`SQLITE`, `POSTGRES`, `MYSQL`, `DB2`, `ODBC`, `ANSI_SQL`) in SQL-injection-safe literal or parameterized (`?`, `$1..$N`, `:1..:N`) modes across all 4 shapes (Scalar, Scalar[], Record, Record[]) plus driver-agnostic `sql_row_t` / `sql_rowset_t` / `sql_params_t` handoff containers and zero-copy `JSON_Value *` interop with `cobol-rest-framework`.

### 3. `cobol-abstract-http` — Multi-Protocol Networking & Concurrency
- **HTTP/1.1, HTTP/2 & HTTP/3 REST Client**: Full verb set (`GET`..`TRACE`), custom headers, RFC 6265 cookie jars, direct save-to-file, streaming upload/download/progress hooks (`PROGRAM-POINTER`, dynamic subprogram name, or pull-queue), and cooperative cancellation tokens.
- **Pluggable Transports & TLS**: `NSURLSession`/CFNetwork, `libcurl`, `WinHTTP`, `WinINet`, zero-dependency Raw BSD/Winsock sockets (`CAHRAWS`), `libuv`, `libevent`, `libsoup-3.0`, `libfetch`, and QUIC/HTTP/3 (`picoquic`, `msh3`, `xquic`, `lsquic`, `nghttp3`) over `OpenSSL`, `mbedTLS`, `CommonCrypto`, or `Schannel`.
- **Multipart, Auth & Full OAuth 2.0 Suite**: Binary-safe `multipart/form-data`, Basic & Bearer headers, PKCE (RFC 7636), Authorization Code + live localhost redirect listener, Client Credentials, Refresh Token, Password, Device Flow (RFC 8628), Token Exchange (RFC 8693), Introspection (RFC 7662), Revocation (RFC 7009), and JWT Bearer (RFC 7523).
- **WebSockets, SSE & Six Concurrency Modalities**: RFC 6455 WebSockets and W3C Server-Sent Events (`Last-Event-ID` resume) in both pull-queue and async event-loop modes; multi-request `HttpFuture` batching (`CAHMULT`), `ModalityEventLoop` (`kqueue`/`epoll`/`select`), `ThreadPool` + `Mutex`/`Cond`/`TLS`, stackful `Coroutine`, `MessageBus` + `Actor`, child `Process` + binary `IPC` pipes, and `c-multiplatform` (`CMP`) adapters.

### 4. `cobol-orm` — Multi-Driver Relational ORM & Copybook CRUD
- **Multi-Driver Relational Core**: Linked SQLite + `memory://`, dynamic PostgreSQL & MySQL, Generic ODBC 3.52, and IBM Db2 CLI (`SQLSTATE`, isolation levels `UR`/`CS`/`RS`/`RR`, `SET CURRENT SCHEMA`).
- **Copybook-Driven `01`-Record CRUD**: Parses `.cpy` and IBM Db2 `DCLGEN`, emits dialect-specific `CREATE TABLE` DDL, enforces level-`88` (`VALUE` & `THRU`) domain rules prior to SQL execution, and executes `INSERT`, `UPDATE`, `FIND`, `FIND_ALL` (hydrating contiguous `OCCURS` tables), and `DELETE` directly on raw COBOL Working-Storage records.
- **Enterprise Persistence & Financial Precision**: Thread-safe connection pooling with wait/exhaustion telemetry, nested savepoints, LRU prepared-statement cache with direct lossless `COMP-3` bind/read, dynamic schema-less Abstract Result Sets, arena-backed 5-dialect SQL AST builder (including Db2 `WITH UR/CS/RS/RR`), versioned `-- UP` / `-- DOWN` SQL migrations with dry-run mode, 38-digit decimal math (all 4 rounding modes), EBCDIC (`IBM037`/`1047`/`500`/`1140`), and UTF-16 `GRAPHIC`/`NATIONAL`.

---

## 10-Standard COBOL Compatibility Matrix

Every subproject is continuously compiled and executed across **all 10 historical and modern COBOL standards (`1960`–`2023`)**, plus strict IBM Enterprise and Micro Focus fixed-80 enterprise verification:

| Standard | Year | Era | Source Format | Idioms & Transport Across `cobol-ecosystem` |
| :--- | :---: | :---: | :--- | :--- |
| **COBOL-60** | 1960 | I | Fixed-72 | Sequence cols 1–6, `REMARKS.`, `NOTE`, `PICTURE IS`, `EXAMINE`, `COMMON` storage `PERFORM` (`CAH60-COMM-AREA`, `CSRD-DISP-CA` + `comm60_bind`/`exec`, `CORM-DISP-COMMAREA`) |
| **COBOL-61** | 1961 | I | Fixed-72 | `*` col 7 comments, `REDEFINES`, fixed `OCCURS` header tables, `USAGE DISPLAY` COMMAREA |
| **COBOL-61 Ext** | 1962 | I | Fixed-72 | `66 ... RENAMES ... THRU ...`, `COMPUTE`, level-`88` status predicates |
| **COBOL-65** | 1965 | I | Fixed-72 | `OCCURS ... INDEXED BY`, `SET`, serial `SEARCH` tables -> HTTP headers & batch SQL `IN`/`INSERT` |
| **COBOL-68** | 1968 | II | Fixed-72 | ANSI X3.23-1968 `COPY`, `77` items, `CALL ... USING`, `SEARCH ALL`, endian-independent `USAGE DISPLAY` COMMAREA & 24 B tagged handles |
| **COBOL-74** | 1974 | II | Fixed-72 | ANSI X3.23-1974 `OCCURS DEPENDING ON`, `INSPECT`/`STRING`/`UNSTRING`, dynamic `CALL WS-SUBPROG`, pull-queue streaming |
| **COBOL-85** | 1985 | III | Fixed/Free | ANSI X3.23-1985 `END-IF`/`END-EVALUATE`/`END-CALL`, `BY REFERENCE`/`BY CONTENT`, ref-mod, `EXTERNAL` (universal core baseline for `cdd-cobol` & `cobol-abstract-http`) |
| **COBOL-2002** | 2002 | IV | Fixed or Free | `IS TYPEDEF STRONG`, `USAGE POINTER`, `PROGRAM-POINTER`, `CLASS-ID`/`METHOD-ID` OO facades, `FUNCTION-ID` UDFs, `PIC N` UTF-16 |
| **COBOL-2014** | 2014 | IV | Free | IEEE-754 `FLOAT-SHORT`/`FLOAT-LONG`, `FLOAT-DECIMAL-16`/`34`, `OCCURS DYNAMIC`, `FUNCTION TRIM`, direct C89 FFI |
| **COBOL-2023** | 2023 | IV | Free | Native `PIC U` UTF-8 validation, `JSON GENERATE`/`JSON PARSE` hybrid workflows, async `HttpFuture`, full SDKs |
| **IBM Enterprise** | — | Ent | Fixed-80 | `cobol_orm_ibm.cpy` / `cobol_serde_ibm.cpy` (`COMP-5`, `COMP-2`, `USAGE POINTER`), 8-char z/OS external aliases, verified under `-fixed -std=ibm-strict -Wall -Wextra -Werror` |
| **Micro Focus** | — | Ent | Fixed-80 | Strict 72-column Fixed-80 enterprise SDKs & `DCLGEN` Copybooks, verified under `-fixed -std=mf-strict -Wall -Wextra -Werror` |

---

## Quickstart

### Prerequisites
- **GnuCOBOL** (`cobc >= 3.1/3.2` and `libcob`) — required for all four subprojects
- **ISO C89 compiler** (`clang`, `gcc`, or MSVC) & **CMake >= 3.15** — required for `cobol-serde`, `cobol-abstract-http`, and `cobol-orm`
- **Python 3.9+** (`libclang`, `pytest`, `coverage`, `ruff`, `mypy`), **Doxygen**, **`cppcheck`**, **`gcovr`/`lcov`**, **`clang-format`**, **`shellcheck`**, and **`pre-commit`** — for full lint, doc, and 100% coverage verification
- **Upstream C89 engines**:
  - `cdd-cobol` requires **no** external C repositories.
  - `cobol-serde` (`cdd-c`) and `cobol-orm` (`c-orm`) automatically use local checkouts if passed via `-DCOBOL_SERDE_CDD_C_DIR=...` / `-DCOBOL_ORM_C_ORM_DIR=...`, or fall back automatically to CMake `FetchContent`.
  - `cobol-abstract-http` consumes a local `c-abstract-http` checkout via `-DC_ABSTRACT_HTTP_SOURCE_DIR=/path/to/c-abstract-http`.

### Build & Verify Each Subproject

```sh
# 1. cdd-cobol (100% standalone pure ANSI COBOL-85 SDK + CLI)
(cd cdd-cobol && make all && make test)

# 2. cobol-serde (connectionless JSON, Record, Enum & SQL serde)
cmake -S cobol-serde -B cobol-serde/build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build cobol-serde/build -j4
ctest --test-dir cobol-serde/build --output-on-failure

# 3. cobol-orm (multi-driver relational ORM & Copybook CRUD)
cmake -S cobol-orm -B cobol-orm/build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build cobol-orm/build -j4
ctest --test-dir cobol-orm/build --output-on-failure

# 4. cobol-abstract-http (HTTP/1.1-3, OAuth2, WS, SSE & concurrency modalities)
cmake -S cobol-abstract-http -B cobol-abstract-http/build \
  -DC_ABSTRACT_HTTP_SOURCE_DIR=/path/to/c-abstract-http \
  -DCOBOL_ABSTRACT_HTTP_BUILD_TESTING=ON
cmake --build cobol-abstract-http/build -j4
ctest --test-dir cobol-abstract-http/build --output-on-failure -j4
```

### Quick CLI Tour (`cdd-cobol`)

```sh
# Generate a COBOL-85 01 record from JSON Schema
./cdd-cobol/bin/cdd-cobol emit -i schema.json -o customer.cpy -d cobol85 --udt-kind record

# Extract Draft 2020-12 JSON Schema back from an existing Copybook
./cdd-cobol/bin/cdd-cobol parse -i customer.cpy -o schema.json --json-mode schema --pretty

# Generate dialect-idiomatic pure-COBOL to_json / from_json subprogram
./cdd-cobol/bin/cdd-cobol serde -i schema.json -o customer_serde.cbl -d cobol85 --serde-kind subprogram

# Surgically sync an existing COBOL file to an updated schema without losing comments or seq numbers
./cdd-cobol/bin/cdd-cobol sync -c customer.cbl -j updated.schema.json --in-place
```

See [USAGE.md](USAGE.md) for complete build/link flags, multi-project integration recipes, Fixed-80 IBM Enterprise workflows, historical `COBOL-60`..`COBOL-85` `COMMAREA` protocols, and troubleshooting.

---

## Runnable Examples Catalog

Both `cobol-serde` and `cobol-orm` ship complete, CTest-verified runnable examples in **both Free-Format and Strict 72-Column Fixed-80** (many verified under `-std=ibm-strict`):

### `cobol-serde` Examples (8 Targets)
- **Quickstart JSON & Level-88 Enum**: [`examples/free/quickstart_json_and_enum.cbl`](cobol-serde/examples/free/quickstart_json_and_enum.cbl) | [`examples/fixed/quickstart_json_and_enum.cbl`](cobol-serde/examples/fixed/quickstart_json_and_enum.cbl)
- **Mainframe `DCLGEN` Record & `OCCURS` Array <-> JSON/NDJSON/Form**: [`examples/free/record_and_array_json_form.cbl`](cobol-serde/examples/free/record_and_array_json_form.cbl) | [`examples/fixed/record_and_array_json_form.cbl`](cobol-serde/examples/fixed/record_and_array_json_form.cbl)
- **Connectionless Multi-Dialect SQL (All 4 Shapes)**: [`examples/free/sql_serde_all_shapes.cbl`](cobol-serde/examples/free/sql_serde_all_shapes.cbl) | [`examples/fixed/sql_serde_all_shapes.cbl`](cobol-serde/examples/fixed/sql_serde_all_shapes.cbl)
- **Incremental Push Streaming & RFC 8785 JCS**: [`examples/free/streaming_push_and_jcs.cbl`](cobol-serde/examples/free/streaming_push_and_jcs.cbl) | [`examples/fixed/streaming_push_and_jcs.cbl`](cobol-serde/examples/fixed/streaming_push_and_jcs.cbl)

### `cobol-orm` Examples (17 Targets)
- **Quickstart Copybook CRUD**: [`examples/free/quickstart_crud.cbl`](cobol-orm/examples/free/quickstart_crud.cbl) | [`examples/fixed/quickstart_crud.cbl`](cobol-orm/examples/fixed/quickstart_crud.cbl)
- **Banking Ledger (Savepoints, 38-Digit Decimal, EBCDIC)**: [`examples/free/banking_ledger.cbl`](cobol-orm/examples/free/banking_ledger.cbl) | [`examples/fixed/banking_ledger.cbl`](cobol-orm/examples/fixed/banking_ledger.cbl)
- **Fluent SQL AST Builder (Db2 `WITH UR`)**: [`examples/free/query_builder_demo.cbl`](cobol-orm/examples/free/query_builder_demo.cbl) | [`examples/fixed/query_builder_demo.cbl`](cobol-orm/examples/fixed/query_builder_demo.cbl)
- **Connection Pool & Versioned `UP`/`DOWN` Migrations**: [`examples/free/migrations_and_pool.cbl`](cobol-orm/examples/free/migrations_and_pool.cbl) | [`examples/fixed/migrations_and_pool.cbl`](cobol-orm/examples/fixed/migrations_and_pool.cbl)
- **LRU Prepared Statements & Direct `COMP-3` Bind/Read**: [`examples/free/prepared_statements.cbl`](cobol-orm/examples/free/prepared_statements.cbl) | [`examples/fixed/prepared_statements.cbl`](cobol-orm/examples/fixed/prepared_statements.cbl)
- **Live AST Execution & Dynamic Abstract Result Sets**: [`examples/free/abstract_result_set.cbl`](cobol-orm/examples/free/abstract_result_set.cbl) | [`examples/fixed/abstract_result_set.cbl`](cobol-orm/examples/fixed/abstract_result_set.cbl)
- **IBM Db2 `DCLGEN`, Level-`88` `THRU` Validation & `OCCURS` `find_all`**: [`examples/free/copybook_batch_validation.cbl`](cobol-orm/examples/free/copybook_batch_validation.cbl) | [`examples/fixed/copybook_batch_validation.cbl`](cobol-orm/examples/fixed/copybook_batch_validation.cbl)
- **Mainframe Codecs (Zoned, `COMP`, `IBM1047`, UTF-16 `GRAPHIC`) & Binary COMMAREA**: [`examples/free/mainframe_codecs_and_commarea.cbl`](cobol-orm/examples/free/mainframe_codecs_and_commarea.cbl) | [`examples/fixed/mainframe_codecs_and_commarea.cbl`](cobol-orm/examples/fixed/mainframe_codecs_and_commarea.cbl)
- **Historical `COBOL-60`..`COBOL-85` Pure `USAGE DISPLAY` COMMAREA Payroll Batch**: [`examples/fixed/legacy_commarea_payroll.cbl`](cobol-orm/examples/fixed/legacy_commarea_payroll.cbl)

---

## Quality Gates & Verification

All four subprojects enforce **zero-compromise quality standards** across C89, COBOL, and Python:

| Subproject | Doc Coverage | Test Coverage (Fn / Line / Branch) | Static Typing, Lint & Drift Gates | Verification Command |
| :--- | :---: | :--- | :--- | :--- |
| **`cdd-cobol`** | **100.00%** (`cdd-doc-check`) | **100.00%** COBOL (`cdd-inst` + `cdd-cov-check` + `lcov`) | `cdd-type-check`, `cobc -Wall -Wextra -Werror -Wstrict-typing -Wtruncate -Wcall-params`, `shellcheck`, format-check | `(cd cdd-cobol && make check-all)` |
| **`cobol-serde`** | **100.00%** (`Doxygen`, `check_c_docs.py`, `check_py_docs.py`, `csrd-doc-check`, `check_cobol_docs.py`) | **100.00%** (fn `866/866`, line `13842/13842`, branch `7378/7378` across C89, COBOL & Python + OOM fault injection) | `-std=c90 -pedantic -Werror`, `cppcheck`, `libclang` `NO_DISCARD`/enum-return checks, `csrd-type-check`, `csrd-lint`, `ruff`, `mypy`, `generate_bindings.sh --check` | `(cd cobol-serde && make check-all)` |
| **`cobol-abstract-http`** | **100.00%** (`Doxygen`, `check-c-docs.py`, `cah-doc-check`) | **100.00%** unified C89 + COBOL fn, line & branch across 23 C89/ABI/COBOL/10-dialect suites | `cah-type-check`, `cah-lint`, `libclang` enum-return checks, `shellcheck`, `make regen-ffi-check` | `(cd cobol-abstract-http && make check-all)` |
| **`cobol-orm`** | **100.00%** (`Doxygen WARN_AS_ERROR=YES` incl. `src/generated/`, `check_cobol_docs.py`) | **100.00%** C89 (fn `150/150`, line `2330/2330`, branch `1039/1039`) + **100.00%** COBOL (fn `42/42`, line `114/114`, branch `12/12`), 34 CTest suites + ASan/UBSan + OOM | `-std=c90 -pedantic -Werror`, `cppcheck`, `libclang` enum-return & no-discard checks, `free_to_fixed80.py --verify`, `generate_bindings.sh --check` | `(cd cobol-orm && pre-commit run --all-files)` |

---

## Repository Layout

```text
cobol-ecosystem/
├── README.md                  # Ecosystem overview, compatibility matrix & quickstart (this file)
├── ARCHITECTURE.md            # Unified architecture, 11 Mermaid diagrams, ABI & safety contracts
├── USAGE.md                   # Complete build, link, dialect & multi-project usage handbook
├── cdd-cobol/                 # Pure ANSI COBOL-85 Schema/JSON <-> COBOL UDT, Serde & CST Sync
├── cobol-serde/               # Connectionless JSON, Record/Form, Level-88 Enum & SQL Serde SDK
├── cobol-abstract-http/       # Multi-protocol HTTP/1.1-3, OAuth 2.0, WS, SSE & Concurrency SDK
└── cobol-orm/                 # Multi-driver Relational ORM, Pools, TX, AST & Copybook CRUD SDK
```

---

## Documentation Index

### Monorepo Root Guides
- [ARCHITECTURE.md](ARCHITECTURE.md) — Ecosystem DAG, 11 Mermaid diagrams, subproject internals, `cdd-c` vs. `cdd-cobol` codegen, cross-project interop, multi-era transports, handle lifecycles, and self-hosted quality gates.
- [USAGE.md](USAGE.md) — End-to-end build, dependency setup, linking, CLI flags, all 4 subproject API guides, multi-project integration recipes, IBM-strict Fixed-80, historical `COBOL-60`..`85` `COMMAREA`, and troubleshooting.

### Subproject Documentation
- **`cdd-cobol`**:
  - [`cdd-cobol/README.md`](cdd-cobol/README.md) — Dialects, CLI/SDK quickstart, Makefile targets, pre-commit hooks, and quality gates.
- **`cobol-serde`**:
  - [`cobol-serde/README.md`](cobol-serde/README.md) | [`ARCHITECTURE.md`](cobol-serde/ARCHITECTURE.md) | [`USAGE.md`](cobol-serde/USAGE.md)
  - [`docs/API_REFERENCE.md`](cobol-serde/docs/API_REFERENCE.md) | [`docs/DIALECTS.md`](cobol-serde/docs/DIALECTS.md) | [`docs/SQL_AND_RECORD_SERDE.md`](cobol-serde/docs/SQL_AND_RECORD_SERDE.md) | [`docs/ENUM_AND_88_SERDE.md`](cobol-serde/docs/ENUM_AND_88_SERDE.md) | [`docs/ERRORS.md`](cobol-serde/docs/ERRORS.md) | [`docs/MEMORY.md`](cobol-serde/docs/MEMORY.md)
- **`cobol-abstract-http`**:
  - [`cobol-abstract-http/README.md`](cobol-abstract-http/README.md) | [`ARCHITECTURE.md`](cobol-abstract-http/ARCHITECTURE.md) | [`USAGE.md`](cobol-abstract-http/USAGE.md) | [`DIALECTS.md`](cobol-abstract-http/DIALECTS.md)
- **`cobol-orm`**:
  - [`cobol-orm/README.md`](cobol-orm/README.md) | [`ARCHITECTURE.md`](cobol-orm/ARCHITECTURE.md) | [`USAGE.md`](cobol-orm/USAGE.md)
  - [`docs/API_REFERENCE.md`](cobol-orm/docs/API_REFERENCE.md) | [`docs/COBOL_COPYBOOK_CRUD.md`](cobol-orm/docs/COBOL_COPYBOOK_CRUD.md) | [`docs/FIXED_80_ENTERPRISE.md`](cobol-orm/docs/FIXED_80_ENTERPRISE.md) | [`docs/ERRORS.md`](cobol-orm/docs/ERRORS.md) | [`docs/MEMORY.md`](cobol-orm/docs/MEMORY.md)

---

## License

All four subprojects in `cobol-ecosystem` are dual-licensed under either of:

- **Apache License, Version 2.0** ([`LICENSE-APACHE`](cdd-cobol/LICENSE-APACHE) or <https://www.apache.org/licenses/Apache-2.0>)
- **MIT License** ([`LICENSE-MIT`](cdd-cobol/LICENSE-MIT) or <https://opensource.org/licenses/MIT>)

at your option.

### Contribution

Unless you explicitly state otherwise, any contribution intentionally submitted for inclusion in this work, as defined in the Apache-2.0 license, shall be dual-licensed as above, without any additional terms or conditions.

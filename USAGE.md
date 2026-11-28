# `cobol-ecosystem` Usage Handbook

This handbook is the complete practical reference for setting up, building, linking, running, composing, and verifying all four subprojects in **`cobol-ecosystem`**—across **Free-Format modern COBOL (`COBOL-2014` / `COBOL-2023`)**, **Strict Fixed 80-Column Enterprise COBOL (`IBM Enterprise`, `Micro Focus`, `COBOL-2002`)**, and **Historical COBOL (`COBOL-60` through `COBOL-85`)**.

For architectural deep-dives and Mermaid diagrams, see [ARCHITECTURE.md](ARCHITECTURE.md). For an executive overview, see [README.md](README.md).

---

## Table of Contents

1. [Prerequisites & Toolchain Setup](#1-prerequisites--toolchain-setup)
2. [Monorepo Dependency Resolution (Upstream C Engines & `cdd-c`)](#2-monorepo-dependency-resolution-upstream-c-engines--cdd-c)
3. [Building, Configuring, Testing & Installing Each Subproject](#3-building-configuring-testing--installing-each-subproject)
   - [3.1 `cdd-cobol`](#31-cdd-cobol)
   - [3.2 `cobol-serde`](#32-cobol-serde)
   - [3.3 `cobol-abstract-http`](#33-cobol-abstract-http)
   - [3.4 `cobol-orm`](#34-cobol-orm)
4. [Linking COBOL Programs & Superbuild Composition](#4-linking-cobol-programs--superbuild-composition)
5. [Using `cdd-cobol`: CLI & Pure ANSI COBOL-85 SDK](#5-using-cdd-cobol-cli--pure-ansi-cobol-85-sdk)
6. [Using `cobol-serde`: 4-Pillar Serialization Recipes](#6-using-cobol-serde-4-pillar-serialization-recipes)
7. [Using `cobol-abstract-http`: HTTP, Auth, Streaming & Modalities](#7-using-cobol-abstract-http-http-auth-streaming--modalities)
8. [Using `cobol-orm`: Relational Persistence & Mainframe Codecs](#8-using-cobol-orm-relational-persistence--mainframe-codecs)
9. [End-to-End Multi-Project & Multi-Era Recipes](#9-end-to-end-multi-project--multi-era-recipes)
   - [9.1 Full-Stack COBOL-2023 Pipeline (`cdd-cobol` + `http` + `serde` + `orm`)](#91-full-stack-cobol-2023-pipeline-cdd-cobol--http--serde--orm)
   - [9.2 Strict Fixed-80 IBM Enterprise (`-std=ibm-strict`) & Micro Focus (`-std=mf-strict`)](#92-strict-fixed-80-ibm-enterprise--stdibm-strict--micro-focus--stdmf-strict)
   - [9.3 Historical `COBOL-60`..`COBOL-85` `COMMAREA` & `COMMON` Protocols](#93-historical-cobol-60cobol-85-commarea--common-protocols)
   - [9.4 C89 Host & `cobol-rest-framework` Zero-Copy Interop](#94-c89-host--cobol-rest-framework-zero-copy-interop)
10. [Quality Gates, FFI Drift Checks & Pre-Commit Matrix](#10-quality-gates-ffi-drift-checks--pre-commit-matrix)
11. [Troubleshooting](#11-troubleshooting)

---

## 1. Prerequisites & Toolchain Setup

### Required & Optional Tools

| Tool | Minimum Version | Needed By | Purpose |
| :--- | :--- | :--- | :--- |
| **GnuCOBOL (`cobc`, `cob-config`, `libcob`)** | `3.1+` (`3.2+` recommended) | All 4 subprojects | Compiles COBOL libraries, CLI tools, 10-dialect suites & examples |
| **ISO C89 Compiler (`clang`, `gcc`, or MSVC)** | C90/C89 pedantic | `cobol-serde`, `cobol-abstract-http`, `cobol-orm` | Compiles C89 FFI facades & generated ABI shims |
| **CMake** | `3.15+` | `cobol-serde`, `cobol-abstract-http`, `cobol-orm` | Multi-target C89 + GnuCOBOL build & CTest orchestration |
| **GNU Make** | `3.81+` | `cdd-cobol`, `cobol-serde`, `cobol-abstract-http` | Build & quality-gate convenience drivers |
| **Python 3** + `libclang`, `pytest`, `coverage`, `ruff`, `mypy`, `pre-commit` | `3.9+` | Quality gates & FFI binding scripts | IR extraction, fixed-80 conversion, lint, doc & coverage checks |
| **Doxygen**, **`cppcheck`**, **`clang-format`**, **`gcovr`**, **`lcov`**, **`shellcheck`** | Current | Full `make check-all` & CI gates | 100% doc coverage, static analysis, C/COBOL branch coverage |

### Platform Quick Install

```sh
# macOS (Homebrew)
brew install gnucobol cmake llvm doxygen cppcheck clang-format gcovr lcov shellcheck python3 pre-commit

# Ubuntu / Debian
sudo apt-get update && sudo apt-get install -y \
  gnucobol4 libcob4-dev build-essential cmake doxygen cppcheck \
  clang-format libclang-dev gcovr lcov shellcheck python3 python3-pip

# Python verification dependencies (all platforms)
python3 -m pip install libclang pytest coverage ruff mypy pre-commit
```

---

## 2. Monorepo Dependency Resolution (Upstream C Engines & `cdd-c`)

Because `cobol-ecosystem` consolidates four repositories into subdirectories under one root, relative `../` paths inside individual subprojects resolve to `cobol-ecosystem/<sibling>` by default. Use the table below to point CMake and binding-regeneration scripts to your local C engine checkouts (or rely on automatic `FetchContent` where supported):

| Subproject | Upstream C Dependency | Default Resolution | Monorepo Override Variable | Automatic `FetchContent` Fallback? |
| :--- | :--- | :--- | :--- | :---: |
| **`cdd-cobol`** | None | 100% standalone | Not needed | N/A |
| **`cobol-serde`** | `cdd-c` (`c_cdd`) | `../cdd-c` | `-DCOBOL_SERDE_CDD_C_DIR=/path/to/cdd-c` | Yes (`SamuelMarks/cdd-c.git`) |
| **`cobol-orm`** | `c-orm` | `../c-orm` | `-DCOBOL_ORM_C_ORM_DIR=/path/to/c-orm` | Yes (`SamuelMarks/c-orm.git`) |
| **`cobol-abstract-http`** | `c-abstract-http` | `../c-abstract-http` | `-DC_ABSTRACT_HTTP_SOURCE_DIR=/path/to/c-abstract-http` | No (requires local checkout) |

### Binding Regeneration (`cdd-c` CLI Binary Overrides)

When regenerating or drift-checking Layer-1/Layer-3 FFI bindings (`generate_bindings.sh` / `regen-ffi.sh`), point each subproject to your compiled `cdd-c` binary if it is not on `PATH`:

```sh
export CDD_C_BIN=/path/to/cdd-c/bin/cdd-c                # cobol-abstract-http
export COBOL_ORM_CDD_C_BIN=/path/to/cdd-c/bin/cdd-c      # cobol-orm
export COBOL_SERDE_CDD_C_BIN=/path/to/cdd-c/bin/cdd-c    # cobol-serde
```

---

## 3. Building, Configuring, Testing & Installing Each Subproject

### 3.1 `cdd-cobol`

```sh
cd cdd-cobol

make all          # Build self-hosted quality tools, build/libcddcobol.a, and bin/cdd-cobol
make test         # Run unit, 10-dialect golden/exec, surgical sync, and CLI E2E suites
make lint         # Run git policy, format-check, ShellCheck, 100% doc-check, and type-check
make coverage     # Enforce 100.00% COBOL function, line, and branch coverage (CDDINST + lcov)
make fmt          # Auto-format COBOL, Shell, Python, JSON, Makefile, YAML, and Markdown
make check-all    # Execute the complete policy, doc, type, build, test, and coverage pipeline
```

### 3.2 `cobol-serde`

```sh
cd cobol-serde

# Standard build (Free + Fixed-80 SDKs, 8 examples, 10-era suites, C89 + Python tests)
cmake -S . -B build \
  -DCOBOL_SERDE_CDD_C_DIR=/path/to/cdd-c \
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build -j4
ctest --test-dir build --output-on-failure
python3 -m pytest -q tests/python

# ASan + UBSan verification build
cmake -S . -B build-asan -DCOBOL_SERDE_ENABLE_ASAN=ON
cmake --build build-asan -j4
ctest --test-dir build-asan --output-on-failure

# Full Makefile verification pipeline (FFI drift, fmt, lint, doc, type, test, 100% coverage, shields)
make check-all
```

#### Key `cobol-serde` CMake Options
- `COBOL_SERDE_CDD_C_DIR` (default `../cdd-c`): Local `cdd-c` path (falls back to `FetchContent`).
- `COBOL_SERDE_BUILD_TESTS` / `COBOL_SERDE_BUILD_EXAMPLES` (default `ON` at top-level): Build C89/COBOL tests and 8 examples.
- `COBOL_SERDE_BUILD_FREE` / `COBOL_SERDE_BUILD_FIXED` (default `ON`): Build Free-format and strict Fixed-80 SDK modules.
- `COBOL_SERDE_ENABLE_COVERAGE` / `COBOL_SERDE_ENABLE_ASAN` (default `OFF`): Coverage or ASan+UBSan instrumentation.
- `COBOL_SERDE_STRICT_LINT` (default `ON`): Enforces `-std=c90 -pedantic -Wall -Wextra -Werror -Wshadow -Wconversion` (MSVC `/W4 /WX`).

### 3.3 `cobol-abstract-http`

```sh
cd cobol-abstract-http

# Standard build using platform-optimal transport (NSURLSession on macOS, libcurl on Linux, WinHTTP on Windows)
cmake -S . -B build \
  -DC_ABSTRACT_HTTP_SOURCE_DIR=/path/to/c-abstract-http \
  -DCOBOL_ABSTRACT_HTTP_BUILD_TESTING=ON
cmake --build build -j4
ctest --test-dir build --output-on-failure -j4

# Example: Build with zero-dependency Raw Sockets + OpenSSL
cmake -S . -B build-raw \
  -DC_ABSTRACT_HTTP_SOURCE_DIR=/path/to/c-abstract-http \
  -DC_ABSTRACT_HTTP_USE_RAW_SOCKETS=ON \
  -DC_ABSTRACT_HTTP_USE_OPENSSL=ON
cmake --build build-raw -j4

# Build standalone COBOL verifier tools into bin/ (cah-doc-check, cah-type-check, cah-lint, cah-inst, cah-cov-check)
make build-tools
```

#### Forwarded Transport & Crypto CMake Options (`cobol-abstract-http`)
| Option | Backend |
| :--- | :--- |
| `-DC_ABSTRACT_HTTP_USE_RAW_SOCKETS=ON` | Zero-dependency BSD/Winsock HTTP/1.1 |
| `-DC_ABSTRACT_HTTP_USE_APPLE=ON` | Apple `NSURLSession` / `CFNetwork` + `Security.framework` |
| `-DC_ABSTRACT_HTTP_USE_WINHTTP=ON` / `_WININET=ON` | Windows `WinHTTP` or `WinINet` |
| `-DC_ABSTRACT_HTTP_USE_LIBUV=ON` / `_LIBEVENT=ON` | Async `libuv` or `libevent` HTTP |
| `-DC_ABSTRACT_HTTP_USE_LIBSOUP3=ON` / `_LIBFETCH=ON` | GNOME `libsoup-3.0` or BSD `libfetch` |
| `-DC_ABSTRACT_HTTP_USE_PICOQUIC=ON` (or `_MSH3`, `_XQUIC`, `_LSQUIC`, `_NGHTTP3`) | QUIC / HTTP/3 |
| `-DC_ABSTRACT_HTTP_USE_OPENSSL=ON` (or `_MBEDTLS`, `_COMMONCRYPTO`) | TLS & cryptographic provider |

### 3.4 `cobol-orm`

```sh
cd cobol-orm

# Standard build & all 34 CTest verification suites
cmake -S . -B build \
  -DCOBOL_ORM_C_ORM_DIR=/path/to/c-orm \
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure

# Shared library build
cmake -S . -B build-shared -DBUILD_SHARED_LIBS=ON
cmake --build build-shared --parallel 4
ctest --test-dir build-shared --output-on-failure

# ASan + UBSan build
cmake -S . -B build-asan -DCOBOL_ORM_ENABLE_ASAN=ON
cmake --build build-asan --parallel 4 --target test_cobol_orm_c
ctest --test-dir build-asan -R c89_unit_and_oom_suite --output-on-failure

# Install libraries, headers, Copybooks, CMake config & pkg-config metadata
cmake --install build --prefix /usr/local
```

#### Key `cobol-orm` CMake & Database Driver Options
- `C_ORM_SQLITE` (`LINKED` default | `DYNAMIC` | `OFF`)
- `C_ORM_POSTGRESQL` / `C_ORM_MYSQL` (`DYNAMIC` default | `LINKED` | `OFF`)
- `C_ORM_ENABLE_ODBC` / `C_ORM_ENABLE_DB2` (`ON` default)
- `COBOL_ORM_BUILD_FREE` / `COBOL_ORM_BUILD_FIXED` / `COBOL_ORM_BUILD_TESTS` / `COBOL_ORM_BUILD_EXAMPLES` (`ON` default)
- Consuming installed `cobol-orm` from downstream CMake or `pkg-config`:
  ```cmake
  find_package(cobol-orm CONFIG REQUIRED)
  target_link_libraries(my_app PRIVATE cobol_orm::cobol_orm_c)
  ```
  ```sh
  cc $(pkg-config --cflags cobol-orm) my_bridge.c $(pkg-config --libs cobol-orm) -o my_bridge
  ```

---

## 4. Linking COBOL Programs & Superbuild Composition

### Linking a Single Ecosystem Library

#### Free-Format (`cobc -free`) — macOS
```sh
# cobol-serde
cobc -x -static -free -Wall -Wextra -Werror -Wcall-params \
  -I cobol-serde/copybooks/free \
  my_app.cbl \
  cobol-serde/build/cobol_modules/cobol_serde_lib_free.o \
  cobol-serde/build/src/libcobol_serde_ffi.dylib \
  -Wl,-rpath,@loader_path/cobol-serde/build/src \
  -o my_app

# cobol-orm
cobc -x -free -Wall -Wextra -Werror \
  -I cobol-orm/copybooks/free \
  my_app.cbl \
  cobol-orm/build/cobol_modules/cobol_orm_lib_free.o \
  cobol-orm/build/libcobol_orm_ffi.dylib \
  -Q -Wl,-rpath,cobol-orm/build \
  -o my_app
```

#### Free-Format (`cobc -free`) — Linux ELF
On Linux ELF linkers with `--as-needed` enabled by default, pass `-Q -Wl,--no-as-needed` so dynamic COBOL `CALL` targets remain linked:
```sh
cobc -x -static -free -Wall -Wextra -Werror -Wcall-params \
  -I cobol-serde/copybooks/free \
  -I cobol-orm/copybooks/free \
  my_app.cbl \
  cobol-serde/build/cobol_modules/cobol_serde_lib_free.o \
  cobol-orm/build/cobol_modules/cobol_orm_lib_free.o \
  -Q -Wl,--no-as-needed \
  -Q cobol-serde/build/src/libcobol_serde_ffi.so \
  -Q cobol-orm/build/libcobol_orm_ffi.so \
  -Q -Wl,-rpath,'$ORIGIN/cobol-serde/build/src:$ORIGIN/cobol-orm/build' \
  -o my_app
```

#### Strict Fixed-80 / IBM Enterprise (`-fixed -std=ibm-strict`)
```sh
cobc -x -fixed -std=ibm-strict -Wall -Wextra -Werror -Wcolumn-overflow \
  -I cobol-orm/copybooks/fixed \
  -I cobol-serde/copybooks/fixed \
  my_enterprise_app.cbl \
  cobol-orm/build/cobol_modules/cobol_orm_lib_fixed.o \
  cobol-serde/build/cobol_modules/cobol_serde_lib_fixed.o \
  cobol-orm/build/libcobol_orm_ffi.dylib \
  cobol-serde/build/src/libcobol_serde_ffi.dylib \
  -Q -Wl,-rpath,cobol-orm/build \
  -Q -Wl,-rpath,cobol-serde/build/src \
  -o my_enterprise_app
```

#### Dynamic Runtime Preload (`COB_PRE_LOAD`)
When compiling COBOL binaries without link-time shared library paths (or when invoking raw `CALL "cobol_orm_*"` / `CALL "cobol_serde_*"` dynamically), preload multiple FFI libraries via `COB_PRE_LOAD` (colon-separated on POSIX, semicolon-separated on Windows):

```sh
COB_PRE_LOAD="cobol-serde/build/src/libcobol_serde_ffi.dylib:cobol-orm/build/libcobol_orm_ffi.dylib:cobol-abstract-http/build/lib/libcobol_abstract_http.dylib" \
  ./my_app
```

#### Pure ANSI COBOL-85 Static Linking (`cdd-cobol`)
```sh
cobc -x --fixed -std=cobol85 -Wall -Wextra -Werror \
  -I cdd-cobol/include -I cdd-cobol/src/include \
  my_codegen_driver.cbl cdd-cobol/build/libcddcobol.a \
  -o my_codegen_driver
```

#### Unified CMake Superbuild Composition
Because `cobol-serde/CMakeLists.txt` guards `c_cdd` with `if(NOT TARGET c_cdd)`, a downstream CMake project can include multiple ecosystem subprojects cleanly in a single build graph:

```cmake
add_subdirectory(cobol-serde)
add_subdirectory(cobol-abstract-http)
add_subdirectory(cobol-orm)
```

---

## 5. Using `cdd-cobol`: CLI & Pure ANSI COBOL-85 SDK

### 5.1 Complete CLI Subcommand & Flag Reference

`cdd-cobol/bin/cdd-cobol` supports four subcommands (`emit`, `parse`, `serde`, `sync`) plus `-h`/`--help` and `-V`/`--version`. Use `-` for `stdin` or `stdout`.

| Flag | Applicable Subcommands | Values / Behavior |
| :--- | :--- | :--- |
| `-i`, `--input <path>` | `emit`, `parse`, `serde` | Input file path or `-` for `stdin` (default `-`) |
| `-o`, `--output <path>` | `emit`, `parse`, `serde`, `sync` | Output file path or `-` for `stdout` (conflicts with `--in-place`) |
| `-c`, `--cobol <path>` | `sync` | Existing COBOL source or Copybook to update (required by `sync`) |
| `-j`, `--json <path>` | `sync` | Target JSON Schema or sample JSON file (required by `sync`) |
| `--in-place` | `sync` | Atomically overwrite `--cobol` file via `.cdd.tmp` rename |
| `-d`, `--dialect <name>` | All | `cobol60`, `cobol61`, `cobol61ext`, `cobol65`, `cobol68`, `cobol74`, `cobol85` (default), `cobol2002`, `cobol2014`, `cobol2023` |
| `--udt-kind <kind>` | `emit`, `sync` | `record` (default, `01` group), `typedef` (`IS TYPEDEF STRONG`, 2002+), `class` (`CLASS-ID`, 2002+) |
| `--serde-kind <kind>` | `serde` | `auto` (default), `section`, `subprogram`, `function` (2002+), `method` (2002+) |
| `--format <fmt>` | All | `auto` (default), `fixed` (72-col), `free` (2002+) |
| `--json-mode <mode>` | `emit`, `parse`, `serde` | `auto` (default), `schema` (Draft 2020-12), `sample` (sample JSON payload) |
| `--name`, `--udt <ID>` | All | Explicit root UDT name or target UDT selector when multiple UDTs exist |
| `--case <style>` | `parse`, `serde` | `camel` (default), `snake`, `kebab`, `preserve` |
| `--pretty` / `--compact` | `parse` | Pretty-printed (default) or compact JSON output (mutually exclusive) |
| `--sync-serde` / `--no-sync-serde` | `sync` | Force or disable synchronizing matching `<UDT>-TO-JSON` / `<UDT>-FROM-JSON` routines |
| `--pure-cobol` | `serde` | Emit pure-COBOL JSON loops on `cobol2023` instead of `JSON GENERATE`/`PARSE` |
| `--vendor-json` | `serde` | Emit vendor `JSON GENERATE`/`PARSE` verbs on `cobol2014` |
| `--x-cobol` | `parse` | Emit `x-cobol` extension metadata (exact `PIC`, `USAGE`, level) in JSON Schema |
| `--cobol60-verbose-size` | `emit` | Emit authentic CODASYL `COBOL-60` `SIZE`/`CLASS` syntax |

### 5.2 Common CLI Workflows

```sh
# 1. Emit a COBOL-2002 strong typedef in free format from OpenAPI / JSON Schema
./cdd-cobol/bin/cdd-cobol emit \
  -i order.schema.json -o order.cpy \
  -d cobol2002 --format free --udt-kind typedef --name ORDER-RECORD

# 2. Extract Draft 2020-12 JSON Schema with x-cobol fidelity metadata from legacy COBOL-74
./cdd-cobol/bin/cdd-cobol parse \
  -i legacy_order.cpy -o order.schema.json \
  -d cobol74 --json-mode schema --case snake --x-cobol --pretty

# 3. Generate a standalone COBOL-85 to_json / from_json subprogram
./cdd-cobol/bin/cdd-cobol serde \
  -i order.schema.json -o ORDERJSON.cbl \
  -d cobol85 --serde-kind subprogram

# 4. Surgically patch an existing mainframe program in-place (preserving 100% of comments & seq nums)
./cdd-cobol/bin/cdd-cobol sync \
  -c LEDGER.cbl -j ledger_v2.schema.json \
  --udt LEDGER-REC --sync-serde --in-place
```

### 5.3 Pure COBOL-85 SDK Calls (`include/cdd-cobol.cpy`)

```cobol
       WORKING-STORAGE SECTION.
       COPY "cdd-cobol.cpy".
       01  WS-JSON-IN.
           05  WS-JI-TAG   PIC X(8) VALUE "CDDBUF01".
           05  WS-JI-LEN   PIC 9(8) COMP VALUE 0.
           05  WS-JI-CAP   PIC 9(8) COMP VALUE 1048576.
           05  WS-JI-NL    PIC 9(2) COMP VALUE 1.
           05  WS-JI-DATA  PIC X(1048576) VALUE SPACES.
       01  WS-OUT-BUF.
           05  WS-OB-TAG   PIC X(8) VALUE "CDDBUF01".
           05  WS-OB-LEN   PIC 9(8) COMP VALUE 0.
           05  WS-OB-CAP   PIC 9(8) COMP VALUE 1048576.
           05  WS-OB-NL    PIC 9(2) COMP VALUE 1.
           05  WS-OB-DATA  PIC X(1048576) VALUE SPACES.
       PROCEDURE DIVISION.
           SET CDD-OPT-DIAL-85 TO TRUE
           SET CDD-OPT-UDT-RECORD TO TRUE
           CALL "CDDEMIT" USING CDD-SDK-OPTS WS-JSON-IN WS-OUT-BUF
               CDD-ERROR
           END-CALL
           IF NOT CDD-OK
               DISPLAY CDD-ERR-SUBPROG " (" CDD-ERR-CODE "): "
                   CDD-ERR-MESSAGE
               END-DISPLAY
           END-IF.
```

All four SDK entry points follow the same magic-tagged envelope convention:
- `CALL "CDDEMIT" USING CDD-SDK-OPTS IN-BUF OUT-BUF CDD-ERROR`
- `CALL "CDDPARS" USING CDD-SDK-OPTS IN-BUF OUT-BUF CDD-ERROR`
- `CALL "CDDSERD" USING CDD-SDK-OPTS IN-BUF OUT-BUF CDD-ERROR`
- `CALL "CDDSYN" USING CDD-SDK-OPTS COB-BUF JSON-BUF OUT-BUF CDD-ERROR`

---

## 6. Using `cobol-serde`: 4-Pillar Serialization Recipes

Include `COPY "cobol_serde.cpy".` (Free-Format) or `COPY "cobol_serde_ibm.cpy".` (Strict Fixed-80 / IBM Enterprise) and check `CSRD-OK` after every call.

### 6.1 Pillar 1 — JSON DOM, JSONPath, Schema Validation, Patch, JCS & Push Streaming

```cobol
*> Parse JSON, query with RFC 9535 JSONPath, validate Draft 2020-12 Schema, emit RFC 8785 JCS
CALL "CSRD-JSON-PARSE"
    USING WS-DOC WS-DOC-LEN WS-TRIM CSRD-VAL-HDL CSRD-ERROR
END-CALL
CALL "CSRD-SCHEMA-VAL"
    USING CSRD-VAL-HDL WS-SCHEMA-HDL CSRD-ERROR
END-CALL
CALL "CSRD-PATH-GET"
    USING CSRD-VAL-HDL WS-PATH WS-PATH-LEN WS-CHILD-HDL CSRD-ERROR
END-CALL
CALL "CSRD-JSON-JCS"
    USING CSRD-VAL-HDL WS-OUT WS-CAP WS-OLEN CSRD-ERROR
END-CALL
CALL "CSRD-VAL-FREE" USING WS-CHILD-HDL CSRD-ERROR END-CALL
CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
```

For non-blocking chunked HTTP/MQ streams, use the push parser:
`CSRD-PUSH-NEW` -> repeat `CSRD-PUSH-FEED` -> `CSRD-PUSH-FINISH` -> `CSRD-PUSH-FREE`.

### 6.2 Pillar 2 — Copybook / `DCLGEN` `01` Record & `OCCURS` Array <-> JSON, NDJSON & Form

```cobol
*> Configure EBCDIC / UTF-8 codepage, wire casing, and lossless decimal rounding
SET CSRD-CP-IBM037 TO TRUE        *> or CSRD-CP-UTF8 / CSRD-CP-IBM1047 / CSRD-CP-IBM1140 / CSRD-CP-UTF16BE
SET CSRD-CASE-SNAKE TO TRUE       *> or CSRD-CASE-CAMEL / CSRD-CASE-PRESERVE
SET CSRD-ROUND-EXACT TO TRUE      *> fail with CSRD-ERR-DECIMAL-INEXACT on fractional loss

*> Parse Copybook or Db2 DCLGEN once into CSRD-TYPE-HDL
CALL "CSRD-TYPE-PARSE"
    USING WS-CPY-SRC WS-CPY-LEN WS-FMT-FREE CSRD-WIRE-OPTS
          CSRD-TYPE-HDL CSRD-ERROR
END-CALL

*> Single 01 record <-> JSON, application/x-www-form-urlencoded, and in-place RFC 7396 Merge Patch
CALL "CSRD-REC-TO-JSON" USING CSRD-TYPE-HDL WS-REC WS-REC-LEN CSRD-WIRE-OPTS WS-MODE WS-OUT WS-CAP WS-OLEN CSRD-ERROR END-CALL
CALL "CSRD-REC-FR-JSON" USING CSRD-TYPE-HDL WS-JSON WS-JLEN CSRD-WIRE-OPTS WS-REC WS-REC-LEN CSRD-ERROR END-CALL
CALL "CSRD-REC-TO-FORM" USING CSRD-TYPE-HDL WS-REC WS-REC-LEN CSRD-WIRE-OPTS WS-OUT WS-CAP WS-OLEN CSRD-ERROR END-CALL
CALL "CSRD-REC-FR-FORM" USING CSRD-TYPE-HDL WS-FORM WS-FLEN CSRD-WIRE-OPTS WS-REC WS-REC-LEN CSRD-ERROR END-CALL
CALL "CSRD-REC-PATCH"   USING CSRD-TYPE-HDL WS-PATCH WS-PLEN CSRD-WIRE-OPTS WS-REC WS-REC-LEN CSRD-ERROR END-CALL

*> Contiguous OCCURS record arrays <-> JSON arrays and NDJSON
CALL "CSRD-RARR-TO-JSON" USING CSRD-TYPE-HDL WS-TABLE WS-CNT WS-STRIDE CSRD-WIRE-OPTS WS-MODE WS-OUT WS-CAP WS-OLEN CSRD-ERROR END-CALL
CALL "CSRD-RARR-TO-NDJ"  USING CSRD-TYPE-HDL WS-TABLE WS-CNT WS-STRIDE CSRD-WIRE-OPTS WS-OUT WS-CAP WS-OLEN CSRD-ERROR END-CALL
```

### 6.3 Pillar 3 — Level-`88` & Imperative Enum Codecs

```cobol
*> Extract level-88 VALUE / THRU conditions directly from a Copybook field
CALL "CSRD-ENUM-FR-CPY"
    USING WS-CPY WS-CPY-LEN WS-FIELD-NAME WS-FLEN
          WS-FMT-FREE WS-CASE-SNAKE CSRD-ENUM-HDL CSRD-ERROR
END-CALL
*> Raw COBOL wire byte ('S') -> JSON wire string ("shipped") and back
CALL "CSRD-ENUM-FLD-STR" USING CSRD-ENUM-HDL WS-ORD-ST WS-ONE CSRD-WIRE-OPTS WS-WIRE-STR WS-CAP WS-OLEN CSRD-ERROR END-CALL
CALL "CSRD-ENUM-STR-FLD" USING CSRD-ENUM-HDL WS-WIRE-STR WS-OLEN CSRD-WIRE-OPTS WS-ORD-ST WS-ONE CSRD-ERROR END-CALL
CALL "CSRD-ENUM-VAL-FLD" USING CSRD-ENUM-HDL WS-ORD-ST WS-ONE CSRD-WIRE-OPTS CSRD-ERROR END-CALL
```

### 6.4 Pillar 4 — Connectionless Multi-Dialect SQL Serde (`SQLITE`, `POSTGRES`, `MYSQL`, `DB2`, `ODBC`, `ANSI_SQL`)

| Data Shape | Serialize to SQL / Container | Deserialize from SQL / Container |
| :--- | :--- | :--- |
| **1. Scalar** | `CSRD-SQL-SCAL-LIT` | `CSRD-SQL-LIT-SCAL`, `CSRD-SQL-ROW-SCAL` |
| **2. Scalar Array (`OCCURS`)** | `CSRD-SQL-SARR-IN` (`IN (...)` + `CSRD-PARAMS-HDL`), `CSRD-SQL-SARR-PGA` (`ARRAY[...]`) | `CSRD-SQL-PGA-SARR`, `CSRD-SQL-RSET-SAR` |
| **3. Single `01` Record** | `CSRD-SQL-TO-DDL`, `CSRD-SQL-REC-INS`, `CSRD-SQL-REC-UPS`, `CSRD-SQL-REC-UPD`, `CSRD-SQL-REC-SEL`, `CSRD-SQL-REC-ROW` | `CSRD-SQL-DDL-CPY`, `CSRD-SQL-ROW-REC`, `CSRD-SQL-INS-REC` |
| **4. Record Array (`OCCURS`)** | `CSRD-SQL-RARR-INS` (batch `INSERT`), `CSRD-SQL-RARR-RST` (`sql_rowset_t`) | `CSRD-SQL-RST-RARR`, `CSRD-SQL-VALS-RAR` |

See [`cobol-serde/USAGE.md`](cobol-serde/USAGE.md) and [`cobol-serde/docs/API_REFERENCE.md`](cobol-serde/docs/API_REFERENCE.md) for the full 86-subprogram API and 8-character z/OS external alias table.

---

## 7. Using `cobol-abstract-http`: HTTP, Auth, Streaming & Modalities

Include `COPY "cobol-abstract-http.cpy".` (which provides all 22 generation-counted handles, `CAH-BUF-DESC`, and `01 CAH-ERROR`).

### 7.1 Synchronous / Raw-Socket REST, Cookies & Save-to-File

```cobol
       CALL "CAHINIT"  USING CAH-ERROR END-CALL
       CALL "CAHCFGC"  USING CAH-CONFIG-HDL CAH-ERROR END-CALL
       CALL "CAHJARC"  USING CAH-JAR-HDL CAH-ERROR END-CALL
       CALL "CAHCLIC"  USING CAH-CONFIG-HDL CAH-CLIENT-HDL CAH-ERROR END-CALL
       CALL "CAHREQC"  USING CAH-REQ-HDL CAH-ERROR END-CALL

       *> Method: 0=GET, 1=POST, 2=PUT, 3=DELETE, 4=PATCH, 5=HEAD, 6=OPTIONS, 7=TRACE
       CALL "CAHREQM"  USING CAH-REQ-HDL BY CONTENT 1 CAH-ERROR END-CALL
       MOVE 0 TO CAH-BUF-LEN
       MOVE 128 TO CAH-BUF-CAP
       CALL "CAHREQU"  USING CAH-REQ-HDL CAH-BUF-DESC WS-URL CAH-ERROR END-CALL
       CALL "CAHAUBEA" USING CAH-REQ-HDL WS-TOK-DESC WS-BEARER-TOK CAH-ERROR END-CALL
       CALL "CAHREQB"  USING CAH-REQ-HDL WS-BODY-DESC WS-JSON-BODY CAH-ERROR END-CALL

       *> Use CAHSEND for configured backend, or CAHRAWS for direct raw BSD/Winsock sockets
       CALL "CAHSEND"  USING CAH-CLIENT-HDL CAH-REQ-HDL CAH-RES-HDL CAH-ERROR END-CALL
       CALL "CAHRESS"  USING CAH-RES-HDL WS-HTTP-STATUS CAH-ERROR END-CALL
       CALL "CAHRESB"  USING CAH-RES-HDL WS-OUT-DESC WS-RESP-BODY CAH-ERROR END-CALL

       *> Deterministic handle teardown (scrubs generation counters)
       CALL "CAHRESD"  USING CAH-RES-HDL CAH-ERROR END-CALL
       CALL "CAHREQD"  USING CAH-REQ-HDL CAH-ERROR END-CALL
       CALL "CAHCLID"  USING CAH-CLIENT-HDL CAH-ERROR END-CALL
       CALL "CAHJARD"  USING CAH-JAR-HDL CAH-ERROR END-CALL
       CALL "CAHCFGD"  USING CAH-CONFIG-HDL CAH-ERROR END-CALL
       CALL "CAHCLEAN" USING CAH-ERROR END-CALL
```

### 7.2 Multipart, OAuth 2.0, WebSockets, SSE & Concurrency Modalities

- **Streaming Hooks & Cooperative Cancel**: Attach `PROGRAM-POINTER` (`CAHREQS`) or subprogram name (`CAHREQN`) for `1=on_chunk`, `2=read_chunk`, `3=on_progress`, and wire a shared cancel flag via `CAHREQT`.
- **Multipart Upload**: `CAHPRTA` (add binary/text part) -> `CAHPRTH` (optional per-part header) -> `CAHPRTF` (flatten MIME boundary onto `CAH-REQ-HDL`).
- **Auth & OAuth 2.0**: `CAHAUBAS` (Basic), `CAHAUBEA` (Bearer), `CAHOAPKC` (PKCE verifier + S256), `CAHOAAUT` (Auth URL), `CAHOALIS` (localhost redirect capture), `CAHOAEXG` (Auth Code exchange), `CAHOACLI` (Client Credentials), `CAHOAREF` (Refresh), `CAHOAPWD` (Password), `CAHOADEV`/`CAHOADPL` (Device Flow), `CAHOATEX` (Token Exchange), `CAHOAINT` (Introspection), `CAHOAREV` (Revocation), `CAHOAJWT` (JWT Bearer).
- **RFC 6455 WebSockets**: `CAHWSIN` -> `CAHWSTL` -> `CAHWSSD` (send frame) -> `CAHWSSL` (sync loop) -> `CAHWSPL` (pull-queue poll) -> `CAHWSFR` (or async `CAHWSAC`/`CAHWSSA`/`CAHWSAR`/`CAHWSCL`).
- **W3C Server-Sent Events (SSE)**: `CAHSSEIN` (with `Last-Event-ID`) -> `CAHSSESL` -> `CAHSSEPL` -> `CAHSSEFR`.
- **Multi-Request Futures & Modalities**:
  - `CAHMULT`: `CAHMULC` -> `CAHMULA` -> `CAHMULS` -> `CAHFUTW` -> `CAHFUTR` -> `CAHFUTD` -> `CAHMULD`
  - `CAHLOOP`: `CAHLPC` / `CAHLPBK` / `CAHLPTM` / `CAHLPWK` / `CAHLPRN` / `CAHLPST` / `CAHLPD`
  - `CAHTHRD`: `CAHTPC`/`CAHTPSB`/`CAHTPWT`/`CAHTPD` + `CAHMTX*` + `CAHCND*` + `CAHTLS*`
  - `CAHCORO`: `CAHCORC` / `CAHCORR` / `CAHCORY` / `CAHCORD` / `CAHCORF`
  - `CAHACT`: `CAHBUSC` / `CAHACTC` / `CAHACTS` / `CAHBUSD` / `CAHACTN` / `CAHACTF` / `CAHBUSF`
  - `CAHPROC` & `CAHCMP`: `CAHPIP*` (IPC pipes), `CAHIPCS`/`CAHIPCD`/`CAHIPRS`/`CAHIPRD` (binary HTTP wire serialization), `CAHPRCS`/`CAHPRCW` (spawn/wait), `CAHCMP` (`c-multiplatform`).

See [`cobol-abstract-http/USAGE.md`](cobol-abstract-http/USAGE.md) and [`cobol-abstract-http/DIALECTS.md`](cobol-abstract-http/DIALECTS.md) for complete recipes.

---

## 8. Using `cobol-orm`: Relational Persistence & Mainframe Codecs

Include `COPY "cobol_orm.cpy".` (Free-Format) or `COPY "cobol_orm_ibm.cpy".` (Strict Fixed-80 / IBM Enterprise).

### 8.1 Supported Connection URL Schemes
- `sqlite://:memory:` or `sqlite:///path/to/ledger.db`
- `memory://` (in-memory engine)
- `postgres://user:pass@host:5432/dbname`
- `mysql://user:pass@host:3306/dbname`
- `odbc://DSN=MAINFRAME_DSN;UID=user;PWD=pass`
- `db2://DATABASE=COREBANK;HOSTNAME=zos.corp;PORT=50000;UID=user;PWD=pass`

### 8.2 Connection Pool, Transactions, Savepoints, Prepared `COMP-3` & Copybook CRUD

```cobol
*> 1. Acquire pooled connection & run versioned UP/DOWN SQL migrations
CALL "CORM-POOL-INIT"    USING WS-URL WS-MAX-CONNS WS-TIMEOUT-MS C-ORM-POOL-PTR C-ORM-STATUS END-CALL
CALL "CORM-POOL-ACQUIRE" USING C-ORM-POOL-PTR C-ORM-DB-PTR C-ORM-STATUS END-CALL
CALL "CORM-MIG-INIT"     USING C-ORM-DB-PTR WS-MIG-DIR C-ORM-MIG-PTR C-ORM-STATUS END-CALL
CALL "CORM-MIG-UP"       USING C-ORM-MIG-PTR WS-DRY-RUN-OFF C-ORM-STATUS END-CALL

*> 2. Nested savepoint transaction
CALL "CORM-TX-BEGIN"     USING C-ORM-DB-PTR C-ORM-STATUS END-CALL
CALL "CORM-TX-SAVEPOINT" USING C-ORM-DB-PTR WS-SP-NAME C-ORM-STATUS END-CALL

*> 3. Direct lossless COMP-3 bind & read on LRU-cached prepared statement
CALL "cobol_orm_stmt_bind_comp3"
    USING BY VALUE C-ORM-STMT-PTR BY VALUE WS-IDX
          BY REFERENCE WS-COMP3-AMT BY VALUE WS-COMP3-LEN BY VALUE WS-SCALE
    RETURNING C-ORM-STATUS
END-CALL

*> 4. Or Copybook-driven 01-record CRUD (auto-enforces level-88 & THRU rules!)
CALL "cobol_orm_cpy_insert"
    USING BY VALUE C-ORM-DB-PTR BY VALUE C-ORM-CPY-PTR
          BY REFERENCE WS-LEDGER-01-REC BY VALUE WS-REC-LEN
          BY VALUE C-ORM-CODEPAGE BY VALUE WS-BIG-ENDIAN
    RETURNING C-ORM-STATUS
END-CALL

CALL "CORM-TX-COMMIT"    USING C-ORM-DB-PTR C-ORM-STATUS END-CALL
CALL "CORM-POOL-RELEASE" USING C-ORM-POOL-PTR C-ORM-DB-PTR C-ORM-STATUS END-CALL
CALL "CORM-POOL-DESTROY" USING C-ORM-POOL-PTR C-ORM-STATUS END-CALL
```

### 8.3 Additional `cobol-orm` Capabilities
- **Fluent 5-Dialect SQL AST**: `cobol_orm_ast_new` -> `select`/`distinct`/`from`/`insert_into`/`update_table`/`delete_from`/`join`/`where_eq`/`group_by`/`order_by`/`limit_offset`/`with_lock` (Db2 `UR`/`CS`/`RS`/`RR`) -> `to_sql` or live `ast_exec` -> `ast_free`.
- **Dynamic Abstract Result Sets**: `cobol_orm_query_abstract` -> `rs_row_count`/`rs_col_count`/`rs_col_name`/`rs_get_type` -> `rs_get_i64`/`rs_get_f64`/`rs_get_str` -> `rs_free`.
- **38-Digit Decimal, EBCDIC & UTF-16**: `cobol_orm_dec_{from_str,to_str,add,sub,mul,div,cmp,to_comp3,from_comp3,to_zoned,from_zoned}`, `cobol_orm_utf8_to_ebcdic` (`IBM037`/`1047`/`500`/`1140`), `cobol_orm_utf8_to_utf16` (`PIC N`).
- **Db2 & ODBC Helpers**: `cobol_orm_odbc_sqlstate`, `cobol_orm_db2_set_isolation`, `cobol_orm_db2_set_schema`.

See [`cobol-orm/USAGE.md`](cobol-orm/USAGE.md) and [`cobol-orm/docs/COBOL_COPYBOOK_CRUD.md`](cobol-orm/docs/COBOL_COPYBOOK_CRUD.md) for detailed examples.

---

## 9. End-to-End Multi-Project & Multi-Era Recipes

### 9.1 Full-Stack COBOL-2023 Pipeline (`cdd-cobol` + `http` + `serde` + `orm`)

A realistic modern COBOL microservice pipeline combines all four subprojects cleanly:

1. **Generate or surgically sync the COBOL `01` record from OpenAPI / JSON Schema** with `cdd-cobol`:
   ```sh
   ./cdd-cobol/bin/cdd-cobol sync \
     -c copybooks/LEDGER-REC.cpy -j schemas/ledger-event.schema.json \
     -d cobol2023 --format free --in-place
   ```
2. **At runtime in COBOL-2023**, fetch an upstream JSON event via `cobol-abstract-http`, validate & hydrate it into `01 LEDGER-REC` (with lossless `COMP-3` and level-`88` checks) via `cobol-serde`, persist it inside a savepoint transaction via `cobol-orm`, and emit an RFC 8785 JCS canonical audit webhook:

```cobol
>>SOURCE FORMAT IS FREE
IDENTIFICATION DIVISION.
PROGRAM-ID. ECOSYSTEM-PIPELINE.
DATA DIVISION.
WORKING-STORAGE SECTION.
COPY "cobol-abstract-http.cpy".
COPY "cobol_serde.cpy".
COPY "cobol_orm.cpy".
COPY "LEDGER-REC.cpy".
01 WS-HTTP-URL   PIC X(128) VALUE "https://api.internal/v1/ledger/latest".
01 WS-DB-URL     PIC X(256) VALUE "sqlite:///var/lib/ledger.db".
01 WS-RESP-JSON  PIC X(4096) VALUE SPACES.
01 WS-AUDIT-JSON PIC X(4096) VALUE SPACES.
01 WS-RESP-DESC.
   05 WS-RD-TAG  PIC X(8) VALUE "CAHBUF01".
   05 WS-RD-LEN  PIC 9(9) COMP-5 VALUE 0.
   05 WS-RD-CAP  PIC 9(9) COMP-5 VALUE 4096.
   05 WS-RD-ENC  PIC 9(4) COMP-5 VALUE 0.
   05 WS-RD-FLG  PIC 9(4) COMP-5 VALUE 0.
01 WS-TRIM       PIC S9(9) COMP-5 VALUE 1.
01 WS-CAP        PIC 9(9) COMP-5 VALUE 4096.
01 WS-OLEN       PIC 9(9) COMP-5 VALUE 0.
PROCEDURE DIVISION.
MAIN-FLOW.
    *> 1. HTTP GET via cobol-abstract-http
    CALL "CAHINIT" USING CAH-ERROR END-CALL
    CALL "CAHCFGC" USING CAH-CONFIG-HDL CAH-ERROR END-CALL
    CALL "CAHCLIC" USING CAH-CONFIG-HDL CAH-CLIENT-HDL CAH-ERROR END-CALL
    CALL "CAHREQC" USING CAH-REQ-HDL CAH-ERROR END-CALL
    CALL "CAHREQU" USING CAH-REQ-HDL CAH-BUF-DESC WS-HTTP-URL CAH-ERROR END-CALL
    CALL "CAHSEND" USING CAH-CLIENT-HDL CAH-REQ-HDL CAH-RES-HDL CAH-ERROR END-CALL
    IF NOT CAH-OK GO TO CLEANUP-FAIL END-IF
    CALL "CAHRESB" USING CAH-RES-HDL WS-RESP-DESC WS-RESP-JSON CAH-ERROR END-CALL

    *> 2. Validate JSON & hydrate raw 01 LEDGER-REC (lossless COMP-3) via cobol-serde
    CALL "CSRD-JSON-PARSE"
        USING WS-RESP-JSON WS-RD-LEN WS-TRIM CSRD-VAL-HDL CSRD-ERROR
    END-CALL
    IF NOT CSRD-OK GO TO CLEANUP-FAIL END-IF
    CALL "CSRD-REC-FR-JSON"
        USING CSRD-TYPE-HDL WS-RESP-JSON WS-RD-LEN CSRD-WIRE-OPTS
              LEDGER-REC FUNCTION BYTE-LENGTH(LEDGER-REC) CSRD-ERROR
    END-CALL
    IF NOT CSRD-OK GO TO CLEANUP-FAIL END-IF

    *> 3. Persist hydrated 01 LEDGER-REC via cobol-orm (enforces level-88 rules)
    CALL "CORM-CONNECT" USING WS-DB-URL C-ORM-DB-PTR C-ORM-STATUS END-CALL
    IF NOT C-ORM-OK GO TO CLEANUP-FAIL END-IF
    CALL "CORM-TX-BEGIN" USING C-ORM-DB-PTR C-ORM-STATUS END-CALL
    CALL "cobol_orm_cpy_insert"
        USING BY VALUE C-ORM-DB-PTR BY VALUE C-ORM-CPY-PTR
              BY REFERENCE LEDGER-REC BY VALUE FUNCTION BYTE-LENGTH(LEDGER-REC)
              BY VALUE C-ORM-CODEPAGE BY VALUE 0
        RETURNING C-ORM-STATUS
    END-CALL
    IF C-ORM-OK
        CALL "CORM-TX-COMMIT" USING C-ORM-DB-PTR C-ORM-STATUS END-CALL
    ELSE
        CALL "CORM-TX-ROLLBACK" USING C-ORM-DB-PTR C-ORM-STATUS END-CALL
    END-IF

    *> 4. Emit deterministic RFC 8785 JCS canonical audit log
    CALL "CSRD-JSON-JCS"
        USING CSRD-VAL-HDL WS-AUDIT-JSON WS-CAP WS-OLEN CSRD-ERROR
    END-CALL
    CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
    CALL "CORM-DISCONNECT" USING C-ORM-DB-PTR C-ORM-STATUS END-CALL
    CALL "CAHRESD" USING CAH-RES-HDL CAH-ERROR END-CALL
    CALL "CAHREQD" USING CAH-REQ-HDL CAH-ERROR END-CALL
    CALL "CAHCLID" USING CAH-CLIENT-HDL CAH-ERROR END-CALL
    CALL "CAHCFGD" USING CAH-CONFIG-HDL CAH-ERROR END-CALL
    CALL "CAHCLEAN" USING CAH-ERROR END-CALL
    GOBACK.
CLEANUP-FAIL.
    MOVE 1 TO RETURN-CODE
    GOBACK.
END PROGRAM ECOSYSTEM-PIPELINE.
```

### 9.2 Strict Fixed-80 IBM Enterprise (`-std=ibm-strict`) & Micro Focus (`-std=mf-strict`)

When targeting mainframe z/OS IBM Enterprise COBOL or Micro Focus:
1. Include the IBM-strict copybooks (`cobol_orm_ibm.cpy`, `cobol_serde_ibm.cpy`) which use `PIC S9(9) COMP-5` / `COMP-2` instead of ISO-2002 `BINARY-LONG` / `FLOAT-LONG`.
2. Link against `cobol_orm_lib_fixed.o` and `cobol_serde_lib_fixed.o` (and `cobol-abstract-http` core modules, which are natively `<= 72`-column fixed-compatible).
3. Enforce strict 72-column margins before compiling:
   ```sh
   python3 cobol-orm/scripts/free_to_fixed80.py --verify my_fixed_src/
   cobc -x -fixed -std=ibm-strict -Wall -Wextra -Werror -Wcolumn-overflow ...
   ```
4. If your mainframe linker enforces 8-character external symbol names, use the documented `<= 8`-character aliases in [`cobol-serde/docs/API_REFERENCE.md`](cobol-serde/docs/API_REFERENCE.md), `cobol-abstract-http` (`CAH*` names are all `<= 8` characters), and `cdd-cobol` (`CDD*` names are all `<= 8` characters).

### 9.3 Historical `COBOL-60`..`COBOL-85` `COMMAREA` & `COMMON` Protocols

Pre-2002 COBOL programs without `USAGE POINTER` or `BY VALUE` drive all three FFI libraries through deterministic fixed-layout communication blocks:

| Subproject | Copybook | Block Size | Entry Point | Opcodes / Capabilities |
| :--- | :--- | ---: | :--- | :--- |
| **`cobol-abstract-http`** | `include/dialects/cobol60/cah60-com.cpy` (`COBOL-60`..`65`) or `cah68.cpy` / `cah74.cpy` | **4,868 B** | `CALL "CAHCOM60" USING CAH60-COMM-AREA` | HTTP init, headers, `GET`/`POST`/methods, status/body, cleanup (pull-queue WS/SSE in `68`/`74`+) |
| **`cobol-serde`** | `copybooks/era/cobol_serde_display_ca.cpy` (`COBOL-60`..`85`) | **1,152 B** (pure ASCII) | `CALL "cobol_serde_display_dispatch" USING CSRD-DISP-CA` (or `comm60_bind`/`exec` in `60`) | Opcodes `0001`..`0021`: JSON parse/serialize/JSONPath/Pointer, Copybook parse & Record JSON roundtrip, Level-`88` enum, SQL scalar/array/record/batch, `>512` B chunk slicing (`0019`/`0020`), reset (`0021`) |
| **`cobol-orm`** | `copybooks/era/cobol_orm_display_ca.cpy` (`COBOL-60`..`85`) | **552 B** (pure ASCII) | `CALL "cobol_orm_display_dispatch" USING CORM-DISP-COMMAREA` | Opcodes `0001`..`0016`: Connect/Disconnect, `EXEC SQL`, TX Begin/Commit/Rollback, Prepare/Bind/Step/Col/Finalize, Last Error, Version, Last RowID |

#### Hybrid Legacy-to-Modern Handoff (`COBOL-85` <-> `COBOL-2023`)
In `cobol-serde`, a legacy `COBOL-85` subprogram can parse a JSON document into `(CSRD-CA-OUT-SLOT, CSRD-CA-OUT-GEN)` via `cobol_serde_display_dispatch` and pass that `(SLOT, GEN)` pair inside a `01 CSRD-VAL-HDL` (with `PTR = NULL`) to a modern `COBOL-2023` module. Calling any `CSRD-*` subprogram invokes `CSRD-SYNC-PTR` automatically, resolving the live pointer from the 256-slot registry with zero re-serialization.

### 9.4 C89 Host & `cobol-rest-framework` Zero-Copy Interop

When embedding COBOL handlers inside a C89 server (`cobol-rest-framework` / `c-rest-framework`) or bridging `cobol-serde` with `cobol-orm` in C89:

```c
/* 1. Zero-copy wrap of an inbound c-rest-framework JSON_Value * (borrowed: take_ownership = 0) */
cobol_serde_val_t *val = NULL;
cobol_serde_error_t err = cobol_serde_wrap_raw_json(req->json_body, 0, &val);

/* 2. Pass `val` into COBOL business logic, then borrow or take ownership of response JSON */
const JSON_Value *out_view = NULL;
err = cobol_serde_borrow_raw_json(resp_val, &out_view);

/* Or transfer full ownership to the HTTP response writer (frees wrapper shell, scrubs magic) */
JSON_Value *owned_resp = NULL;
err = cobol_serde_take_raw_json(resp_val, &owned_resp);
```

To bridge connectionless SQL from `cobol-serde` into live `cobol-orm` prepared statements, generate SQL + `cobol_serde_sql_params_t` with `CSRD-SQL-REC-INS` / `CSRD-SQL-SARR-IN`, iterate `cobol_serde_sql_params_count` and `cobol_serde_sql_params_get_*` to bind `cobol_orm_stmt_bind_*`, and hydrate live cursor columns back into `cobol_serde_sql_row_t` / `cobol_serde_sql_rowset_t`.

---

## 10. Quality Gates, FFI Drift Checks & Pre-Commit Matrix

Run quality checks locally inside each subproject directory before committing:

| Verification Goal | `cdd-cobol` | `cobol-serde` | `cobol-abstract-http` | `cobol-orm` |
| :--- | :--- | :--- | :--- | :--- |
| **Auto-format** | `make fmt` | `make fmt` | `make fmt` | `pre-commit run clang-format --all-files` |
| **Format Check** | `make fmt-check` | `make fmt-check` | `make fmt-check` | `python3 scripts/free_to_fixed80.py --verify ...` |
| **FFI Zero-Drift Check** | N/A (pure COBOL) | `make regen-ffi-check` (`./scripts/generate_bindings.sh --check`) | `make regen-ffi-check` | `./scripts/generate_bindings.sh --check` |
| **Lint & Strong Typing** | `make lint` | `make lint && make type-check` | `make lint && make type-check` | `pre-commit run --all-files` |
| **100% Doc Coverage** | `make doc-check` | `make doc-check` | `make doc-check` | `python3 scripts/generate_undercovered.py --doc` |
| **10-Dialect Check** | `make test` | `make dialect-check` | `make dialect-check` | `ctest --test-dir build -R cobol_era_` |
| **100% Test Coverage** | `make coverage` | `make coverage` | `make coverage` | `gcovr` (C89) + `python3 scripts/check_cobol_coverage.py --build-dir build` |
| **Full Pipeline** | `make check-all` | `make check-all` | `make check-all` | `pre-commit run --all-files` + CTest + `gcovr` |

> **Policy Note**: Never run `git push` automatically; each subproject also includes `.pre-commit-config.yaml` hooks (install with `pre-commit install` inside the relevant subproject if working standalone).

---

## 11. Troubleshooting

| Symptom / Error Code | Affected Subproject(s) | Root Cause | Resolution |
| :--- | :--- | :--- | :--- |
| `c-abstract-http not found at .../../c-abstract-http` | `cobol-abstract-http` | Monorepo subdirectory shifts `../` relative path | Pass `-DC_ABSTRACT_HTTP_SOURCE_DIR=/abs/path/to/c-abstract-http` to CMake |
| `cdd-c binary not found` during binding regen | `cobol-serde`, `cobol-orm`, `cobol-abstract-http` | `cdd-c` not in `../cdd-c/bin/cdd-c` or `PATH` | Export `CDD_C_BIN`, `COBOL_ORM_CDD_C_BIN`, or `COBOL_SERDE_CDD_C_BIN` |
| `cobc`: `'BINARY-LONG' is not defined` under `-std=ibm-strict` | `cobol-orm`, `cobol-serde` | Included ISO-2002 `cobol_*.cpy` instead of IBM-strict Copybook | Switch to `COPY "cobol_orm_ibm.cpy".` / `COPY "cobol_serde_ibm.cpy".` |
| `cobc`: `-Wcolumn-overflow` error past column 72 | All | Fixed-80 source line exceeded column 72 or contains `*>` free comment | Format with `scripts/free_to_fixed80.py` or `make fmt` and verify via `--verify` |
| Runtime `dyld` / `ld.so` cannot find `libcobol_*_ffi` | `cobol-serde`, `cobol-orm`, `cobol-abstract-http` | Missing `rpath` or runtime preload path | Pass `-Q -Wl,-rpath,<lib_dir>` to `cobc`, or set `COB_PRE_LOAD=/path/to/lib.{dylib,so}` |
| Linux ELF undefined symbol for COBOL `CALL` to C FFI | `cobol-serde`, `cobol-orm`, `cobol-abstract-http` | GNU `ld` `--as-needed` stripped dynamically called library | Pass `-Q -Wl,--no-as-needed` ahead of the `.so` path in `cobc` |
| `CAH-ERR-BAD-TAG` (`-2002`) / `CDD-ERR-TYPE-TAG-MISMATCH` (`9001`) / `CSRD-ERR-INVALID-HANDLE` (`27`) / `C-ORM-ERR-INV-HANDLE` (`32`) | All | Uninitialized envelope (`VALUE` tag overwritten/missing) or wrong handle kind passed | Ensure Copybook `VALUE` clauses are intact (avoid blindly `INITIALIZE`ing tag bytes), verify `*-OK` after constructors, and match exact handle types |
| `CAH-ERR-STALE-GEN` (`-2003`) / `CSRD-ERR-STALE-HANDLE` (`28`) | `cobol-abstract-http`, `cobol-serde` | Handle used after destroy, double-freed, or `take_raw_json` called on borrowed view | Never reuse a freed handle; only call `take_raw_json` on owned (`take_ownership = 1`) handles |
| `CAH-ERR-BUF-TRUNCATED` (`-2004`) / `CSRD-ERR-TRUNCATION` (`29`) / `C-ORM-ERR-TRUNCATION` (`26`) / `CDD-ERR-GEN-BUF-OVERFLOW` (`4001`) | All | Caller `PIC X` buffer capacity is smaller than serialized output | Inspect `*-DETAIL-LEN` or `out_len` for exact required byte size, enlarge caller buffer, and retry |
| `C-ORM-ERR-VALIDATION` (`11`) / `CSRD-ERR-ENUM-UNKNOWN` (`22`) | `cobol-orm`, `cobol-serde` | Level-`88` `VALUE`/`THRU` domain rule failed | Populate a legal domain value or register an alias / `@cdd(other)` fallback |
| `C-ORM-ERR-TBL-FULL` (`35`) / `CSRD-ERR-REGISTRY-FULL` (`31`) / `CAH-ERR-REGISTRY-FULL` (`-2007`) | `cobol-orm`, `cobol-serde`, `cobol-abstract-http` | Legacy handle table exhausted (64 slots in ORM, 256 per kind in serde) | Close completed handles (`OP=13`/`OP=2` in ORM, `OP=0004` in serde) or invoke legacy reset (`OP=0021` / `cobol_orm_legacy_reset`) |
| `CDD-ERR-SYNC-AMBIGUOUS-UDT` (`4005`) | `cdd-cobol` | Target COBOL file defines multiple `01` UDTs | Pass `--udt <UDT-NAME>` to `cdd-cobol sync` |

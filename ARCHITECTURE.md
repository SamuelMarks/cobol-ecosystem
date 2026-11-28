# Architecture of `cobol-ecosystem`

This document presents the unified systems architecture of the **`cobol-ecosystem`** monorepo—a cohesive suite of four production-grade COBOL libraries, SDKs, code generators, and FFI bridges engineered to bring modern **JSON/Schema code generation**, **multi-format serialization**, **HTTP/1.1–3, OAuth 2.0, WebSocket, SSE & async concurrency**, and **multi-driver relational ORM persistence** to **every standardized generation of COBOL (`COBOL-60` through `COBOL-2023`)**, including strict **IBM Enterprise COBOL** and **Micro Focus COBOL** environments.

For an executive overview and quickstart, see [README.md](README.md). For build recipes, CLI flags, linking guides, and runnable integration patterns, see [USAGE.md](USAGE.md).

---

## Table of Contents

1. [Architectural Vision & Shared Invariants](#1-architectural-vision--shared-invariants)
2. [Ecosystem Dependency DAG & Component Matrix](#2-ecosystem-dependency-dag--component-matrix)
3. [Subproject Architectures](#3-subproject-architectures)
   - [3.1 `cdd-cobol`: Pure ANSI COBOL-85 Schema, Codegen & Lossless CST Engine](#31-cdd-cobol-pure-ansi-cobol-85-schema-codegen--lossless-cst-engine)
   - [3.2 `cobol-serde`: Connectionless 4-Pillar Serialization & Reflection Engine](#32-cobol-serde-connectionless-4-pillar-serialization--reflection-engine)
   - [3.3 `cobol-abstract-http`: Multi-Protocol Networking & Concurrency Modalities](#33-cobol-abstract-http-multi-protocol-networking--concurrency-modalities)
   - [3.4 `cobol-orm`: Multi-Driver Relational ORM & Copybook CRUD Engine](#34-cobol-orm-multi-driver-relational-orm--copybook-crud-engine)
4. [Reproducible `cdd-c` FFI Generation vs. `cdd-cobol` Domain Sync](#4-reproducible-cdd-c-ffi-generation-vs-cdd-cobol-domain-sync)
5. [Cross-Project Interoperability & End-to-End Runtime Data Flow](#5-cross-project-interoperability--end-to-end-runtime-data-flow)
6. [63-Year Multi-Era COBOL Compatibility & Transport Architecture (`1960`–`2023`)](#6-63-year-multi-era-cobol-compatibility--transport-architecture-19602023)
7. [Memory Safety, Opaque Handle Lifecycles & Unified Error Percolation](#7-memory-safety-opaque-handle-lifecycles--unified-error-percolation)
8. [Self-Hosted Verification & 100% Quality-Gate Pipeline](#8-self-hosted-verification--100-quality-gate-pipeline)
9. [Monorepo Structural Layout](#9-monorepo-structural-layout)

---

## 1. Architectural Vision & Shared Invariants

Enterprise COBOL estates span more than six decades of compilers, source formats, character sets, and calling conventions. Rather than forcing legacy mainframe codebases to rewrite business logic in another language—or forcing modern COBOL-2023 services to write brittle ad-hoc C wrappers—`cobol-ecosystem` establishes **five strict architectural invariants** shared across all four subprojects:

1. **63-Year Standard Continuum (`1960`–`2023` + Mainframe Strict Profiles)**: Every subproject compiles and executes end-to-end verification suites across **all 10 historical and modern COBOL standards** (`COBOL-60`, `COBOL-61`, `COBOL-61 Extended`, `COBOL-65`, `COBOL-68`, `COBOL-74`, `COBOL-85`, `COBOL-2002`, `COBOL-2014`, `COBOL-2023`), with C89 FFI projects additionally enforcing strict **IBM Enterprise COBOL** (`-fixed -std=ibm-strict`) and **Micro Focus** (`-fixed -std=mf-strict`) profiles.
2. **Zero-Panic Strong Typing & Single Unified Error Enum**: Library code never calls `STOP RUN`, `abort()`, `exit()`, or `unwrap`-style error escapes. Every C89 function returns a single unified error enum marked `NO_DISCARD` (statically verified via `libclang` with zero `(void)` discards), and every COBOL entry point populates a strongly-typed, magic-tagged error envelope with exhaustive level-`88` condition predicates.
3. **Pure ISO C89 (`-std=c90 -pedantic -Werror`) + Pure ANSI COBOL-85 Core Discipline**: All C FFI facades are strict ISO C89/C90 with zero `-Wno-*` warning suppressions and cross-platform ABI parity across `LP64`, `LLP64`, and `ILP32`. All core COBOL libraries are authored in clean `<= 72`-column fixed-compatible or dual free/fixed formats so any era caller can link against them cleanly.
4. **Deterministic Code Generation & Zero-Drift Verification**: FFI boundaries in `cobol-serde`, `cobol-abstract-http`, and `cobol-orm` are reproducibly generated via `cdd-c` and verified byte-for-byte in CI (`--check` / `git diff --exit-code`), while `cdd-cobol` provides lossless trivia-preserving Red/Green CST synchronization for COBOL application copybooks and UDTs.
5. **100.00% Documentation & 100.00% Function/Line/Branch Test Coverage**: Enforced continuously across C89 (`Doxygen WARN_AS_ERROR=YES`, `gcovr`/`llvm-cov`, deterministic OOM fault injection), COBOL (self-hosted `*DOCC`, `*TYPC`, `*LINT`, `*INST`/`*COVR`/`*COVC`, and `cobc -C -fsource-location` + `gcov -b`), and Python (`pytest` + `coverage.py --branch --fail-under=100`, `ruff`, `mypy`).

---

## 2. Ecosystem Dependency DAG & Component Matrix

The monorepo intentionally decouples **pure-COBOL compile-time/design-time codegen** (`cdd-cobol`), **connectionless wire serialization** (`cobol-serde`), **network I/O & concurrency** (`cobol-abstract-http`), and **live relational persistence** (`cobol-orm`).

When linked together in a CMake superbuild (or consumed by downstream frameworks such as `cobol-rest-framework`), `cobol-serde` guards upstream `cdd-c` inclusion via `if(NOT TARGET c_cdd)` while isolating coverage, sanitizer, and shared-library flags so all C89 FFI layers share one deduplicated `c_cdd` ABI with zero duplicate symbols.

```mermaid
flowchart TB
    subgraph DESIGN["Design-Time & Pure COBOL-85 Standalone Layer"]
        CDD_COBOL["cdd-cobol\n(Pure ANSI COBOL-85 SDK + CLI)\nemit | parse | serde | sync\nZero C runtime dependencies"]
    end

    subgraph UPSTREAM["Upstream ISO C89 Core Engines (Sibling Checkouts or FetchContent)"]
        CDD_C["cdd-c (Target: c_cdd)\njson_dom.h + reflect.h\n+ cdd-c bind -l cobol CLI"]
        C_HTTP["c-abstract-http\nHTTP/1.1-3, OAuth2, WS, SSE\nEventLoop, Threads, Coros, Actors, IPC"]
        C_ORM["c-orm\nSQLite, Postgres, MySQL, ODBC, Db2\nAST, Pool, TX, Migrations, Decimal/EBCDIC"]
    end

    subgraph ECOSYSTEM["cobol-ecosystem FFI & Multi-Era COBOL SDKs"]
        SERDE["cobol-serde\nConnectionless JSON, Record, Enum & SQL Serde\n(libcobol_serde_ffi + CSRD-* SDK)"]
        HTTP["cobol-abstract-http\nMulti-Protocol HTTP, WS, SSE & Modalities\n(libcobol_abstract_http + CAH* SDK)"]
        ORM["cobol-orm\nLive Relational ORM & Copybook CRUD\n(libcobol_orm_ffi + CORM-* SDK)"]
    end

    subgraph APPS["Downstream Applications & Frameworks"]
        REST["cobol-rest-framework\n(Wraps c-rest-framework)\nZero-copy JSON_Value* & RTTI handoff"]
        APP["Enterprise COBOL Services & Mainframe Batch\n(COBOL-60 .. COBOL-2023 | IBM Enterprise | Micro Focus)"]
    end

    CDD_C --> SERDE
    CDD_C -. "cdd-c bind -l cobol\n(FFI codegen)" .-> HTTP
    CDD_C -. "cdd-c bind -l cobol\n(FFI codegen)" .-> ORM
    C_HTTP --> HTTP
    C_ORM --> ORM

    SERDE -. "sql_params_t / sql_row_t /\nsql_rowset_t contract" .-> ORM
    SERDE --> REST
    HTTP --> REST
    ORM --> REST

    CDD_COBOL -. "Generates & surgically syncs\n01 Records, TYPEDEFs, CLASS-IDs" .-> APP
    SERDE --> APP
    HTTP --> APP
    ORM --> APP
    REST --> APP
```

### Component Architecture Matrix

| Subproject | Primary Role | Core Language | Upstream C Engine | Build System | Unified Error Type | Handle / Safety Model | Pre-2002 Legacy Transport |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **[`cdd-cobol`](cdd-cobol/)** | Bidirectional JSON/Schema <-> COBOL UDT codegen, native COBOL serde, & lossless CST surgical sync | Pure ANSI COBOL-85 (`-std=cobol85`) | None (100% self-contained COBOL) | GNU `Makefile` (`libcddcobol.a`, `bin/cdd-cobol`) | `01 CDD-ERROR` (52 variants, `0000`..`9003`) | 8-byte ASCII magic tags on all copybook envelopes + `CDDAREN` fixed pools | Emits & parses all 10 dialects (`COBOL-60`..`2023`) natively |
| **[`cobol-serde`](cobol-serde/)** | Connectionless JSON DOM/Query/Patch/Schema/Push, Record/Form, Level-`88` Enum, & 6-dialect SQL serde | ISO C89 + Free/Fixed COBOL + Era adapters | `cdd-c` (`c_cdd`: `json_dom.h` + `reflect.h`) | CMake + `Makefile` (`cobol_serde_c`, `cobol_serde_ffi`, `CSRD-*`) | `cobol_serde_error_t` / `01 CSRD-ERROR` (33 variants, `0..32`, 188 B) | 9 magic+gen opaque structs (`'CSVL'`..`'CSPM'`) + 256-slot registry + 8B COBOL tags | 1088 B binary COMMAREA, 1152 B `USAGE DISPLAY` (`CSRD-DISP-CA`), `COBOL-60` `COMMON` bridge |
| **[`cobol-abstract-http`](cobol-abstract-http/)** | HTTP/1.1–3, Multipart, Cookies, OAuth 2.0, WebSockets, SSE, EventLoop, Threads, Coroutines, Actors, IPC | ISO C89 + Dual-format COBOL-85 core + Era facades | `c-abstract-http` (+ `cdd-c` bindings) | CMake + `Makefile` (`libcobol_abstract_http`, `CAH*`) | `c_abstract_http_error_t` / `01 CAH-ERROR` (28 variants, 184 B) | 22 generation-counted 24 B handles (`8B tag + 4B slot + 4B gen + 8B ptr`) + 20 B `CAH-BUF-DESC` | 4868 B `CAH60-COMM-AREA` (`CAHCOM60`) + 64-slot pull-queue ring buffer |
| **[`cobol-orm`](cobol-orm/)** | Live DB connections (SQLite/PG/MySQL/ODBC/Db2), Pools, TX/Savepoints, AST, Copybook CRUD, Migrations | ISO C89 + Free/Fixed COBOL + Era adapters | `c-orm` (+ `cdd-c` bindings) | CMake (`cobol_orm_c`, `cobol_orm_ffi`, `CORM-*`) | `cobol_orm_error_t` / `C-ORM-STATUS` (37 variants, `0..36`) | 7 magic-tagged opaque structs (`0x434F4442`..`0x434F4D47`) + 64-slot legacy registry | 544 B binary COMMAREA + 552 B pure ASCII `USAGE DISPLAY` (`CORM-DISP-COMMAREA`) |

---

## 3. Subproject Architectures

### 3.1 `cdd-cobol`: Pure ANSI COBOL-85 Schema, Codegen & Lossless CST Engine

`cdd-cobol` is written entirely in portable, fixed-format ANSI COBOL-85 (`-Wall -Wextra -Werror -Wstrict-typing -Wtruncate -Wcall-params`) and builds both a static SDK archive (`build/libcddcobol.a`) and a standalone CLI binary (`bin/cdd-cobol`) with **zero external C library dependencies** beyond `libcob`.

Its architecture centers on two lossless data structures stored in deterministic fixed-capacity pools (`src/core/CDDAREN.cbl`):
- **Canonical Intermediate Representation (`CDD-IR` in [`cdd-cobol/src/include/cdd-ir.cpy`](cdd-cobol/src/include/cdd-ir.cpy))**: A bidirectional schema graph holding up to 256 hierarchical fields (groups, strings, `PIC U` UTF-8, `PIC N` National, signed/unsigned integers, fixed-point decimals, floats, IEEE decimal floats, booleans, fixed/`ODO`/`DYNAMIC` arrays, `REDEFINES`/`RENAMES`, defaults, bounds, and docstrings) plus 256 level-`88`/JSON enum entries.
- **Lossless Red/Green Concrete Syntax Tree (`CDD-CST` in [`cdd-cobol/src/include/cdd-cst.cpy`](cdd-cobol/src/include/cdd-cst.cpy))**: A 512-node tree partitioning the contiguous token+trivia stream (`CDD-CTOK-STREAM`) produced by `CDDCLEX` so **100% of original bytes**—including columns 1–6 sequence numbers, columns 73–80 identification areas, `REMARKS.`/`NOTE` paragraphs, `*`/`/`/`D`/`*>` comments, blank lines, indentation, and exact LF/CRLF endings—round-trip untouched during surgical synchronization.

```mermaid
flowchart LR
    subgraph CLI_SDK["Entry Points"]
        CLI["CLI: CDDCLI / CDDCLIA / CDDCLIH\n+ Raw Byte/Atomic I/O (CDDIO)"]
        SDK["Public SDK (include/cdd-cobol.cpy)\nCDDEMIT | CDDPARS | CDDSERD | CDDSYN"]
    end

    subgraph JSON_PIPE["JSON & Schema Pipeline (src/json/)"]
        JLEX["CDDJLEX\nRFC 8259 Lexer"] --> JPAR["CDDJPAR\nNon-Recursive DOM Parser"]
        JPAR --> JSCH["CDDJSCH\nDraft 2020-12 / OpenAPI 3.x"]
        JPAR --> JINF["CDDJINF\nSample JSON Type Inferrer"]
        JEMT["CDDJEMT\nSchema / Sample / DOM Emitter"]
    end

    subgraph IR_CORE["Canonical IR & Differ (src/ir/ & src/cobol/CDDDIAL)"]
        J2IR["CDDJ2IR + CDDNAM\n30/63-char Dialect Naming"]
        IR["CDD-IR\n(256 Fields, 256 Enums)"]
        C2IR["CDDC2IR\nCST -> IR + Back-Links"]
        IRDF["CDDIRDF\nOrdered Structural Differ"]
        DIAL["CDDDIAL\n10-Dialect Capability Matrix\n& Reserved Words"]
    end

    subgraph COBOL_PIPE["Lossless COBOL CST & Codegen (src/cobol/ & src/codegen/)"]
        CLEX["CDDCLEX\n10-Dialect Trivia Lexer"] --> CSTB["CDDCSTB + CDDCPIC + CDDCPRO\nRed/Green CST Builder"]
        CSTB --> CSTS["CDDCSTS\nKEEP/DELETE/SYNTH/SPLICE Serializer"]
        GENU["CDDGENU\nOp 0: Emit 10-Dialect UDT"]
        GENJ["CDDGENJ\nOp 1: Parse UDT -> JSON"]
        GENS["CDDGENS\nOp 2: Emit to_json/from_json"]
        SYNC["CDDSYNC\nOp 3: Surgical CST Patcher"]
    end

    CLI --> SDK
    SDK --> J2IR
    SDK --> GENJ
    SDK --> GENS
    SDK --> SYNC

    JSCH --> J2IR
    JINF --> J2IR
    J2IR --> IR
    DIAL -.-> J2IR
    DIAL -.-> GENU
    DIAL -.-> GENS

    IR --> GENU
    IR --> GENS
    IR --> JEMT
    CLEX --> GENJ
    CSTB --> C2IR
    C2IR --> IR
    C2IR --> IRDF
    IR --> IRDF
    IRDF --> SYNC
    SYNC --> CSTS
```

#### Core Subsystems in `cdd-cobol`
- **Core Infrastructure (`cdd-cobol/src/core/`)**: `CDDAREN` (bounds-checked pool allocator), `CDDERRF` (unified error constructor/formatter), `CDDIO` (portable `CBL_*` raw byte-stream I/O, atomic `.cdd.tmp` rename for `--in-place`, and `-` stdin/stdout), `CDDSTR` (RFC 8259 escaping/`\uXXXX` UTF-8, case conversion, bounded string utilities), `CDDTYPV` (runtime 8-byte envelope tag & subscript validator).
- **10-Dialect Codegen Matrix (`CDDDIAL`, `CDDGENU`, `CDDGENS`)**: Emits era-idiomatic constructs automatically:
  - *COBOL-60..68*: Fixed-72 `01` records (`PICTURE IS` / `SIZE`, `REDEFINES`, `66 RENAMES`, `INDEXED BY`), `PERFORM` sections with `EXAMINE`/`SEARCH`/`SEARCH ALL`.
  - *COBOL-74..85*: `OCCURS DEPENDING ON`, `INSPECT`/`STRING`/`UNSTRING`, `END-*` scope terminators, reference modification, `CALL ... USING` subprograms.
  - *COBOL-2002..2023*: Free or fixed format, `IS TYPEDEF STRONG`, `CLASS-ID`/`METHOD-ID`, `FUNCTION-ID`, `OCCURS DYNAMIC`, `FLOAT-DECIMAL`, `PIC U` UTF-8, and ISO `JSON GENERATE` / `JSON PARSE` (or `--pure-cobol` fallback).
- **Surgical CST Synchronization (`CDDSYNC` + `CDDCSTS`)**: Annotates each `CDD-CST-NODE` with one of four edit states (`PM-KEEP`, `PM-DELETE`, `PM-SYNTH`, `PM-SPLICE`) and respects `* @json-name` overrides and `* @cdd-keep` helper markers so hand-authored comments, unrelated records, and Procedure Division business logic remain byte-identical.

---

### 3.2 `cobol-serde`: Connectionless 4-Pillar Serialization & Reflection Engine

`cobol-serde` (detailed in [`cobol-serde/ARCHITECTURE.md`](cobol-serde/ARCHITECTURE.md)) is a strictly **connectionless** multi-format serialization and reflection SDK. It links **zero** database client libraries and **zero** `parson` dependencies, instead wrapping `cdd-c`'s `c_cdd` library (`json_dom.h` + `reflect.h`) through a 4-layer stack.

```mermaid
flowchart TD
    subgraph L4["Layer 4: Idiomatic COBOL SDK & 10-Era Adapters"]
        SDK_FREE["Free-Format SDK\ncopybooks/free/cobol_serde.cpy\ncobol/free/cobol_serde_lib.cbl\n(86 public CSRD-* subprograms)"]
        SDK_FIX["Fixed-80 & IBM Enterprise SDK\ncopybooks/fixed/cobol_serde_ibm.cpy\ncobol/fixed/cobol_serde_lib.cbl\n(8-char z/OS external aliases)"]
        OO_2002["COBOL-2002+ OO Classes\nCsrdJson | CsrdRecordCodec\nCsrdEnumCodec | CsrdSqlCodec"]
        ERA_SERDE["Era I-II Adapters (COBOL-60..85)\ncopybooks/era/cobol_serde_display_ca.cpy\ncobol/era/cobol60..cobol85/"]
    end

    subgraph L3["Layer 3: Reproducible cdd-c Generated FFI"]
        GEN_S["ffi/cobol_serde_ffi.json\ngenerated/{free,fixed}/cobol_serde.{cpy,cbl,_test.cbl}\nsrc/generated/cobol_serde_cobol_shim.{h,c}"]
    end

    subgraph L2["Layer 2: Strict ISO C89 Facade (Modules A-M, 263 NO_DISCARD APIs)"]
        P1["Pillar 1 — JSON (Modules A-H)\nDOM, Parse/Diag, JCS, NDJSON,\nPointer, JSONPath, Patch, Schema, Push"]
        P2["Pillar 2 — Record & Form (Module J)\nCopybook/TYPEDEF/CLASS-ID/DCLGEN,\nCOMP-3/Zoned/EBCDIC/UTF-16/UTF-8, Form"]
        P3["Pillar 3 — Enum & Level-88 (Module I)\nVALUE/THRU, Wire Casing, Aliases,\n@cdd(other) Fallback, Enum Arrays"]
        P4["Pillar 4 — Connectionless SQL (Module K)\n6 Dialects x 4 Shapes (Scalar, Scalar[],\nRecord, Record[]) + sql_row/rowset/params"]
        INTEROP["Modules L-M: Interop & Legacy\nZero-Copy JSON_Value* Handoff\n256-Slot Registry, COMMAREA & COMMON"]
    end

    subgraph L1["Layer 1: Upstream cdd-c (Target: c_cdd)"]
        CCDD["c_cdd/json_dom.h + c_cdd/reflect.h\nRFC 8259/6901/6902/7396/8785/9535\nDraft 2020-12 Schema & Push Parser"]
    end

    SDK_FREE --> GEN_S
    SDK_FIX --> GEN_S
    OO_2002 --> SDK_FREE
    ERA_SERDE --> INTEROP
    GEN_S --> P1
    GEN_S --> P2
    GEN_S --> P3
    GEN_S --> P4
    GEN_S --> INTEROP
    P1 --> CCDD
    P2 --> CCDD
    P3 --> CCDD
    P4 --> CCDD
    INTEROP --> CCDD
```

#### Key Architectural Properties of `cobol-serde`
- **Cross-Platform ABI-Locked PODs**: All 7 C89 POD structs (`parse_opts` 16 B, `diag` 24 B, `i128` 16 B, `decimal` 44 B, `wire_opts` 16 B, `type_info` 16 B, binary `commarea` 1088 B) have identical byte sizes and field offsets across `LP64`, `LLP64`, and `ILP32`, enforced in both C (`test_abi_layout.c`) and COBOL (`generated/{free,fixed}/cobol_serde_test.cbl`).
- **Dual-Transport Slot Bridging (`CSRD-SYNC-PTR`)**: Modern `01 CSRD-*-HDL` envelopes carry both `USAGE POINTER` and `(SLOT, GEN)`. If a legacy `COBOL-85` module populates `(SLOT, GEN)` and passes the handle to a modern `COBOL-2023` module with `PTR = NULL`, `CSRD-SYNC-PTR` resolves the native pointer transparently from the 256-slot registry inside the same run unit.
- **Chunked Large Payloads in Legacy Mode**: Legacy `CSRD-DISP-CA` (1152 B) streams payloads larger than 512 bytes transparently via `CSRD-OP-SLICE-APPEND` (`0019`) and `CSRD-OP-SLICE-READ` (`0020`).

---

### 3.3 `cobol-abstract-http`: Multi-Protocol Networking & Concurrency Modalities

`cobol-abstract-http` (detailed in [`cobol-abstract-http/ARCHITECTURE.md`](cobol-abstract-http/ARCHITECTURE.md)) wraps `c-abstract-http` through a 3-layer architecture exposing synchronous/async HTTP, OAuth 2.0, WebSockets, SSE, and six concurrency modalities to every COBOL standard.

```mermaid
flowchart TB
    subgraph L3["Layer 3: 10-Standard COBOL SDK & Dialect Facades"]
        HTTP_MOD["HTTP & Multipart (src/http/)\nCAHINIT, CAHHDR, CAHCKIE, CAHPART,\nCAHREQ, CAHSEND, CAHRAWS, CAHRES, CAHMULT"]
        AUTH_MOD["Auth & OAuth 2.0 (src/auth/)\nCAHAUTH, CAHOAU2\nBasic, Bearer, PKCE, AuthCode, Device, JWT"]
        STRM_MOD["Streaming (src/stream/)\nCAHWS (RFC 6455) | CAHSSE (W3C SSE)"]
        CONC_MOD["Modalities (src/modality/)\nCAHLOOP | CAHTHRD | CAHCORO\nCAHACT | CAHPROC | CAHCMP"]
        DIAL_FAC["Dialect Facades (src/dialects/)\nEra I: CAH60AD..CAH65AD\nEra II: CAH68/CAH74 | Era IV: CAHOO, CAH14DYN, CAH23JSN"]
    end

    subgraph L2["Layer 2: Hand-Crafted ISO C89 FFI Bridge (src/ffi/)"]
        REG["cah_cobol_registry.c\nThread-Safe Slot + Generation Table\n(22 Handle Kinds, 24 B Wire Envelopes)"]
        BRG["cah_cobol_bridge.c\nCAH-BUF-DESC (20 B) Marshaling,\nUTF-8 Check, errno Norm, 19 API Families"]
        CB["cah_cobol_callbacks.c\n3-Mode Callback Trampolines\nPull-Queue (64-slot) | PROGRAM-POINTER | Subprog Name"]
        C60["cah_cobol_comm60.c\n4868 B Era-I CAH60-COMM-AREA Dispatcher"]
    end

    subgraph L1["Layer 1: Deterministic cdd-c Raw Bindings (generated/)"]
        RAW["c_abstract_http.cpy (22 Wire Structs)\nc_abstract_http_cobol_shim.{h,c}\ncobol_abstract_http_raw.cbl"]
    end

    subgraph UP["Upstream c-abstract-http ISO C89 Engine"]
        TRANS["Pluggable Transports\nNSURLSession | libcurl | WinHTTP | WinINet\nRaw Sockets | libuv | libevent | libsoup3 | libfetch\nQUIC/HTTP3: picoquic, msh3, xquic, lsquic, nghttp3"]
        TLS["Pluggable TLS / Crypto\nOpenSSL | mbedTLS | CommonCrypto | Schannel"]
    end

    HTTP_MOD --> BRG
    AUTH_MOD --> BRG
    STRM_MOD --> BRG
    STRM_MOD --> CB
    CONC_MOD --> BRG
    CONC_MOD --> CB
    DIAL_FAC --> C60
    DIAL_FAC --> HTTP_MOD

    BRG --> REG
    C60 --> BRG
    RAW --> TRANS
    BRG --> RAW
    BRG --> TRANS
    CB --> TRANS
    TRANS --> TLS
```

#### Three-Mode Callback Dispatch Architecture
To make streaming HTTP (`on_chunk`, `read_chunk`, `on_progress`), WebSockets, SSE, timers, thread-pool jobs, stackful coroutines, and actors portable across **all 10 COBOL dialects**, `cah_cobol_callbacks.c` provides three dispatch mechanisms:
1. **Mode 0 — Pull-Queue (`CAH_CB_MODE_PULL`)**: C callbacks enqueue `cah_event_wire_t` frames into a mutex-guarded 64-slot ring buffer polled synchronously by `CAHWSPL` / `CAHSSEPL`—compatible with **every dialect**, including pointer-free `COBOL-60`..`COBOL-85`.
2. **Mode 1 — `PROGRAM-POINTER` (`CAH_CB_MODE_PROGPTR`)**: Invokes a 64-bit COBOL `USAGE PROGRAM-POINTER` entry directly (`COBOL-2002`+).
3. **Mode 2 — Dynamic Subprogram Name (`CAH_CB_MODE_SUBPROG`)**: Resolves a `PIC X(31)` subprogram identifier via `cob_resolve` (`COBOL-74`+).

---

### 3.4 `cobol-orm`: Multi-Driver Relational ORM & Copybook CRUD Engine

`cobol-orm` (detailed in [`cobol-orm/ARCHITECTURE.md`](cobol-orm/ARCHITECTURE.md)) exposes `c-orm` through a 4-layer stack providing both live SQL/driver management and direct COBOL `01`-record persistence.

```mermaid
flowchart TB
    subgraph L4["Layer 4: Idiomatic & Multi-Era COBOL API"]
        ORM_FREE["Free-Format COBOL-2014/2023\ncopybooks/free/cobol_orm.cpy\ncobol/free/cobol_orm_lib.cbl (21 CORM-* wrappers)"]
        ORM_FIX["Fixed-80 IBM Enterprise & COBOL-2002\ncopybooks/fixed/cobol_orm_ibm.cpy\ncobol/fixed/cobol_orm_lib.cbl"]
        ORM_ERA["Historical COBOL-60..85\ncopybooks/era/cobol_orm_display_ca.cpy (552 B)\ncobol/era/cobol60..cobol85/"]
    end

    subgraph L3["Layer 3: Reproducible cdd-c FFI Bindings (87 APIs)"]
        ORM_GEN["ffi/cobol_orm_ffi.json\ngenerated/{free,fixed}/cobol_orm.{cpy,cbl,_test.cbl}\nsrc/generated/cobol_orm_cobol_shim.{h,c}"]
    end

    subgraph L2["Layer 2: ISO C89 FFI Facade (Modules A-L)"]
        MA_D["Modules A-D: Connections, Pool, TX/Savepoints,\nPrepared & LRU-Cached Statements (COMP-3 bind/read)"]
        ME_H["Modules E-H: Abstract Result Sets, 5-Dialect SQL AST,\n38-Digit Decimal, COMP-3/Zoned/COMP, EBCDIC & UTF-16"]
        MI_L["Modules I-L: Copybook/DCLGEN 01-Record CRUD,\nUP/DOWN Migrations, IBM Db2/ODBC, 64-Slot COMMAREA"]
    end

    subgraph L1["Layer 1: Upstream c-orm ISO C89 Engine"]
        DRVS["Drivers: SQLite (linked), memory://,\nPostgreSQL & MySQL (dynamic), ODBC 3.52, IBM Db2 CLI"]
        ENG["Core: Arena SQL AST, Connection Pool, Statement Cache,\nCopybook/DCLGEN Parser, Decimal/EBCDIC Tables"]
    end

    ORM_FREE --> ORM_GEN
    ORM_FIX --> ORM_GEN
    ORM_ERA --> MI_L
    ORM_GEN --> MA_D
    ORM_GEN --> ME_H
    ORM_GEN --> MI_L
    MA_D --> DRVS
    MA_D --> ENG
    ME_H --> ENG
    MI_L --> DRVS
    MI_L --> ENG
```

#### Copybook-Driven `01`-Record CRUD Pipeline
`cobol_orm_copybook.c` parses standard `.cpy` and IBM Db2 `DCLGEN` (`EXEC SQL DECLARE ...`) definitions in `AUTO`, `FIXED`, or `FREE` format, extracts byte offsets, `USAGE` wire formats, scale, primary key metadata, and level-`88` (`VALUE` and `THRU`) domain rules, and executes parameterized SQL directly against raw COBOL `01` Working-Storage records or contiguous `OCCURS` tables (`find_all`)—rejecting invalid level-`88` states with `COBOL_ORM_ERROR_VALIDATION (11)` before touching the database.

---

## 4. Reproducible `cdd-c` FFI Generation vs. `cdd-cobol` Domain Sync

A frequent architectural question is how **`cdd-c`** and **`cdd-cobol`** relate inside the ecosystem. They serve complementary directions of code generation:

- **`cdd-c` (C-to-COBOL FFI Binding Generator)**: Consumes C89 headers (`*.h`) or normalized `libclang` IR JSON (`ffi/*.json`) and deterministically generates raw COBOL FFI Copybooks, `CALL` wrappers, C89 pass-by-reference ABI shims, and `BYTE-LENGTH == sizeof` ABI verification tests for `cobol-abstract-http`, `cobol-orm`, and `cobol-serde`.
- **`cdd-cobol` (JSON/Schema <-> COBOL Domain UDT & Surgical Sync Tool)**: Operates purely in COBOL to turn OpenAPI / Draft 2020-12 JSON Schemas or sample JSON payloads into idiomatic COBOL application UDTs (`01` records, `TYPEDEF`, `CLASS-ID`) and pure-COBOL `to_json`/`from_json` routines—and surgically patches existing mainframe COBOL files while preserving 100% of comments, sequence numbers, and untouched code.

```mermaid
flowchart LR
    subgraph PIPE_IR["Libclang IR FFI Pipeline (cobol-orm & cobol-serde)"]
        H1["include/cobol_*_ffi.h"] --> EXT["scripts/header_to_cdd_ir.py\n(libclang AST Extractor)"]
        EXT --> IRJ["ffi/cobol_*_ffi.json"]
        IRJ --> BIN1["cdd-c bind -l cobol --generate-tests"]
        BIN1 --> GF1["generated/free/*.cpy, *.cbl, *_test.cbl"]
        BIN1 --> SH1["scripts/doc_cobol_shim.py + clang-format\n-> src/generated/*_cobol_shim.{h,c}"]
        GF1 --> FX1["scripts/free_to_fixed80.py\n-> generated/fixed/*.cpy, *.cbl, *_test.cbl"]
        FX1 --> CHK1["generate_bindings.sh --check\n(Byte-for-byte diff -ru gate)"]
        SH1 --> CHK1
    end

    subgraph PIPE_REC["Direct Recursive Header FFI Pipeline (cobol-abstract-http)"]
        H2["include/cah_ffi_umbrella.h\n+ c-abstract-http/include/"] --> BIN2["cdd-c bind --recursive -l cobol\n--generate-tests"]
        BIN2 --> GEN2["generated/c_abstract_http.cpy\ngenerated/c_abstract_http_cobol_shim.{h,c}\ngenerated/cobol_abstract_http_raw*.cbl"]
        GEN2 --> CHK2["make regen-ffi-check\n(git diff --exit-code generated/)"]
    end

    subgraph PIPE_DOM["Application Domain Sync Pipeline (cdd-cobol)"]
        SCH["OpenAPI 3.x / JSON Schema\n+ Existing Mainframe .cbl/.cpy"] --> CDDCB["bin/cdd-cobol sync\n(CDDCLEX -> CDDCSTB -> CDDIRDF -> CDDSYNC)"]
        CDDCB --> OUTC["Surgically Patched COBOL UDT\n(100% Trivia, Seq-Nums & Logic Preserved)"]
    end
```

---

## 5. Cross-Project Interoperability & End-to-End Runtime Data Flow

All four projects are designed to compose cleanly within a single enterprise COBOL workflow—whether a standalone batch job, a microservice, or a `cobol-rest-framework` server.

```mermaid
sequenceDiagram
    autonumber
    participant Dev as Build / Schema Step (cdd-cobol)
    participant App as COBOL Application (2023 / IBM-Strict / 85)
    participant Http as cobol-abstract-http (CAH*)
    participant Serde as cobol-serde (CSRD-*)
    participant Orm as cobol-orm (CORM-*)

    Dev->>App: cdd-cobol sync -c LEDGER.cpy -j ledger.schema.json --in-place
    Note over App: 01 LEDGER-REC (COMP-3 amt, level-88 status) updated losslessly

    App->>Http: CAHINIT -> CAHOACLI (OAuth 2.0 Bearer Token) -> CAHSEND (GET/POST)
    Http-->>App: HTTP 200 + UTF-8 JSON payload in WS-RESP-BUF (CAH-OK)

    App->>Serde: CSRD-JSON-PARSE -> CSRD-SCHEMA-VAL (Draft 2020-12)
    Serde-->>App: Validated CSRD-VAL-HDL (CSRD-OK)

    App->>Serde: CSRD-REC-FR-JSON (LEDGER-TYPE-HDL, IBM037/UTF-8, COMP-3)
    Serde-->>App: Hydrated COBOL 01 LEDGER-REC + level-88 validated

    App->>Orm: CORM-POOL-ACQUIRE -> CORM-TX-BEGIN -> CORM-TX-SAVEPOINT
    App->>Orm: cobol_orm_cpy_insert (or bind_comp3 from CSRD-PARAMS-HDL)
    Orm-->>App: Row committed in SQLite / PostgreSQL / IBM Db2 (C-ORM-OK)
    App->>Orm: CORM-TX-COMMIT -> CORM-POOL-RELEASE

    App->>Serde: CSRD-REC-TO-JSON + CSRD-JSON-JCS (RFC 8785 Canonical Audit JSON)
    Serde-->>App: Deterministic canonical JSON ready for webhook / audit log
    App->>Http: CAHSEND (POST canonical audit event) -> CAH*D teardown
```

### Explicit Cross-Repository Interop Contracts

| Boundary | Shared Mechanism / Handles | Ownership & Coupling Guarantee |
| :--- | :--- | :--- |
| **`cobol-serde` <-> `cobol-rest-framework`** | `cobol_serde_wrap_raw_json`, `cobol_serde_borrow_raw_json`, `cobol_serde_take_raw_json`, `cobol_serde_borrow_cdd_type_info`, `cobol_serde_borrow_cdd_enum_info` ([`cobol-serde/src/cobol_serde_interop.c`](cobol-serde/src/cobol_serde_interop.c)) | Zero-copy `JSON_Value *` handoff; `take_ownership = 0` marks borrowed views (freeing only the wrapper shell), `take_ownership = 1` transfers full ownership; `take_raw_json` fails with `COBOL_SERDE_ERR_STALE_HANDLE` on borrowed views. |
| **`cobol-serde` <-> `cobol-orm`** | `cobol_serde_sql_params_t` (`CSRD-PARAMS-HDL`), `cobol_serde_sql_row_t` (`CSRD-ROW-HDL`), `cobol_serde_sql_rowset_t` (`CSRD-ROWSET-HDL`) ([`cobol-serde/src/cobol_serde_sql.c`](cobol-serde/src/cobol_serde_sql.c)) | Clean separation of pure SQL synthesis/hydration from live DB drivers: `cobol-serde` never links `sqlite3`/`libpq`/`db2cli`, while `cobol-orm` binds generated parameter vectors and fills driver-agnostic rowsets from live cursors. |
| **`cdd-cobol` <-> `cobol-serde` / `cobol-orm`** | Standard `.cpy` Copybooks, `01` records, `IS TYPEDEF STRONG`, `CLASS-ID`, and level-`88` conditions | `cdd-cobol` emits/syncs 100% doc-covered COBOL Copybooks directly consumable at runtime by `cobol_serde_type_parse_cpy` and `cobol_orm_cpy_parse_file`. |
| **Shared `c_cdd` Superbuild** | `if(NOT TARGET c_cdd)` guard in [`cobol-serde/CMakeLists.txt`](cobol-serde/CMakeLists.txt) + PIC static embedding | Multiple ecosystem libraries link into the same executable or `COB_PRE_LOAD` session without duplicate `c_cdd` symbols or conflicting sanitizer/coverage instrumentation. |

---

## 6. 63-Year Multi-Era COBOL Compatibility & Transport Architecture (`1960`–`2023`)

COBOL evolved dramatically across four distinct language eras. Because compilers from 1960–1985 lack `USAGE POINTER`, `BY VALUE`, `RETURNING`, `IS TYPEDEF`, and portable binary endianness, the ecosystem adapts its calling transport per era while keeping the underlying C89 / COBOL-85 engines 100% shared.

```mermaid
flowchart TB
    subgraph E1["Era I: Early CODASYL (1960-1965)\nCOBOL-60, 61, 61 Extended, 65"]
        E1_FEAT["Fixed-72 | Sequence Cols 1-6 | REMARKS. / NOTE\nPeriod-terminated | No CALL USING (60) | REDEFINES | 66 RENAMES | INDEXED BY"]
        E1_TR["Transport: COMMON Storage / Pure DISPLAY Blocks\ncobol-abstract-http: CAH60-COMM-AREA (4868 B)\ncobol-serde: CSRD-DISP-CA (1152 B) + comm60_bind/exec\ncobol-orm: CORM-DISP-COMMAREA (552 B)"]
    end

    subgraph E2["Era II: ANSI Classical (1968-1974)\nCOBOL-68, COBOL-74"]
        E2_FEAT["Fixed-72 | COPY | 77 items | CALL USING\nOCCURS DEPENDING ON | INSPECT / STRING / UNSTRING | Dynamic CALL"]
        E2_TR["Transport: Pure USAGE DISPLAY COMMAREA & Tag Envelopes\nPointer-free integer slot IDs (immune to 32/64-bit & endianness)\nPull-Queue (Mode 0) & Subprogram Name (Mode 2) callbacks"]
    end

    subgraph E3["Era III: Structured ANSI (1985)\nCOBOL-85"]
        E3_FEAT["Fixed/Free Dual | END-IF / END-EVALUATE / END-CALL\nBY REFERENCE / BY CONTENT | Reference Modification | EXTERNAL"]
        E3_TR["Transport: Universal Core Implementation Baseline\ncdd-cobol pure ANSI-85 core | cobol-abstract-http core SDK\nFull 1088 B / 1152 B / 552 B COMMAREAs + structured dispatch"]
    end

    subgraph E4["Era IV: Modern ISO & Enterprise (2002-2023)\nCOBOL-2002, 2014, 2023 | IBM-Strict | MF-Strict"]
        E4_FEAT["IS TYPEDEF STRONG | USAGE POINTER | PROGRAM-POINTER | CLASS-ID / FUNCTION-ID\nPIC N (UTF-16) | FLOAT-DECIMAL-16/34 | OCCURS DYNAMIC | PIC U (UTF-8) | JSON Verbs"]
        E4_TR["Transport: Direct USAGE POINTER & Native C89 FFI\nCSRD-* (86 subprogs) | CORM-* (21 wrappers + 87 raw) | CAH* + CAHOO\nIBM Enterprise cobol_*_ibm.cpy (COMP-5/COMP-2) + 8-char z/OS aliases"]
    end

    E1 --> E2 --> E3 --> E4
```

### Multi-Era Transport & ABI Byte-Layout Summary

| Transport Block | Subproject | Exact Wire Size | Endianness / Pointer Independence | Supported Eras | Handle Addressing |
| :--- | :--- | ---: | :--- | :--- | :--- |
| `CAH60-COMM-AREA` | `cobol-abstract-http` | **4,868 B** | Native `COMPUTATIONAL` (`CAHCOM60` bridge) | Era I (`COBOL-60`..`65`) | `(CLIENT/REQ/RES-SLOT, GEN)` pairs |
| `CAH-*-HDL` + `CAH-BUF-DESC` | `cobol-abstract-http` | **24 B** / **20 B** | Explicit `COMP-5` + opaque 8 B pointer cache | Era II–IV (`COBOL-68`..`2023`) | 22 typed 8-byte tags + `(slot, gen)` |
| `CORM-DISP-COMMAREA` | `cobol-orm` | **552 B** | **100% endian- & bitness-independent** pure ASCII `PIC 9`/`PIC X` | Era I–III (`COBOL-60`..`85`) | 64 DB + 64 Stmt integer slots (`0001`..`0064`) |
| `cobol_orm_commarea_t` | `cobol-orm` | **544 B** | Fixed-width `LP64`/`LLP64`/`ILP32` locked | Era III–IV + IBM Enterprise | 64 DB + 64 Stmt integer slots |
| `CSRD-DISP-CA` | `cobol-serde` | **1,152 B** | **100% endian- & bitness-independent** pure ASCII `PIC 9`/`PIC X` | Era I–III (`COBOL-60`..`85`) | `9 x 256` generation-counted slots + chunked slicing |
| `cobol_serde_commarea_t` | `cobol-serde` | **1,088 B** | Fixed-width `LP64`/`LLP64`/`ILP32` locked | Era III–IV + IBM Enterprise | `9 x 256` generation-counted slots |
| `CSRD-*-HDL` / `C-ORM-*-PTR` | `cobol-serde`, `cobol-orm` | **24 B** (`LP64`/`LLP64`), **20 B** (`ILP32`) / native ptr | Direct `USAGE POINTER` (+ optional `(slot, gen)` sync) | Era IV (`2002`..`2023`, IBM/MF) | Incomplete C structs with 32-bit magic (+ gen) |

---

## 7. Memory Safety, Opaque Handle Lifecycles & Unified Error Percolation

Raw untyped `void *` handle aliasing is forbidden across every public C89 and COBOL SDK boundary in the ecosystem. Every allocated resource follows a deterministic, scrubbed lifecycle state machine that turns use-after-free, double-free, and wrong-handle-kind bugs into predictable error codes rather than undefined behavior.

```mermaid
stateDiagram-v2
    [*] --> Uninitialized: COBOL VALUE NULL / Slot = 0
    Uninitialized --> Active: Constructor succeeds\n(32-bit C magic + 8B COBOL tag stamped,\nmonotonic generation >= 1 assigned)
    Uninitialized --> Uninitialized: Constructor fails or OOM\n(out handle zeroed / NULL)

    Active --> Active: Validated FFI call\n(verify non-NULL, exact tag/magic,\nin-bounds slot, exact generation)
    Active --> Scrubbed: Destructor called\n(underlying resource freed,\nmagic -> 0 / 0xDEAD4353, gen incremented)
    Scrubbed --> Freed: Heap shell freed\nCOBOL handle PTR -> NULL, SLOT -> 0
    Freed --> [*]

    Uninitialized --> Rejected_Invalid: Passed to FFI\n-> INVALID_HANDLE / NULL_HANDLE
    Active --> Rejected_BadTag: Wrong handle kind passed\n-> BAD_TAG / INVALID_HANDLE
    Scrubbed --> Rejected_Stale: Use-after-free / double-free\n-> STALE_GEN / STALE_HANDLE / INVALID_HANDLE
```

### Distinct Opaque Handle Taxonomy Across the Ecosystem

```mermaid
classDiagram
    class cdd_cobol_Envelopes {
        <<Pure COBOL-85 Fixed Pools>>
        +CDD_SDK_OPTS = CDDOPT01
        +CDD_BUF = CDDBUF01 [1 MiB]
        +CDD_IR = CDDIR001 [256 fields]
        +CDD_CST = CDDCST01 [512 nodes]
        +CDD_ERROR = CDDERR01
    }

    class cobol_serde_Handles {
        <<9 Magic+Gen Structs + 256-Slot Registry>>
        +cobol_serde_val_t = CSRDVL01 / 0x4353564C
        +cobol_serde_obj_t = CSRDOB01 / 0x43534F42
        +cobol_serde_arr_t = CSRDAR01 / 0x43534152
        +cobol_serde_push_t = CSRDPS01 / 0x43535053
        +cobol_serde_type_t = CSRDTY01 / 0x43535459
        +cobol_serde_enum_t = CSRDEN01 / 0x4353454E
        +cobol_serde_sql_row_t = CSRDRW01 / 0x43535257
        +cobol_serde_sql_rowset_t = CSRDRS01 / 0x43535253
        +cobol_serde_sql_params_t = CSRDPM01 / 0x4353504D
    }

    class cobol_abstract_http_Handles {
        <<22 Slot+Gen 24B Wire Envelopes>>
        +CAH_CONFIG_HDL = CAHCFG01
        +CAH_CLIENT_HDL = CAHCLI01
        +CAH_REQ_HDL = CAHREQ01
        +CAH_RES_HDL = CAHRES01
        +CAH_WS_SSE_HDLS = CAHWS01 / CAHSSE01
        +CAH_MULTI_FUTURE_HDLS = CAHMUL01 / CAHFUT01
        +CAH_MODALITY_HDLS = LOOP / THRD / CORO / ACT / PROC
    }

    class cobol_orm_Handles {
        <<7 Magic Structs + 64-Slot Registry>>
        +cobol_orm_db_t = 0x434F4442
        +cobol_orm_stmt_t = 0x434F5354
        +cobol_orm_pool_t = 0x434F504C
        +cobol_orm_ast_t = 0x434F4153
        +cobol_orm_cpy_t = 0x434F4350
        +cobol_orm_rs_t = 0x434F5253
        +cobol_orm_mig_t = 0x434F4D47
    }

    cobol_serde_Handles ..> cobol_orm_Handles : SQL params / row / rowset contract
    cobol_abstract_http_Handles ..> cobol_serde_Handles : HTTP body / WS / SSE payloads
    cdd_cobol_Envelopes ..> cobol_serde_Handles : Emitted Copybooks parsed as CSRD-TYPE-HDL
    cdd_cobol_Envelopes ..> cobol_orm_Handles : Emitted Copybooks parsed as cobol_orm_cpy_t
```

### Unified Error Enum & Truncation-Recovery Comparison

Every subproject implements bounded `PIC X` output marshaling with **non-destructive truncation recovery**: if a caller's COBOL buffer is smaller than the serialized output, the operation never overflows, returns an explicit truncation status code, and writes the exact required byte length so the caller can retry cleanly.

| Subproject | Error Type & Size | Variant Count & Ranges | Diagnostic Metadata Carried | Truncation Status & Required-Length Field |
| :--- | :--- | :--- | :--- | :--- |
| **`cdd-cobol`** | `01 CDD-ERROR` (`cdd-err.cpy`) | **52 variants**: `0000` OK, `1001..1010` JSON, `1101..1106` Schema, `2001..2011` COBOL, `3001..3005` IR/Diff, `4001..4006` Codegen/Sync, `5001..5010` CLI/IO, `9001..9003` Internal | 1-based `LINE`, `COL`, `OFFSET`, `DIALECT`, 8-char `SUBPROG`, 256-char `MESSAGE` | `CDD-ERR-GEN-BUF-OVERFLOW` (`4001`) |
| **`cobol-serde`** | `cobol_serde_error_t` / `01 CSRD-ERROR` (188 B) | **33 variants**: `0..7` 1:1 `cdd_c_error_t`, `8..25` JSON/Decimal/Codepage/Type/Enum/SQL/Form, `26..32` FFI Handles/Buffers/Legacy | `CODE`, 1-based `LINE`, `COL`, 0-based `OFFSET`, `DETAIL-LEN`, 32 B `OP`, 128 B `MSG` | `CSRD-ERR-TRUNCATION` (`29`) + `CSRD-ERR-DETAIL-LEN` / `out_len` |
| **`cobol-abstract-http`** | `c_abstract_http_error_t` / `01 CAH-ERROR` (184 B) | **28 variants**: `0` OK, `-1..-6` Core, `-1001..-1005` WS/SSE, `-1101..-1107` Portable `errno`, `-2001..-2009` FFI/Handles/Queue | `CODE`, `CATEGORY` (`0..8`), `HTTP-STATUS`, `DETAIL-LEN`, 32 B `OP`, 128 B `MSG` | `CAH-ERR-BUF-TRUNCATED` (`-2004`) + `CAH-ERR-DETAIL-LEN` |
| **`cobol-orm`** | `cobol_orm_error_t` / `C-ORM-STATUS` (`COMP-5`) | **37 variants**: `0..31` 1:1 `c_orm_error_t`, `32..36` FFI Handles/Buffers/Legacy | `CORM-LAST-ERROR` / `cobol_orm_last_trace` + `cobol_orm_odbc_sqlstate` (5 B) | `C-ORM-ERR-TRUNCATION` (`26`) + `*out_len` |

### OOM & Memory Sanitizer Verification
- **`cobol-orm`** and **`cobol-serde`** route 100% of C heap allocations through injectable custom allocators (`c_orm_set_allocators` / `cobol_serde_set_allocators`), exercising countdown OOM fault injection across every allocation site to guarantee zero leaks and 100% unwind-branch coverage.
- **`cobol-abstract-http`** exposes deterministic OOM injection hooks inside `cah_cobol_bridge.c` and runs ASan/UBSan suites across C89 bridge and loopback server tests.
- **`cdd-cobol`** eliminates dynamic heap allocation entirely through static, bounds-checked fixed-capacity pools (`CDDAREN`) and 1 MiB `CDD-BUF` envelopes.

---

## 8. Self-Hosted Verification & 100% Quality-Gate Pipeline

A signature engineering characteristic of `cobol-ecosystem` is that the COBOL codebases enforce their own documentation, typing, linting, and branch-coverage gates via **self-hosted COBOL verifier tools** paired with C89/Python static analyzers.

```mermaid
flowchart LR
    subgraph FMT["1. Formatting & Drift"]
        F1["clang-format + format-code.py\n+ free_to_fixed80.py --verify\n(72-col fixed margins, UTF-8, LF)"]
        F2["cdd-c Zero-Drift Gate\ngenerate_bindings.sh --check\nregen-ffi-check"]
    end

    subgraph LINT["2. Static Analysis & Strong Typing"]
        L1["C89 Strict: -std=c90 -pedantic -Werror\ncppcheck + libclang NO_DISCARD &\nenum-return checkers"]
        L2["COBOL Self-Hosted Verifiers\n*TYPC (tags, TYPEDEF, single error)\n*LINT (zero STOP RUN panics)\ncobc -Wall -Wextra -Werror"]
        L3["Python & Shell\nruff + mypy + shellcheck"]
    end

    subgraph DOCS["3. 100% Documentation Gate"]
        D1["Doxygen (WARN_AS_ERROR=YES)\n+ check_c_docs.py\n(incl. src/generated/ shims)"]
        D2["Self-Hosted *DOCC + check_cobol_docs.py\n(file, module, record/class, field,\n88-cond, subprogram, USING param)"]
        D3["check_py_docs.py"]
    end

    subgraph TEST["4. Multi-Dialect Execution & 100% Coverage"]
        T1["C89 Unit, ABI Layout & OOM Suites\nASan + UBSan + Valgrind\ngcovr / llvm-cov (100% fn/line/branch)"]
        T2["10-Era COBOL (60..2023) + E2E + Examples\nIBM-strict & MF-strict syntax checks\n*INST/*COVR/*COVC + cobc -C gcov -b\n(100% fn/line/branch)"]
        T3["Python Tooling Tests\npytest + coverage.py --branch\n(100% branch)"]
    end

    FMT --> LINT --> DOCS --> TEST
```

### Self-Hosted COBOL Quality Tooling Across Subprojects

| Tool Function | `cdd-cobol` (`bin/`) | `cobol-abstract-http` (`bin/`) | `cobol-serde` (`build/bin/`) | `cobol-orm` (`scripts/`) |
| :--- | :--- | :--- | :--- | :--- |
| **100% COBOL Doc Checker** | `cdd-doc-check` (`CDDDOCC.cbl`) | `cah-doc-check` (`CAHDOCC.cbl`) | `csrd-doc-check` (`CSRDDOCC.cbl`) + `check_cobol_docs.py` | `check_cobol_docs.py` + `generate_undercovered.py --doc` |
| **Strong-Type & Tag Auditor** | `cdd-type-check` (`CDDTYPC.cbl`) | `cah-type-check` (`CAHTYPC.cbl`) | `csrd-type-check` (`CSRDTYPC.cbl`) | `check_enum_returns_clang.py` + `test_cobol_orm_c` |
| **Zero-Panic COBOL Linter** | `scripts/run-lint.sh` + `cobc -Werror` | `cah-lint` (`CAHLINT.cbl`) | `csrd-lint` (`CSRDLINT.cbl`) | `free_to_fixed80.py --verify` + `cobc -std=ibm-strict` |
| **COBOL Coverage Instrumenter & Gate** | `cdd-inst` + `CDDCOVR` + `cdd-cov-check` + `lcov` | `cah-inst` + `CAHCOVR` + `cah-cov-check` | `csrd-inst` + `CSRDCOVR` + `csrd-cov-check` + `check_cobol_coverage.py` | `check_cobol_coverage.py` (`cobc -C -fsource-location` + `gcov -b`) |

---

## 9. Monorepo Structural Layout

```text
cobol-ecosystem/
├── ARCHITECTURE.md                       # This document — unified ecosystem architecture & Mermaid diagrams
├── README.md                             # Flagship monorepo overview, matrices & quickstart
├── USAGE.md                              # Comprehensive build, link, dialect & multi-project handbook
│
├── cdd-cobol/                            # Pure ANSI COBOL-85 Schema/JSON <-> COBOL UDT, Serde & CST Sync
│   ├── Makefile                          # Builds libcddcobol.a, bin/cdd-cobol, & self-hosted tools
│   ├── include/cdd-cobol.cpy             # Public SDK umbrella copybook
│   ├── src/{core,json,cobol,ir,codegen,sdk,cli}/
│   ├── tools/                            # CDDDOCC, CDDTYPC, CDDINST, CDDCOVR, CDDCOVC
│   └── tests/{unit,dialects,sync,cli,fixtures}/
│
├── cobol-serde/                          # Connectionless JSON, Record/Form, Level-88 Enum & SQL Serde
│   ├── CMakeLists.txt & Makefile         # C89 + GnuCOBOL Free/Fixed/10-Era build & quality driver
│   ├── include/                          # cobol_serde_{export,error,types,ffi,tool_io}.h
│   ├── src/                              # ISO C89 Modules A-M + src/generated/ ABI shim
│   ├── ffi/cobol_serde_ffi.json          # Normalized libclang FFI IR
│   ├── generated/{free,fixed}/           # Reproducible cdd-c Copybooks, wrappers & ABI tests
│   ├── copybooks/{free,fixed,era}/       # CSRD-* SDK, IBM Enterprise & 10-dialect Copybooks
│   ├── cobol/{free,fixed,era}/           # 86-subprogram CSRD-* SDK + COBOL-60..2023 suites
│   ├── examples/{free,fixed}/            # 8 runnable Free & Fixed-80 examples
│   ├── tools/                            # CSRDDOCC, CSRDTYPC, CSRDLINT, CSRDINST, CSRDCOVR, CSRDCOVC
│   └── docs/                             # API_REFERENCE, DIALECTS, ENUM_AND_88, ERRORS, MEMORY, SQL_AND_RECORD
│
├── cobol-abstract-http/                  # HTTP/1.1-3, Multipart, OAuth 2.0, WebSockets, SSE & Modalities
│   ├── CMakeLists.txt & Makefile         # Multi-backend transport/crypto CMake & quality driver
│   ├── include/                          # cobol-abstract-http.cpy, cah-{err,types}.cpy, cah_cobol_bridge.h, dialects/
│   ├── src/{core,http,auth,stream,modality,dialects,ffi}/
│   ├── generated/                        # Reproducible cdd-c bindings for c-abstract-http
│   ├── config/dialects/                  # 10 GnuCOBOL dialect .conf profiles (cobol60..cobol2023)
│   ├── tools/                            # CAHDOCC, CAHTYPC, CAHLINT, CAHINST, CAHCOVR, CAHCOVC
│   └── tests/{c,cobol,dialects,python}/  # Loopback server, ABI, subsystem & 10-dialect suites
│
└── cobol-orm/                            # Multi-Driver Relational ORM, Pools, TX, AST & Copybook CRUD
    ├── CMakeLists.txt                    # C89 + GnuCOBOL build, CTest (34 targets), package & pkg-config
    ├── include/                          # cobol_orm_{export,error,types,ffi}.h
    ├── src/                              # ISO C89 Modules A-L + src/generated/ ABI shim
    ├── ffi/cobol_orm_ffi.json            # Normalized libclang FFI IR
    ├── generated/{free,fixed}/           # Reproducible cdd-c Copybooks, wrappers & ABI tests
    ├── copybooks/{free,fixed,era}/       # CORM-* SDK, IBM Enterprise & 552 B DISPLAY Copybooks
    ├── cobol/{free,fixed,era}/           # 21-subprogram CORM-* library + COBOL-60..2023 suites
    ├── examples/{free,fixed,migrations}/ # 17 runnable Free & Fixed-80 examples + SQL migrations
    ├── tests/{c,cobol}/                  # C89 unit/ABI/OOM suite + Free/Fixed E2E suites
    └── docs/                             # API_REFERENCE, COBOL_COPYBOOK_CRUD, ERRORS, FIXED_80_ENTERPRISE, MEMORY
```

---

## Subproject Architecture References

- [`cobol-serde/ARCHITECTURE.md`](cobol-serde/ARCHITECTURE.md) — 9 magic+gen handles, `LP64`/`LLP64`/`ILP32` ABI table, `cobol-rest-framework` zero-copy interop, and connectionless SQL containers.
- [`cobol-abstract-http/ARCHITECTURE.md`](cobol-abstract-http/ARCHITECTURE.md) — 3-layer HTTP FFI bridge, slot+generation registry, 3-mode callback trampolines, and Era-I `CAHCOM60`.
- [`cobol-orm/ARCHITECTURE.md`](cobol-orm/ARCHITECTURE.md) — 4-layer ORM architecture, `cdd-c` IR pipeline, Copybook `01`-record CRUD flow, and dual pointer/COMMAREA transports.
- [`cdd-cobol/README.md`](cdd-cobol/README.md) — Pure ANSI COBOL-85 SDK/CLI overview, dialect table, and self-hosted quality gates.

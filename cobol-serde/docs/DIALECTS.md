# 10-Standard COBOL Dialect Guide (`COBOL-60` through `COBOL-2023`)

`cobol-serde` provides compiler-verified support across **all 10 historical and modern COBOL standards (`1960`–`2023`)**, plus strict **IBM Enterprise COBOL** (`-std=ibm-strict`) and **Micro Focus** (`-std=mf-strict`) profiles. Every standard has a dedicated compiler `.conf` profile under [`config/dialects/`](../config/dialects/), era-idiomatic Copybook under [`copybooks/era/`](../copybooks/era/), and live execution conformance suite under [`cobol/era/`](../cobol/era/).

---

## Summary Matrix

| Standard | Era | Profile `.conf` | Source Format | Max Word / Lit | FFI Transport Mechanism | Conformance Suite |
| :--- | :---: | :--- | :---: | :---: | :--- | :--- |
| **COBOL-60** | I | [`cobol60.conf`](../config/dialects/cobol60.conf) | Fixed-80 (`areacheck: yes`) | `30` / `120` | `COMMON` storage `PERFORM` (`comm60_bind`/`exec`) | [`csrd_era60.cbl`](../cobol/era/cobol60/csrd_era60.cbl) |
| **COBOL-61** | I | [`cobol61.conf`](../config/dialects/cobol61.conf) | Fixed-80 (`areacheck: yes`) | `30` / `120` | 1152B `USAGE DISPLAY` `CSRD-DISP-CA` | [`csrd_era61.cbl`](../cobol/era/cobol61/csrd_era61.cbl) |
| **COBOL-61 Ext** | I | [`cobol61ext.conf`](../config/dialects/cobol61ext.conf) | Fixed-80 (`areacheck: yes`) | `30` / `120` | 1152B `USAGE DISPLAY` `CSRD-DISP-CA` | [`csrd_era61x.cbl`](../cobol/era/cobol61x/csrd_era61x.cbl) |
| **COBOL-65** | I | [`cobol65.conf`](../config/dialects/cobol65.conf) | Fixed-80 (`areacheck: yes`) | `30` / `120` | 1152B `USAGE DISPLAY` `CSRD-DISP-CA` | [`csrd_era65.cbl`](../cobol/era/cobol65/csrd_era65.cbl) |
| **COBOL-68** | II | [`cobol68.conf`](../config/dialects/cobol68.conf) | Fixed-80 (`areacheck: yes`) | `30` / `120` | 1152B `USAGE DISPLAY` `CSRD-DISP-CA` | [`csrd_era68.cbl`](../cobol/era/cobol68/csrd_era68.cbl) |
| **COBOL-74** | II | [`cobol74.conf`](../config/dialects/cobol74.conf) | Fixed-80 (`areacheck: yes`) | `30` / `120` | 1152B `USAGE DISPLAY` `CSRD-DISP-CA` | [`csrd_era74.cbl`](../cobol/era/cobol74/csrd_era74.cbl) |
| **COBOL-85** | II | [`cobol85.conf`](../config/dialects/cobol85.conf) | Fixed-80 (`format: cobol85`) | `30` / `160` | 1152B `USAGE DISPLAY` / 1088B `COMMAREA` | [`csrd_era85.cbl`](../cobol/era/cobol85/csrd_era85.cbl) |
| **COBOL-2002** | III | [`cobol2002.conf`](../config/dialects/cobol2002.conf) | Fixed-80 (`text-column: 72`) | `31` / `8191` | Direct `USAGE POINTER`, `IS TYPEDEF STRONG`, OO | [`csrd_era2002.cbl`](../cobol/era/cobol2002/csrd_era2002.cbl) |
| **COBOL-2014** | III | [`cobol2014.conf`](../config/dialects/cobol2014.conf) | Free (`text-column: 255`) | `31` / `8191` | Direct `USAGE POINTER` + `BY VALUE SIZE 4` | [`csrd_era2014.cbl`](../cobol/era/cobol2014/csrd_era2014.cbl) |
| **COBOL-2023** | III | [`cobol2023.conf`](../config/dialects/cobol2023.conf) | Free (`text-column: 255`) | `31` / `8191` | Full `CSRD-*` SDK + `PIC U` + `JSON GENERATE` | [`csrd_era2023.cbl`](../cobol/era/cobol2023/csrd_era2023.cbl) |

---

## Era I: Early CODASYL Standards (`1960`–`1965`)

All Era-I profiles enforce `areacheck: yes`, `constant-01: error`, `constant-78: error`, `usage-type: error`, `program-prototypes: error`, 30-character identifier limits, 18-digit numeric literal caps, and strict 72-column Fixed-80 card boundaries. Zero `USAGE POINTER` items appear in any Era-I or Era-II Copybook (statically verified by `bin/csrd-type-check`).

### 1. `COBOL-60` (CODASYL April 1960)
- **Copybook & Program**: [`copybooks/era/cobol60/csrd60-com.cpy`](../copybooks/era/cobol60/csrd60-com.cpy), [`cobol/era/cobol60/csrd_era60.cbl`](../cobol/era/cobol60/csrd_era60.cbl)
- **Compiler Invocation**: `cobc -x -static -fixed -conf=config/dialects/cobol60.conf -Wall -Werror`
- **Idioms & Restrictions**:
  - Columns `1–6` carry explicit 6-digit sequence numbers (`000100`..`012500`).
  - File-level `@file`/`@module`/`@brief` documentation lives inside the `IDENTIFICATION DIVISION` `REMARKS.` paragraph.
  - Uses full `PICTURE IS` clauses, sentence-ending periods, `IF ... GO TO ...`, and `PERFORM <para> THRU <para-end>`.
  - **Transport**: Binds `CSRD-DISP-CA` once via `cobol_serde_comm60_bind`, then executes all JSON, Record, Enum, and SQL opcodes through zero-argument `cobol_serde_comm60_exec` (`PERFORM EXEC-BRIDGE THRU EXEC-BRIDGE-END`).

### 2. `COBOL-61` (CODASYL 1961 Revised)
- **Copybook & Program**: [`copybooks/era/cobol61/csrd61-com.cpy`](../copybooks/era/cobol61/csrd61-com.cpy), [`cobol/era/cobol61/csrd_era61.cbl`](../cobol/era/cobol61/csrd_era61.cbl)
- **Idioms & Capabilities**: Enables `indirect-redefines: yes` and `larger-redefines: ok`, exercising `REDEFINES` overlays over fixed-width records alongside JSONPath (`$.std`), Copybook level-`88` enum deserialization (`OP = 0012`), and SQL literal escaping (`OP = 0013`) via `cobol_serde_display_dispatch`.

### 3. `COBOL-61 Extended` (CODASYL 1962)
- **Copybook & Program**: [`copybooks/era/cobol61x/csrd61x-com.cpy`](../copybooks/era/cobol61x/csrd61x-com.cpy), [`cobol/era/cobol61x/csrd_era61x.cbl`](../cobol/era/cobol61x/csrd_era61x.cbl)
- **Idioms & Capabilities**: Introduces `COMPUTE` arithmetic expressions and `66 ... RENAMES ... THRU ...` (`renames-uncommon-levels: ok`) contiguous span aliases, parsed natively by `cobol_serde_type_parse_cpy` and serialized to RFC 8785 JCS JSON.

### 4. `COBOL-65` (CODASYL 1965 Edition)
- **Copybook & Program**: [`copybooks/era/cobol65/csrd65-com.cpy`](../copybooks/era/cobol65/csrd65-com.cpy), [`cobol/era/cobol65/csrd_era65.cbl`](../cobol/era/cobol65/csrd_era65.cbl)
- **Idioms & Capabilities**: Introduces table handling (`OCCURS ... TIMES INDEXED BY CSRD65-IDX`, `SET ... UP BY 1`, serial `SEARCH ... AT END ... WHEN ...`), feeding indexed `OCCURS` tables directly into connectionless SQL `WHERE col IN (...)` (`OP = 0017`) and multi-row batch `INSERT INTO ... VALUES` (`OP = 0018`).

---

## Era II: ANSI Classical Standards (`1968`–`1985`)

### 5. `COBOL-68` (ANS X3.23-1968)
- **Copybook & Program**: [`copybooks/era/cobol68/csrd68.cpy`](../copybooks/era/cobol68/csrd68.cpy), [`cobol/era/cobol68/csrd_era68.cbl`](../cobol/era/cobol68/csrd_era68.cbl)
- **Idioms & Capabilities**: Standardized `COPY`, standalone level-`77` elementary items, inter-program `CALL ... USING`, and `OCCURS ... ASCENDING KEY IS ... INDEXED BY ...` binary `SEARCH ALL`, paired with JSON -> `01` record hydration (`OP = 0009`) and SQL `INSERT ... VALUES` tuple parsing (`OP = 0016`).

### 6. `COBOL-74` (ANS X3.23-1974)
- **Copybook & Program**: [`copybooks/era/cobol74/csrd74.cpy`](../copybooks/era/cobol74/csrd74.cpy), [`cobol/era/cobol74/csrd_era74.cbl`](../cobol/era/cobol74/csrd_era74.cbl)
- **Idioms & Capabilities**: Exercises `INSPECT ... TALLYING`, `UNSTRING ... DELIMITED BY`, `STRING ... WITH POINTER`, `OCCURS 1 TO N TIMES DEPENDING ON`, and packed `COMP-3` financial ledger records serialized to JSON and IBM Db2 SQL `INSERT` statements.

### 7. `COBOL-85` (ANS X3.23-1985)
- **Copybook & Program**: [`copybooks/era/cobol85/csrd85.cpy`](../copybooks/era/cobol85/csrd85.cpy), [`cobol/era/cobol85/csrd_era85.cbl`](../cobol/era/cobol85/csrd_era85.cbl)
- **Compiler Invocation**: `cobc -x -static -fixed -conf=config/dialects/cobol85.conf -Wall -Wextra -Werror`
- **Idioms & Capabilities**: Structured programming with `END-IF`, `END-CALL`, `END-EVALUATE`, `EVALUATE TRUE WHEN <88-cond>`, and reference modification (`CSRD-CA-OUT-BUF (1:6)`), verified with zero warnings under `-Wall -Wextra -Werror`.

---

## Era III: ISO Modern Standards (`2002`–`2023`) & Enterprise Profiles

### 8. `COBOL-2002` (ISO/IEC 1989:2002)
- **Copybook & Program**: [`copybooks/era/cobol2002/csrd2002-typedefs.cpy`](../copybooks/era/cobol2002/csrd2002-typedefs.cpy), [`cobol/era/cobol2002/csrd_era2002.cbl`](../cobol/era/cobol2002/csrd_era2002.cbl)
- **Idioms & Capabilities**:
  - `IS TYPEDEF STRONG` type definitions (`CSRD2002-STATUS-T`, `CSRD2002-U32-T`, `CSRD2002-HDL-PTR-T`).
  - User-Defined Functions (`FUNCTION-ID. CSRD2002-IS-OK` registered in `REPOSITORY`).
  - `PIC N` / `UTF-16BE` national transcoding (`CSRD-CP-UTF16BE`).
  - Object-Oriented COBOL `CLASS-ID` definitions (`CsrdJson`, `CsrdRecordCodec`, `CsrdEnumCodec`, `CsrdSqlCodec`) and reflection parsing of `CLASS-ID ... OBJECT` data divisions (`CSRD-TI-FLAGS = 4`).

### 9. `COBOL-2014` (ISO/IEC 1989:2014)
- **Copybook & Program**: [`copybooks/era/cobol2014/csrd2014.cpy`](../copybooks/era/cobol2014/csrd2014.cpy), [`cobol/era/cobol2014/csrd_era2014.cbl`](../cobol/era/cobol2014/csrd_era2014.cbl)
- **Compiler Invocation**: `cobc -x -static -free -conf=config/dialects/cobol2014.conf -Wall -Wextra -Werror`
- **Idioms & Capabilities**: Free-format source (`>>SOURCE FORMAT IS FREE`), IEEE 754-2008 decimal floating-point (`FLOAT-DECIMAL-16`, `FLOAT-DECIMAL-34`), `FUNCTION TRIM`, 38-digit numeric literals, and direct C89 FFI calls (`BY VALUE SIZE 4`) for scalar arrays and PostgreSQL `ARRAY[...]` / `ON CONFLICT DO UPDATE` upserts.

### 10. `COBOL-2023` (ISO/IEC 1989:2023)
- **Copybook & Program**: [`copybooks/era/cobol2023/csrd2023.cpy`](../copybooks/era/cobol2023/csrd2023.cpy), [`cobol/era/cobol2023/csrd_era2023.cbl`](../cobol/era/cobol2023/csrd_era2023.cbl)
- **Idioms & Capabilities**: Native UTF-8 (`PIC U` / `CSRD-SCAL-UTF8` with RFC 3629 validation), conditional compilation (`>>IF`), and hybrid workflows combining native COBOL `JSON GENERATE` with `cobol-serde` Draft 2020-12 Schema validation (`CSRD-SCHEMA-VAL`), RFC 8785 JCS canonicalization (`CSRD-JSON-JCS`), level-`88` enum codecs, and connectionless SQL DML.

### 11. IBM Enterprise COBOL (`-std=ibm-strict`) & Micro Focus (`-std=mf-strict`)
- **Copybook & Library**: [`copybooks/fixed/cobol_serde_ibm.cpy`](../copybooks/fixed/cobol_serde_ibm.cpy), [`cobol/fixed/cobol_serde_lib.cbl`](../cobol/fixed/cobol_serde_lib.cbl)
- **CTest Gates**: `cobol_ibm_strict_syntax` and `cobol_mf_strict_syntax` verify strict 72-column Fixed-80 compliance (`-fixed -Wall -Wextra -Werror`) with zero GnuCOBOL-only extensions.

---

## Pure `USAGE DISPLAY` Dispatcher Opcode Reference (`CSRD-DISP-CA`)

| Opcode | Level-`88` Name | Inputs (`CSRD-DISP-CA`) | Outputs (`CSRD-DISP-CA`) |
| :---: | :--- | :--- | :--- |
| `0001` | `CSRD-OP-VERSION` | — | `OUT-BUF` = version string, `OUT-LEN` |
| `0002` | `CSRD-OP-JSON-PARSE` | `IN-BUF`, `IN-LEN` (`0`=trim) | `OUT-SLOT`, `OUT-GEN` (`HDL_VAL`) |
| `0003` | `CSRD-OP-JSON-SERIALIZE` | `HDL-SLOT`/`GEN`, `ARG1` = mode (`0..2`) | `OUT-BUF`, `OUT-LEN`, `TOTAL-LEN` |
| `0004` | `CSRD-OP-HANDLE-FREE` | `ARG1` = kind (`1..9`), `HDL-SLOT`/`GEN` | Vacates slot & frees handle |
| `0005` | `CSRD-OP-JSONPATH-STR` | `HDL-SLOT`/`GEN`, `IN-BUF` = JSONPath | `OUT-BUF`, `OUT-LEN` |
| `0006` | `CSRD-OP-PTR-STR` | `HDL-SLOT`/`GEN`, `IN-BUF` = JSON Pointer | `OUT-BUF`, `OUT-LEN` |
| `0007` | `CSRD-OP-TYPE-PARSE` | `IN-BUF` = Copybook, `ARG1` = format | `OUT-SLOT`, `OUT-GEN` (`HDL_TYPE`) |
| `0008` | `CSRD-OP-REC-TO-JSON` | `HDL-SLOT`/`GEN`, `IN-BUF` = wire rec, `ARG1` = mode | `OUT-BUF` = JSON text |
| `0009` | `CSRD-OP-REC-FROM-JSON` | `HDL-SLOT`/`GEN`, `IN-BUF` = JSON text | `OUT-BUF` = wire rec, `OUT-LEN` |
| `0010` | `CSRD-OP-ENUM-FROM-CPY` | `IN-BUF` = Copybook, `OUT-BUF` = field, `ARG1` = case | `OUT-SLOT`, `OUT-GEN` (`HDL_ENUM`) |
| `0011` | `CSRD-OP-ENUM-TO-STR` | `HDL-SLOT`/`GEN`, `ARG1` = discriminant | `OUT-BUF` = wire string |
| `0012` | `CSRD-OP-ENUM-FROM-STR` | `HDL-SLOT`/`GEN`, `IN-BUF` = wire string | `ARG1`/`ARG1-SIGN` = discriminant |
| `0013` | `CSRD-OP-SQL-SCAL-LIT` | `IN-BUF` = bytes, `ARG1` = kind, `ARG2` = dialect | `OUT-BUF` = SQL literal |
| `0014` | `CSRD-OP-SQL-LIT-SCAL` | `IN-BUF` = SQL literal, `ARG1` = kind | `OUT-BUF` = wire bytes |
| `0015` | `CSRD-OP-SQL-REC-INS` | `HDL-SLOT`/`GEN`, `IN-BUF` = rec, `OUT-BUF` = table, `ARG1` = dialect | `OUT-BUF` = `INSERT INTO ...` |
| `0016` | `CSRD-OP-SQL-INS-REC` | `HDL-SLOT`/`GEN`, `IN-BUF` = `INSERT ... VALUES` | `OUT-BUF` = wire record |
| `0017` | `CSRD-OP-SQL-SARR-IN` | `IN-BUF` = array, `ARG1` = kind, `ARG2` = `(stride<<16)\|cnt` | `OUT-BUF` = `(v1, v2, ...)` |
| `0018` | `CSRD-OP-SQL-RARR-INS` | `HDL-SLOT`/`GEN`, `IN-BUF` = table rows, `OUT-BUF` = table, `ARG1` = dialect, `ARG2` = rows | `OUT-BUF` = multi-row `INSERT` |
| `0019` | `CSRD-OP-SLICE-APPEND` | `IN-BUF`, `IN-LEN` | Appends chunk to `>512` B input stage |
| `0020` | `CSRD-OP-SLICE-READ` | `SLICE-OFF` | Copies 512B slice of `>512` B output to `OUT-BUF` |
| `0021` | `CSRD-OP-RESET` | — | Frees all active legacy slots & staging buffers |

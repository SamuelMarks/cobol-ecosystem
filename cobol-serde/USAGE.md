# `cobol-serde` Usage Guide

This guide provides complete, copy-pasteable recipes across **Free-Format COBOL**, **Strict 72-Column Fixed-80 / IBM Enterprise COBOL**, and **Historical `COBOL-60`..`COBOL-85` Dialects** covering all four `cobol-serde` pillars.

---

## 1. Linking & Include Paths

### Free-Format (`cobc -free`)
```sh
cobc -x -static -free -Wall -Wextra -Werror -Wcall-params \
  -I copybooks/free \
  my_app.cbl build/cobol_modules/cobol_serde_lib_free.o \
  build/src/libcobol_serde_ffi.dylib -Wl,-rpath,@loader_path/build/src
```

### Strict Fixed-80 / IBM Enterprise (`cobc -fixed`)
```sh
cobc -x -static -fixed -Wall -Wextra -Werror -Wcolumn-overflow -Wcall-params \
  -I copybooks/fixed \
  my_fixed_app.cbl build/cobol_modules/cobol_serde_lib_fixed.o \
  build/src/libcobol_serde_ffi.dylib -Wl,-rpath,@loader_path/build/src
```
*(On Linux ELF, pass `-Q -Wl,--no-as-needed -Q build/src/libcobol_serde_ffi.so -Q -Wl,-rpath,'$ORIGIN'`.)*

---

## 2. Pillar 1: JSON DOM, Pointer, JSONPath, Patch, Schema & Push Stream

### 2.1 Free-Format Recipe (Parse, Schema Validate, JSONPath, RFC 6902 Patch, JCS)

See [`examples/free/quickstart_json_and_enum.cbl`](examples/free/quickstart_json_and_enum.cbl) and [`examples/free/streaming_push_and_jcs.cbl`](examples/free/streaming_push_and_jcs.cbl):

```cobol
>>SOURCE FORMAT IS FREE
IDENTIFICATION DIVISION.
PROGRAM-ID. JSON-RECIPE.
DATA DIVISION.
WORKING-STORAGE SECTION.
COPY "cobol_serde.cpy".
01 WS-DOC        PIC X(64) VALUE "{""b"":2,""a"":{""code"":""TX-9""}}".
01 WS-DOC-LEN    PIC 9(9) COMP-5 VALUE 64.
01 WS-TRIM       PIC S9(9) COMP-5 VALUE 1.
01 WS-PATH       PIC X(9) VALUE "$.a.code".
01 WS-PATH-LEN   PIC 9(9) COMP-5 VALUE 8.
01 WS-CHILD-HDL.
   05 WS-CH-TAG  PIC X(8) VALUE "CSRDVL01".
   05 WS-CH-SLOT PIC 9(9) COMP-5 VALUE 0.
   05 WS-CH-GEN  PIC 9(9) COMP-5 VALUE 0.
   05 WS-CH-PTR  USAGE POINTER VALUE NULL.
01 WS-OUT        PIC X(128) VALUE SPACES.
01 WS-CAP        PIC 9(9) COMP-5 VALUE 128.
01 WS-OLEN       PIC 9(9) COMP-5 VALUE 0.
PROCEDURE DIVISION.
MAIN-LOGIC.
    *> 1. Parse JSON document into CSRD-VAL-HDL
    CALL "CSRD-JSON-PARSE"
        USING WS-DOC WS-DOC-LEN WS-TRIM CSRD-VAL-HDL CSRD-ERROR
    END-CALL
    IF NOT CSRD-OK GO TO ERR-HANDLER END-IF

    *> 2. Query nested scalar with RFC 9535 JSONPath
    CALL "CSRD-PATH-GET"
        USING CSRD-VAL-HDL WS-PATH WS-PATH-LEN WS-CHILD-HDL CSRD-ERROR
    END-CALL
    CALL "CSRD-VAL-GET-STR"
        USING WS-CHILD-HDL WS-OUT WS-CAP WS-OLEN CSRD-ERROR
    END-CALL
    *> WS-OUT(1:4) = "TX-9"

    *> 3. Emit deterministic RFC 8785 JCS sorted-key canonical JSON
    CALL "CSRD-JSON-JCS"
        USING CSRD-VAL-HDL WS-OUT WS-CAP WS-OLEN CSRD-ERROR
    END-CALL
    *> WS-OUT(1:WS-OLEN) = {"a":{"code":"TX-9"},"b":2}

    CALL "CSRD-VAL-FREE" USING WS-CHILD-HDL CSRD-ERROR END-CALL
    CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
    GOBACK.
ERR-HANDLER.
    DISPLAY "ERR=" CSRD-ERR-CODE " LINE=" CSRD-ERR-LINE " MSG=" CSRD-ERR-MSG
    MOVE 1 TO RETURN-CODE
    GOBACK.
END PROGRAM JSON-RECIPE.
```

### 2.2 Non-Blocking Incremental Push Streaming
When reading chunked HTTP bodies or MQ frames:
1. `CALL "CSRD-PUSH-NEW" USING CSRD-PUSH-HDL CSRD-ERROR`
2. Repeat `CALL "CSRD-PUSH-FEED" USING CSRD-PUSH-HDL WS-CHUNK WS-CHUNK-LEN CSRD-ERROR` for each arrival (even 1 byte at a time across string/number boundaries).
3. `CALL "CSRD-PUSH-FINISH" USING CSRD-PUSH-HDL CSRD-VAL-HDL CSRD-ERROR` (returns `CSRD-ERR-PUSH-INCOMPLETE` if truncated).
4. `CALL "CSRD-PUSH-FREE" USING CSRD-PUSH-HDL CSRD-ERROR`.

---

## 3. Pillar 2: Record / `OCCURS` Array / `COMP-3` / EBCDIC <-> JSON, NDJSON & Form

See [`examples/free/record_and_array_json_form.cbl`](examples/free/record_and_array_json_form.cbl) and [`examples/fixed/record_and_array_json_form.cbl`](examples/fixed/record_and_array_json_form.cbl):

1. **Parse Copybook or `DCLGEN` once** into `CSRD-TYPE-HDL`:
   ```cobol
   CALL "CSRD-TYPE-PARSE"
       USING WS-CPY-SRC WS-CPY-LEN WS-FMT-FREE CSRD-WIRE-OPTS
             CSRD-TYPE-HDL CSRD-ERROR
   END-CALL
   ```
2. **Configure Wire Options (`01 CSRD-WIRE-OPTS`)**:
   - Codepage: `SET CSRD-CP-UTF8 TO TRUE` (default), `SET CSRD-CP-IBM037 TO TRUE` (z/OS MVS/Db2 EBCDIC), `SET CSRD-CP-IBM1047 TO TRUE`, `SET CSRD-CP-IBM1140 TO TRUE` (Euro), or `SET CSRD-CP-UTF16BE TO TRUE` (`PIC N`).
   - Naming case: `SET CSRD-CASE-SNAKE TO TRUE` (default `"txn_amt"`), `SET CSRD-CASE-CAMEL TO TRUE` (`"txnAmt"`), or `SET CSRD-CASE-PRESERVE TO TRUE`.
   - Rounding: `SET CSRD-ROUND-HALF-EVEN TO TRUE` or `SET CSRD-ROUND-EXACT TO TRUE` (fails with `CSRD-ERR-DECIMAL-INEXACT` on fractional loss).
3. **Single `01` Record <-> JSON & Form-Urlencoded**:
   - `CSRD-REC-TO-JSON` / `CSRD-REC-FR-JSON` (lossless `COMP-3` & Zoned Decimal!)
   - `CSRD-REC-TO-FORM` / `CSRD-REC-FR-FORM` (`txn_id=TX0100&txn_rt=5.25&amt=12345.67&st=A`)
   - `CSRD-REC-PATCH` (in-place RFC 7396 Merge Patch directly onto a `01` Working-Storage record!)
4. **Contiguous `OCCURS` Record Table <-> JSON Array & NDJSON**:
   - `CSRD-RARR-TO-JSON` / `CSRD-RARR-FR-JSON`
   - `CSRD-RARR-TO-NDJ` / `CSRD-RARR-FR-NDJ`

---

## 4. Pillar 3: Enum & Level-`88` Conditions <-> Wire `str` / `int`

See [docs/ENUM_AND_88_SERDE.md](docs/ENUM_AND_88_SERDE.md) for full details:

- **Automatic Copybook Level-`88` Extraction**:
  ```cobol
  CALL "CSRD-ENUM-FR-CPY"
      USING WS-CPY WS-CPY-LEN WS-FIELD-NAME WS-FLEN
            WS-FMT-FREE WS-CASE-SNAKE CSRD-ENUM-HDL CSRD-ERROR
  END-CALL
  *> Inspect raw COBOL wire bytes -> wire string (e.g. 'S' -> "shipped")
  CALL "CSRD-ENUM-FLD-STR"
      USING CSRD-ENUM-HDL WS-ORD-ST WS-ONE CSRD-WIRE-OPTS
            WS-WIRE-STR WS-CAP WS-OLEN CSRD-ERROR
  END-CALL
  *> Hydrate wire string -> raw COBOL wire bytes ("shipped" -> 'S')
  CALL "CSRD-ENUM-STR-FLD"
      USING CSRD-ENUM-HDL WS-WIRE-STR WS-OLEN CSRD-WIRE-OPTS
            WS-ORD-ST WS-ONE CSRD-ERROR
  END-CALL
  ```
- **Imperative Custom Enum + Aliases + `@cdd(other)` Fallback**:
  Use `CSRD-ENUM-NEW`, `CSRD-ENUM-ADD` (setting `LS-OTHER = 1` on a catch-all variant), `CSRD-ENUM-ALIAS`, `CSRD-ENUM-TO-STR`, `CSRD-ENUM-FR-STR`, and `CSRD-ENUM-ARR-JSN` / `CSRD-ENUM-JSN-ARR`.

---

## 5. Pillar 4: Connectionless Multi-Dialect SQL Serde (All 4 Shapes)

See [`examples/free/sql_serde_all_shapes.cbl`](examples/free/sql_serde_all_shapes.cbl) and [docs/SQL_AND_RECORD_SERDE.md](docs/SQL_AND_RECORD_SERDE.md):

| Data Shape | Serialization Subprograms | Deserialization / Hydration Subprograms |
| :--- | :--- | :--- |
| **1. Scalar** | `CSRD-SQL-SCAL-LIT` (dialect-escaped `'...'`, `BX'...'`, `COMP-3` decimal, `NULL`) | `CSRD-SQL-LIT-SCAL` (SQL literal -> COBOL bytes), `CSRD-SQL-ROW-SCAL` (`sql_row_t` col -> COBOL bytes) |
| **2. Array of Scalar (`OCCURS`)** | `CSRD-SQL-SARR-IN` (`WHERE col IN (...)` + optional `CSRD-PARAMS-HDL`), `CSRD-SQL-SARR-PGA` (`ARRAY[...]` / `'{...}'`) | `CSRD-SQL-PGA-SARR` (`ARRAY[...]` -> `OCCURS` array), `CSRD-SQL-RSET-SAR` (`sql_rowset_t` column -> `OCCURS` array) |
| **3. Single `01` Record** | `CSRD-SQL-TO-DDL`, `CSRD-SQL-REC-INS`, `CSRD-SQL-REC-UPS`, `CSRD-SQL-REC-UPD`, `CSRD-SQL-REC-SEL`, `CSRD-SQL-REC-ROW` | `CSRD-SQL-DDL-CPY` (`CREATE TABLE` -> Copybook/`DCLGEN`), `CSRD-SQL-ROW-REC` (`sql_row_t` -> `01` record), `CSRD-SQL-INS-REC` (`INSERT ... VALUES` -> `01` record) |
| **4. Array of `01` Records (`OCCURS`)** | `CSRD-SQL-RARR-INS` (multi-row batch `INSERT`), `CSRD-SQL-RARR-RST` (`OCCURS` -> `sql_rowset_t`) | `CSRD-SQL-RST-RARR` (`sql_rowset_t` -> `OCCURS` table), `CSRD-SQL-VALS-RAR` (multi-row `VALUES` dump -> `OCCURS` table) |

---

## 6. Strict Fixed-80 IBM Enterprise Recipe (`-fixed -std=ibm-strict`)

```cobol
       IDENTIFICATION DIVISION.
       PROGRAM-ID. IBMFIXED.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde_ibm.cpy".
       01  WS-JSON                      PIC X(32)
           VALUE "{""status"":""ACTIVE""}".
       01  WS-LEN                       PIC 9(9) COMP-5 VALUE 32.
       01  WS-TRIM                      PIC S9(9) COMP-5 VALUE 1.
       PROCEDURE DIVISION.
       MAIN-PARA.
           CALL "CSRD-JSON-PARSE"
               USING WS-JSON WS-LEN WS-TRIM
                     CSRD-VAL-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
               MOVE 1 TO RETURN-CODE
               GOBACK
           END-IF
           CALL "CSRD-VAL-FREE"
               USING CSRD-VAL-HDL CSRD-ERROR
           END-CALL
           GOBACK.
       END PROGRAM IBMFIXED.
```

---

## 7. Legacy `COBOL-60`..`COBOL-85` `USAGE DISPLAY` Recipe

For compilers without `USAGE POINTER` (`COBOL-68`..`COBOL-85`), `COPY "cobol_serde_display_ca.cpy"` and dispatch opcodes `0001`..`0021` via `cobol_serde_display_dispatch` (see [`cobol/era/cobol85/csrd_era85.cbl`](cobol/era/cobol85/csrd_era85.cbl)):

```cobol
       WORKING-STORAGE SECTION.
       COPY "cobol_serde_display_ca.cpy".
       01  WS-RC                        PIC S9(9) COMP-5 VALUE 0.
       PROCEDURE DIVISION.
       MAIN-85.
           MOVE 0002 TO CSRD-CA-OPCODE
           MOVE 00000000 TO CSRD-CA-IN-LEN
           MOVE "{""acct"":""1985""}" TO CSRD-CA-IN-BUF
           CALL "cobol_serde_display_dispatch"
               USING CSRD-DISP-CA RETURNING WS-RC
           END-CALL
           MOVE CSRD-CA-OUT-SLOT TO CSRD-CA-HDL-SLOT
           MOVE CSRD-CA-OUT-GEN TO CSRD-CA-HDL-GEN
           MOVE 0006 TO CSRD-CA-OPCODE
           MOVE "/acct" TO CSRD-CA-IN-BUF
           CALL "cobol_serde_display_dispatch"
               USING CSRD-DISP-CA RETURNING WS-RC
           END-CALL
           *> CSRD-CA-OUT-BUF(1:4) now contains "1985"
           MOVE 0021 TO CSRD-CA-OPCODE
           CALL "cobol_serde_display_dispatch"
               USING CSRD-DISP-CA RETURNING WS-RC
           END-CALL
           STOP RUN.
```

For strict `COBOL-60`..`COBOL-65` `COMMON` storage `PERFORM` usage, see [`cobol/era/cobol60/csrd_era60.cbl`](cobol/era/cobol60/csrd_era60.cbl) and [docs/DIALECTS.md](docs/DIALECTS.md).

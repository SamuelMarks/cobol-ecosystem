      * @file cobol_serde_errors.cpy
      * @module cobol_serde_copybooks
      * @brief Single unified error envelope 01 CSRD-ERROR and
      * exhaustive level-88
      * condition names matching cobol_serde_error_t (0..32) 1:1.

      * @record CSRD-ERROR Unified strongly-typed error envelope for all
      * CSRD-* APIs.
       01 CSRD-ERROR.
      * @field CSRD-ERR-TAG 8-byte envelope magic tag ("CSRDER01").
           05 CSRD-ERR-TAG PIC X(8) VALUE "CSRDER01".
      * @field CSRD-ERR-TAG-VALID True when CSRD-ERROR envelope is
      * initialized.
           88 CSRD-ERR-TAG-VALID             VALUE "CSRDER01".
      * @field CSRD-ERR-CODE Unified status code (0 = CSRD-OK, 1..32 =
      * errors).
           05 CSRD-ERR-CODE PIC S9(9) COMP-5 VALUE 0.
      * @field CSRD-OK Operation succeeded (COBOL_SERDE_OK = 0).
           88 CSRD-OK                        VALUE 0.
      * @field CSRD-ERR-MEMORY Heap allocation failure (1).
           88 CSRD-ERR-MEMORY                VALUE 1.
      * @field CSRD-ERR-INVALID-ARG Invalid argument value or
      * combination (2).
           88 CSRD-ERR-INVALID-ARG           VALUE 2.
      * @field CSRD-ERR-IO File or stream I/O failure (3).
           88 CSRD-ERR-IO                    VALUE 3.
      * @field CSRD-ERR-SYSTEM Operating-system or runtime failure (4).
           88 CSRD-ERR-SYSTEM                VALUE 4.
      * @field CSRD-ERR-NOT-FOUND Key, path, column, or file not found
      * (5).
           88 CSRD-ERR-NOT-FOUND             VALUE 5.
      * @field CSRD-ERR-PARSE Malformed JSON or wire input syntax (6).
           88 CSRD-ERR-PARSE                 VALUE 6.
      * @field CSRD-ERR-NOT-SUPPORTED Unsupported feature or combination
      * (7).
           88 CSRD-ERR-NOT-SUPPORTED         VALUE 7.
      * @field CSRD-ERR-TYPE-MISMATCH Unexpected JSON, SQL, or field
      * kind (8).
           88 CSRD-ERR-TYPE-MISMATCH         VALUE 8.
      * @field CSRD-ERR-OUT-OF-BOUNDS Index >= container or slice count
      * (9).
           88 CSRD-ERR-OUT-OF-BOUNDS         VALUE 9.
      * @field CSRD-ERR-DUP-KEY Duplicate JSON object key or variant
      * (10).
           88 CSRD-ERR-DUP-KEY               VALUE 10.
      * @field CSRD-ERR-DEPTH-LIMIT Container nesting exceeds max_depth
      * (11).
           88 CSRD-ERR-DEPTH-LIMIT           VALUE 11.
      * @field CSRD-ERR-SCHEMA-INVALID JSON Schema Draft 2020-12
      * violation (12).
           88 CSRD-ERR-SCHEMA-INVALID        VALUE 12.
      * @field CSRD-ERR-PATCH-FAILED RFC 6902 JSON Patch test/target
      * failed (13).
           88 CSRD-ERR-PATCH-FAILED          VALUE 13.
      * @field CSRD-ERR-POINTER-SYNTAX Malformed RFC 6901 JSON Pointer
      * (14).
           88 CSRD-ERR-POINTER-SYNTAX        VALUE 14.
      * @field CSRD-ERR-JSONPATH-SYNTAX Malformed RFC 9535 JSONPath
      * query (15).
           88 CSRD-ERR-JSONPATH-SYNTAX       VALUE 15.
      * @field CSRD-ERR-PUSH-INCOMPLETE Push parser finalized
      * prematurely (16).
           88 CSRD-ERR-PUSH-INCOMPLETE       VALUE 16.
      * @field CSRD-ERR-NUMERIC-OVERFLOW Integer or 38-digit range
      * overflow (17).
           88 CSRD-ERR-NUMERIC-OVERFLOW      VALUE 17.
      * @field CSRD-ERR-DECIMAL-SYNTAX Invalid decimal, COMP-3, or Zoned
      * BCD (18).
           88 CSRD-ERR-DECIMAL-SYNTAX        VALUE 18.
      * @field CSRD-ERR-DECIMAL-INEXACT Rounding loss under exact mode
      * (19).
           88 CSRD-ERR-DECIMAL-INEXACT       VALUE 19.
      * @field CSRD-ERR-CODEPAGE Invalid UTF-8, UTF-16, or EBCDIC byte
      * (20).
           88 CSRD-ERR-CODEPAGE              VALUE 20.
      * @field CSRD-ERR-TYPE-DEF-SYNTAX Malformed Copybook or DDL syntax
      * (21).
           88 CSRD-ERR-TYPE-DEF-SYNTAX       VALUE 21.
      * @field CSRD-ERR-ENUM-UNKNOWN Unknown enum wire value or 88
      * domain (22).
           88 CSRD-ERR-ENUM-UNKNOWN          VALUE 22.
      * @field CSRD-ERR-SQL-SYNTAX Malformed SQL literal, VALUES, or
      * ARRAY (23).
           88 CSRD-ERR-SQL-SYNTAX            VALUE 23.
      * @field CSRD-ERR-FORM-SYNTAX Malformed x-www-form-urlencoded
      * input (24).
           88 CSRD-ERR-FORM-SYNTAX           VALUE 24.
      * @field CSRD-ERR-NULL-VALUE Non-nullable field hydrated from NULL
      * (25).
           88 CSRD-ERR-NULL-VALUE            VALUE 25.
      * @field CSRD-ERR-NULL-POINTER Required C pointer argument was
      * NULL (26).
           88 CSRD-ERR-NULL-POINTER          VALUE 26.
      * @field CSRD-ERR-INVALID-HANDLE NULL or wrong magic-tag handle
      * (27).
           88 CSRD-ERR-INVALID-HANDLE        VALUE 27.
      * @field CSRD-ERR-STALE-HANDLE Freed, stale generation, or
      * borrowed (28).
           88 CSRD-ERR-STALE-HANDLE          VALUE 28.
      * @field CSRD-ERR-TRUNCATION Output buffer smaller than payload
      * (29).
           88 CSRD-ERR-TRUNCATION            VALUE 29.
      * @field CSRD-ERR-BUFFER-TOO-SMALL Record buffer smaller than UDT
      * (30).
           88 CSRD-ERR-BUFFER-TOO-SMALL      VALUE 30.
      * @field CSRD-ERR-REGISTRY-FULL 256-slot legacy handle table full
      * (31).
           88 CSRD-ERR-REGISTRY-FULL         VALUE 31.
      * @field CSRD-ERR-INVALID-OPCODE Unknown legacy COMMAREA opcode
      * (32).
           88 CSRD-ERR-INVALID-OPCODE        VALUE 32.
      * @field CSRD-ERR-LINE 1-based line number for parse errors (0 if
      * N/A).
           05 CSRD-ERR-LINE                     PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-ERR-COL 1-based column number for parse errors (0 if
      * N/A).
           05 CSRD-ERR-COL                      PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-ERR-OFFSET 0-based byte offset for parse errors (0
      * if N/A).
           05 CSRD-ERR-OFFSET                   PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-ERR-DETAIL-LEN Optional offending token length.
           05 CSRD-ERR-DETAIL-LEN               PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-ERR-OP Subprogram name that produced the status.
           05 CSRD-ERR-OP                       PIC X(32) VALUE SPACES.
      * @field CSRD-ERR-MSG Human-readable diagnostic string.
           05 CSRD-ERR-MSG                      PIC X(128) VALUE SPACES.

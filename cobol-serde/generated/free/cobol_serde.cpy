      *> @file cobol_serde.cpy
      *> @brief Auto-generated Dual Fixed/Free COBOL ABI Copybook.
      *> @module COBOL-SERDE
      *> @details Byte-exact C ABI constants, enums, and records.
      *> @record CDD-FFI-ABI-READY Sentinel ABI readiness constant.
       01 CDD-FFI-ABI-READY CONSTANT AS 1.

      *> | Maximum base-10 digits representable in
      *> | cobol_serde_decimal_t.
      *> @record COBOL-SERDE-DECIMAL-MAX-DIGITS C ABI item.
       01 COBOL-SERDE-DECIMAL-MAX-DIGITS CONSTANT AS 38.

      *> | Fixed payload slice capacity inside cobol_serde_commarea_t.
      *> @record COBOL-SERDE-COMMAREA-BUF-CAP C ABI item.
       01 COBOL-SERDE-COMMAREA-BUF-CAP CONSTANT AS 512.

      *> | Exact byte size of cobol_serde_commarea_t.
      *> @record COBOL-SERDE-COMMAREA-BYTE-SIZE C ABI item.
       01 COBOL-SERDE-COMMAREA-BYTE-SIZE CONSTANT AS 1088.

      *> | Exact byte size of pure ASCII USAGE DISPLAY communication
      *> | area.
      *> @record COBOL-SERDE-DISPLAY-CA-BYT-A58 C ABI item.
       01 COBOL-SERDE-DISPLAY-CA-BYT-A58 CONSTANT AS 1152.

      *> | Maximum concurrent slots per handle kind in the legacy
      *> | registry.
      *> @record COBOL-SERDE-LEGACY-MAX-SLOTS C ABI item.
       01 COBOL-SERDE-LEGACY-MAX-SLOTS CONSTANT AS 256.

      *> | Library semantic version string.
      *> @record COBOL-SERDE-VERSION-STR C ABI item.
       01 COBOL-SERDE-VERSION-STR CONSTANT AS "0.1.0".

      *> | @brief Single unified error enumeration for all cobol-serde
      *> | operations.
      *> | Codes `0..7` align 1:1 with `cdd_c_error_t`, followed by
      *> | structured JSON,
      *> | decimal, codepage, Copybook, enum, SQL, form, handle, buffer,
      *> | and legacy
      *> | dispatcher error discriminants (`8..32`).
      *> | @brief Operation succeeded (`CDD_C_SUCCESS`).
      *> @record COBOL-SERDE-OK C ABI item.
       01 COBOL-SERDE-OK CONSTANT AS 0.
      *> | @brief Out of memory (`CDD_C_ERROR_MEMORY`).
      *> @record COBOL-SERDE-ERR-MEMORY C ABI item.
       01 COBOL-SERDE-ERR-MEMORY CONSTANT AS 1.
      *> | @brief Invalid argument passed to function
      *> | (`CDD_C_ERROR_INVALID_ARGUMENT`).
      *> @record COBOL-SERDE-ERR-INVALID-ARG C ABI item.
       01 COBOL-SERDE-ERR-INVALID-ARG CONSTANT AS 2.
      *> | @brief File or stream I/O failure (`CDD_C_ERROR_IO`).
      *> @record COBOL-SERDE-ERR-IO C ABI item.
       01 COBOL-SERDE-ERR-IO CONSTANT AS 3.
      *> | @brief System or OS-level failure (`CDD_C_ERROR_SYSTEM`).
      *> @record COBOL-SERDE-ERR-SYSTEM C ABI item.
       01 COBOL-SERDE-ERR-SYSTEM CONSTANT AS 4.
      *> | @brief Requested key, path, element, or column not found
      *> | (`CDD_C_ERROR_NOT_FOUND`).
      *> @record COBOL-SERDE-ERR-NOT-FOUND C ABI item.
       01 COBOL-SERDE-ERR-NOT-FOUND CONSTANT AS 5.
      *> | @brief Malformed JSON or input syntax (`CDD_C_ERROR_PARSE`).
      *> @record COBOL-SERDE-ERR-PARSE C ABI item.
       01 COBOL-SERDE-ERR-PARSE CONSTANT AS 6.
      *> | @brief Unsupported feature or selector
      *> | (`CDD_C_ERROR_NOT_SUPPORTED`).
      *> @record COBOL-SERDE-ERR-NOT-SUPPORTED C ABI item.
       01 COBOL-SERDE-ERR-NOT-SUPPORTED CONSTANT AS 7.
      *> | @brief Unexpected JSON, SQL, or field value kind.
      *> @record COBOL-SERDE-ERR-TYPE-MISMATCH C ABI item.
       01 COBOL-SERDE-ERR-TYPE-MISMATCH CONSTANT AS 8.
      *> | @brief Array, object member, row, or column index `>= count`.
      *> @record COBOL-SERDE-ERR-OUT-OF-BOUNDS C ABI item.
       01 COBOL-SERDE-ERR-OUT-OF-BOUNDS CONSTANT AS 9.
      *> | @brief Duplicate JSON object key or duplicate column/enum
      *> | variant.
      *> @record COBOL-SERDE-ERR-DUP-KEY C ABI item.
       01 COBOL-SERDE-ERR-DUP-KEY CONSTANT AS 10.
      *> | @brief Container nesting exceeds `max_depth`.
      *> @record COBOL-SERDE-ERR-DEPTH-LIMIT C ABI item.
       01 COBOL-SERDE-ERR-DEPTH-LIMIT CONSTANT AS 11.
      *> | @brief JSON Schema Draft 2020-12 or reflection constraint
      *> | violation.
      *> @record COBOL-SERDE-ERR-SCHEMA-INVALID C ABI item.
       01 COBOL-SERDE-ERR-SCHEMA-INVALID CONSTANT AS 12.
      *> | @brief RFC 6902 `test` operation mismatch or invalid patch
      *> | target.
      *> @record COBOL-SERDE-ERR-PATCH-FAILED C ABI item.
       01 COBOL-SERDE-ERR-PATCH-FAILED CONSTANT AS 13.
      *> | @brief Malformed RFC 6901 JSON Pointer syntax.
      *> @record COBOL-SERDE-ERR-POINTER-SYNTAX C ABI item.
       01 COBOL-SERDE-ERR-POINTER-SYNTAX CONSTANT AS 14.
      *> | @brief Malformed RFC 9535 JSONPath expression syntax.
      *> @record COBOL-SERDE-ERR-JSONPATH-S-700 C ABI item.
       01 COBOL-SERDE-ERR-JSONPATH-S-700 CONSTANT AS 15.
      *> | @brief Push parser finalized before a complete root JSON
      *> | value arrived.
      *> @record COBOL-SERDE-ERR-PUSH-INCOM-7D0 C ABI item.
       01 COBOL-SERDE-ERR-PUSH-INCOM-7D0 CONSTANT AS 16.
      *> | @brief 64-bit, 128-bit, or 38-digit decimal range/precision
      *> | overflow.
      *> @record COBOL-SERDE-ERR-NUMERIC-OV-BC1 C ABI item.
       01 COBOL-SERDE-ERR-NUMERIC-OV-BC1 CONSTANT AS 17.
      *> | @brief Malformed decimal literal or invalid `COMP-3` BCD /
      *> | Zoned byte.
      *> @record COBOL-SERDE-ERR-DECIMAL-SYNTAX C ABI item.
       01 COBOL-SERDE-ERR-DECIMAL-SYNTAX CONSTANT AS 18.
      *> | @brief Non-zero fractional digits discarded under
      *> | `ERROR_IF_INEXACT`.
      *> @record COBOL-SERDE-ERR-DECIMAL-IN-2C3 C ABI item.
       01 COBOL-SERDE-ERR-DECIMAL-IN-2C3 CONSTANT AS 19.
      *> | @brief Unmappable EBCDIC byte, unpaired UTF-16 surrogate, or
      *> | bad UTF-8.
      *> @record COBOL-SERDE-ERR-CODEPAGE C ABI item.
       01 COBOL-SERDE-ERR-CODEPAGE CONSTANT AS 20.
      *> | @brief Invalid COBOL Copybook, TYPEDEF, CLASS-ID, or DDL
      *> | descriptor
      *> | syntax.
      *> @record COBOL-SERDE-ERR-TYPE-DEF-S-E85 C ABI item.
       01 COBOL-SERDE-ERR-TYPE-DEF-S-E85 CONSTANT AS 21.
      *> | @brief Unknown enum wire string/integer or violated level-88
      *> | condition.
      *> @record COBOL-SERDE-ERR-ENUM-UNKNOWN C ABI item.
       01 COBOL-SERDE-ERR-ENUM-UNKNOWN CONSTANT AS 22.
      *> | @brief Malformed SQL literal, `VALUES` tuple, `ARRAY[...]`
      *> | text, or DDL.
      *> @record COBOL-SERDE-ERR-SQL-SYNTAX C ABI item.
       01 COBOL-SERDE-ERR-SQL-SYNTAX CONSTANT AS 23.
      *> | @brief Malformed `application/x-www-form-urlencoded`
      *> | percent-encoding.
      *> @record COBOL-SERDE-ERR-FORM-SYNTAX C ABI item.
       01 COBOL-SERDE-ERR-FORM-SYNTAX CONSTANT AS 24.
      *> | @brief Non-nullable COBOL scalar/field hydrated from JSON/SQL
      *> | `NULL`.
      *> @record COBOL-SERDE-ERR-NULL-VALUE C ABI item.
       01 COBOL-SERDE-ERR-NULL-VALUE CONSTANT AS 25.
      *> | @brief `NULL` passed for a required C pointer parameter.
      *> @record COBOL-SERDE-ERR-NULL-POINTER C ABI item.
       01 COBOL-SERDE-ERR-NULL-POINTER CONSTANT AS 26.
      *> | @brief `NULL`, uninitialized, or wrong magic-tag opaque
      *> | handle.
      *> @record COBOL-SERDE-ERR-INVALID-HANDLE C ABI item.
       01 COBOL-SERDE-ERR-INVALID-HANDLE CONSTANT AS 27.
      *> | @brief Generation mismatch (use-after-free) or
      *> | borrowed-handle free error.
      *> @record COBOL-SERDE-ERR-STALE-HANDLE C ABI item.
       01 COBOL-SERDE-ERR-STALE-HANDLE CONSTANT AS 28.
      *> | @brief Caller `PIC X` or `OCCURS` capacity smaller than
      *> | output length.
      *> @record COBOL-SERDE-ERR-TRUNCATION C ABI item.
       01 COBOL-SERDE-ERR-TRUNCATION CONSTANT AS 29.
      *> | @brief Destination wire record buffer smaller than record
      *> | byte length.
      *> @record COBOL-SERDE-ERR-BUFFER-TOO-CF1 C ABI item.
       01 COBOL-SERDE-ERR-BUFFER-TOO-CF1 CONSTANT AS 30.
      *> | @brief Legacy 256-slot handle registry exhausted.
      *> @record COBOL-SERDE-ERR-REGISTRY-FULL C ABI item.
       01 COBOL-SERDE-ERR-REGISTRY-FULL CONSTANT AS 31.
      *> | @brief Unknown `COMMAREA` or `DISPLAY` dispatcher operation
      *> | code.
      *> @record COBOL-SERDE-ERR-INVALID-OPCODE C ABI item.
       01 COBOL-SERDE-ERR-INVALID-OPCODE CONSTANT AS 32.
      *> @record COBOL-SERDE-ERROR-ITEM C ABI item.
       01 COBOL-SERDE-ERROR-ITEM USAGE BINARY-LONG SIGNED.
      *> @field IS-COBOL-SERDE-OK C ABI item.
          88 IS-COBOL-SERDE-OK VALUE 0.
      *> @field IS-COBOL-SERDE-ERR-MEMORY C ABI item.
          88 IS-COBOL-SERDE-ERR-MEMORY VALUE 1.
      *> @field IS-COBOL-SERDE-ERR-INVALID-ARG C ABI item.
          88 IS-COBOL-SERDE-ERR-INVALID-ARG VALUE 2.
      *> @field IS-COBOL-SERDE-ERR-IO C ABI item.
          88 IS-COBOL-SERDE-ERR-IO VALUE 3.
      *> @field IS-COBOL-SERDE-ERR-SYSTEM C ABI item.
          88 IS-COBOL-SERDE-ERR-SYSTEM VALUE 4.
      *> @field IS-COBOL-SERDE-ERR-NOT-FOUND C ABI item.
          88 IS-COBOL-SERDE-ERR-NOT-FOUND VALUE 5.
      *> @field IS-COBOL-SERDE-ERR-PARSE C ABI item.
          88 IS-COBOL-SERDE-ERR-PARSE VALUE 6.
      *> @field IS-COBOL-SERDE-ERR-NOT-SUP-8E8 C ABI item.
          88 IS-COBOL-SERDE-ERR-NOT-SUP-8E8 VALUE 7.
      *> @field IS-COBOL-SERDE-ERR-TYPE-MI-842 C ABI item.
          88 IS-COBOL-SERDE-ERR-TYPE-MI-842 VALUE 8.
      *> @field IS-COBOL-SERDE-ERR-OUT-OF-2B3 C ABI item.
          88 IS-COBOL-SERDE-ERR-OUT-OF-2B3 VALUE 9.
      *> @field IS-COBOL-SERDE-ERR-DUP-KEY C ABI item.
          88 IS-COBOL-SERDE-ERR-DUP-KEY VALUE 10.
      *> @field IS-COBOL-SERDE-ERR-DEPTH-LIMIT C ABI item.
          88 IS-COBOL-SERDE-ERR-DEPTH-LIMIT VALUE 11.
      *> @field IS-COBOL-SERDE-ERR-SCHEMA-EB5 C ABI item.
          88 IS-COBOL-SERDE-ERR-SCHEMA-EB5 VALUE 12.
      *> @field IS-COBOL-SERDE-ERR-PATCH-F-7C4 C ABI item.
          88 IS-COBOL-SERDE-ERR-PATCH-F-7C4 VALUE 13.
      *> @field IS-COBOL-SERDE-ERR-POINTER-115 C ABI item.
          88 IS-COBOL-SERDE-ERR-POINTER-115 VALUE 14.
      *> @field IS-COBOL-SERDE-ERR-JSONPAT-700 C ABI item.
          88 IS-COBOL-SERDE-ERR-JSONPAT-700 VALUE 15.
      *> @field IS-COBOL-SERDE-ERR-PUSH-IN-7D0 C ABI item.
          88 IS-COBOL-SERDE-ERR-PUSH-IN-7D0 VALUE 16.
      *> @field IS-COBOL-SERDE-ERR-NUMERIC-BC1 C ABI item.
          88 IS-COBOL-SERDE-ERR-NUMERIC-BC1 VALUE 17.
      *> @field IS-COBOL-SERDE-ERR-DECIMAL-DC6 C ABI item.
          88 IS-COBOL-SERDE-ERR-DECIMAL-DC6 VALUE 18.
      *> @field IS-COBOL-SERDE-ERR-DECIMAL-2C3 C ABI item.
          88 IS-COBOL-SERDE-ERR-DECIMAL-2C3 VALUE 19.
      *> @field IS-COBOL-SERDE-ERR-CODEPAGE C ABI item.
          88 IS-COBOL-SERDE-ERR-CODEPAGE VALUE 20.
      *> @field IS-COBOL-SERDE-ERR-TYPE-DE-E85 C ABI item.
          88 IS-COBOL-SERDE-ERR-TYPE-DE-E85 VALUE 21.
      *> @field IS-COBOL-SERDE-ERR-ENUM-UN-370 C ABI item.
          88 IS-COBOL-SERDE-ERR-ENUM-UN-370 VALUE 22.
      *> @field IS-COBOL-SERDE-ERR-SQL-SYNTAX C ABI item.
          88 IS-COBOL-SERDE-ERR-SQL-SYNTAX VALUE 23.
      *> @field IS-COBOL-SERDE-ERR-FORM-SYNTAX C ABI item.
          88 IS-COBOL-SERDE-ERR-FORM-SYNTAX VALUE 24.
      *> @field IS-COBOL-SERDE-ERR-NULL-VALUE C ABI item.
          88 IS-COBOL-SERDE-ERR-NULL-VALUE VALUE 25.
      *> @field IS-COBOL-SERDE-ERR-NULL-PO-235 C ABI item.
          88 IS-COBOL-SERDE-ERR-NULL-PO-235 VALUE 26.
      *> @field IS-COBOL-SERDE-ERR-INVALID-5B6 C ABI item.
          88 IS-COBOL-SERDE-ERR-INVALID-5B6 VALUE 27.
      *> @field IS-COBOL-SERDE-ERR-STALE-H-4F8 C ABI item.
          88 IS-COBOL-SERDE-ERR-STALE-H-4F8 VALUE 28.
      *> @field IS-COBOL-SERDE-ERR-TRUNCATION C ABI item.
          88 IS-COBOL-SERDE-ERR-TRUNCATION VALUE 29.
      *> @field IS-COBOL-SERDE-ERR-BUFFER-CF1 C ABI item.
          88 IS-COBOL-SERDE-ERR-BUFFER-CF1 VALUE 30.
      *> @field IS-COBOL-SERDE-ERR-REGISTR-9D3 C ABI item.
          88 IS-COBOL-SERDE-ERR-REGISTR-9D3 VALUE 31.
      *> @field IS-COBOL-SERDE-ERR-INVALID-CC0 C ABI item.
          88 IS-COBOL-SERDE-ERR-INVALID-CC0 VALUE 32.

      *> @record COBOL-SERDE-VAL-HANDLE C ABI item.
       01 COBOL-SERDE-VAL-HANDLE USAGE POINTER.

      *> @record COBOL-SERDE-OBJ-HANDLE C ABI item.
       01 COBOL-SERDE-OBJ-HANDLE USAGE POINTER.

      *> @record COBOL-SERDE-ARR-HANDLE C ABI item.
       01 COBOL-SERDE-ARR-HANDLE USAGE POINTER.

      *> @record COBOL-SERDE-PUSH-HANDLE C ABI item.
       01 COBOL-SERDE-PUSH-HANDLE USAGE POINTER.

      *> @record COBOL-SERDE-TYPE-HANDLE C ABI item.
       01 COBOL-SERDE-TYPE-HANDLE USAGE POINTER.

      *> @record COBOL-SERDE-ENUM-HANDLE C ABI item.
       01 COBOL-SERDE-ENUM-HANDLE USAGE POINTER.

      *> @record COBOL-SERDE-SQL-ROW-HANDLE C ABI item.
       01 COBOL-SERDE-SQL-ROW-HANDLE USAGE POINTER.

      *> @record COBOL-SERDE-SQL-ROWSET-HANDLE C ABI item.
       01 COBOL-SERDE-SQL-ROWSET-HANDLE USAGE POINTER.

      *> @record COBOL-SERDE-SQL-PARAMS-HANDLE C ABI item.
       01 COBOL-SERDE-SQL-PARAMS-HANDLE USAGE POINTER.

      *> | @brief JSON DOM value kind enumeration (1:1 with
      *> | `JSON_Value_Type`).
      *> | @brief Invalid / uninitialized JSON value.
      *> @record COBOL-SERDE-JSON-ERROR C ABI item.
       01 COBOL-SERDE-JSON-ERROR CONSTANT AS -1.
      *> | @brief JSON `null` literal.
      *> @record COBOL-SERDE-JSON-NULL C ABI item.
       01 COBOL-SERDE-JSON-NULL CONSTANT AS 1.
      *> | @brief JSON UTF-8 string value.
      *> @record COBOL-SERDE-JSON-STRING C ABI item.
       01 COBOL-SERDE-JSON-STRING CONSTANT AS 2.
      *> | @brief JSON numeric value
      *> | (`f64`/`i64`/`u64`/`i128`/`u128`/`decimal`).
      *> @record COBOL-SERDE-JSON-NUMBER C ABI item.
       01 COBOL-SERDE-JSON-NUMBER CONSTANT AS 3.
      *> | @brief JSON key-value object container.
      *> @record COBOL-SERDE-JSON-OBJECT C ABI item.
       01 COBOL-SERDE-JSON-OBJECT CONSTANT AS 4.
      *> | @brief JSON ordered array container.
      *> @record COBOL-SERDE-JSON-ARRAY C ABI item.
       01 COBOL-SERDE-JSON-ARRAY CONSTANT AS 5.
      *> | @brief JSON `true` or `false` boolean value.
      *> @record COBOL-SERDE-JSON-BOOLEAN C ABI item.
       01 COBOL-SERDE-JSON-BOOLEAN CONSTANT AS 6.
      *> @record COBOL-SERDE-JSON-TYPE-ITEM C ABI item.
       01 COBOL-SERDE-JSON-TYPE-ITEM USAGE BINARY-LONG SIGNED.
      *> @field IS-COBOL-SERDE-JSON-ERROR C ABI item.
          88 IS-COBOL-SERDE-JSON-ERROR VALUE -1.
      *> @field IS-COBOL-SERDE-JSON-NULL C ABI item.
          88 IS-COBOL-SERDE-JSON-NULL VALUE 1.
      *> @field IS-COBOL-SERDE-JSON-STRING C ABI item.
          88 IS-COBOL-SERDE-JSON-STRING VALUE 2.
      *> @field IS-COBOL-SERDE-JSON-NUMBER C ABI item.
          88 IS-COBOL-SERDE-JSON-NUMBER VALUE 3.
      *> @field IS-COBOL-SERDE-JSON-OBJECT C ABI item.
          88 IS-COBOL-SERDE-JSON-OBJECT VALUE 4.
      *> @field IS-COBOL-SERDE-JSON-ARRAY C ABI item.
          88 IS-COBOL-SERDE-JSON-ARRAY VALUE 5.
      *> @field IS-COBOL-SERDE-JSON-BOOLEAN C ABI item.
          88 IS-COBOL-SERDE-JSON-BOOLEAN VALUE 6.

      *> | @brief JSON output formatting modes.
      *> | @brief Compact single-line RFC 8259 JSON without whitespace.
      *> @record COBOL-SERDE-SER-COMPACT C ABI item.
       01 COBOL-SERDE-SER-COMPACT CONSTANT AS 0.
      *> | @brief Pretty-printed human-readable indented JSON.
      *> @record COBOL-SERDE-SER-PRETTY C ABI item.
       01 COBOL-SERDE-SER-PRETTY CONSTANT AS 1.
      *> | @brief RFC 8785 JSON Canonicalization Scheme (JCS) sorted-key
      *> | output.
      *> @record COBOL-SERDE-SER-CANONICAL-JCS C ABI item.
       01 COBOL-SERDE-SER-CANONICAL-JCS CONSTANT AS 2.
      *> @record COBOL-SERDE-SER-MODE-ITEM C ABI item.
       01 COBOL-SERDE-SER-MODE-ITEM USAGE BINARY-LONG SIGNED.
      *> @field IS-COBOL-SERDE-SER-COMPACT C ABI item.
          88 IS-COBOL-SERDE-SER-COMPACT VALUE 0.
      *> @field IS-COBOL-SERDE-SER-PRETTY C ABI item.
          88 IS-COBOL-SERDE-SER-PRETTY VALUE 1.
      *> @field IS-COBOL-SERDE-SER-CANONIC-950 C ABI item.
          88 IS-COBOL-SERDE-SER-CANONIC-950 VALUE 2.

      *> | @brief Character encoding / IBM EBCDIC CCSID profiles.
      *> | @brief UTF-8 (`PIC U`, CCSID 1208).
      *> @record COBOL-SERDE-CP-UTF8 C ABI item.
       01 COBOL-SERDE-CP-UTF8 CONSTANT AS 0.
      *> | @brief 7-bit ASCII / ISO-8859-1 (`PIC X`, CCSID 367/819).
      *> @record COBOL-SERDE-CP-ASCII C ABI item.
       01 COBOL-SERDE-CP-ASCII CONSTANT AS 1.
      *> | @brief US/Canada z/OS MVS & Db2 EBCDIC (CCSID 37).
      *> @record COBOL-SERDE-CP-IBM037 C ABI item.
       01 COBOL-SERDE-CP-IBM037 CONSTANT AS 2.
      *> | @brief z/OS USS C/COBOL Open Systems EBCDIC (CCSID 1047).
      *> @record COBOL-SERDE-CP-IBM1047 C ABI item.
       01 COBOL-SERDE-CP-IBM1047 CONSTANT AS 3.
      *> | @brief International Multinational EBCDIC (CCSID 500).
      *> @record COBOL-SERDE-CP-IBM500 C ABI item.
       01 COBOL-SERDE-CP-IBM500 CONSTANT AS 4.
      *> | @brief US/Canada EBCDIC with Euro `U+20AC` at `0x9F` (CCSID
      *> | 1140).
      *> @record COBOL-SERDE-CP-IBM1140 C ABI item.
       01 COBOL-SERDE-CP-IBM1140 CONSTANT AS 5.
      *> | @brief Big-endian UTF-16 (`PIC N` / `USAGE NATIONAL` z/OS
      *> | default).
      *> @record COBOL-SERDE-CP-UTF16-BE C ABI item.
       01 COBOL-SERDE-CP-UTF16-BE CONSTANT AS 6.
      *> | @brief Little-endian UTF-16 (`PIC N` on x86/ARM little-endian
      *> | hosts).
      *> @record COBOL-SERDE-CP-UTF16-LE C ABI item.
       01 COBOL-SERDE-CP-UTF16-LE CONSTANT AS 7.
      *> @record COBOL-SERDE-CODEPAGE-ITEM C ABI item.
       01 COBOL-SERDE-CODEPAGE-ITEM USAGE BINARY-LONG SIGNED.
      *> @field IS-COBOL-SERDE-CP-UTF8 C ABI item.
          88 IS-COBOL-SERDE-CP-UTF8 VALUE 0.
      *> @field IS-COBOL-SERDE-CP-ASCII C ABI item.
          88 IS-COBOL-SERDE-CP-ASCII VALUE 1.
      *> @field IS-COBOL-SERDE-CP-IBM037 C ABI item.
          88 IS-COBOL-SERDE-CP-IBM037 VALUE 2.
      *> @field IS-COBOL-SERDE-CP-IBM1047 C ABI item.
          88 IS-COBOL-SERDE-CP-IBM1047 VALUE 3.
      *> @field IS-COBOL-SERDE-CP-IBM500 C ABI item.
          88 IS-COBOL-SERDE-CP-IBM500 VALUE 4.
      *> @field IS-COBOL-SERDE-CP-IBM1140 C ABI item.
          88 IS-COBOL-SERDE-CP-IBM1140 VALUE 5.
      *> @field IS-COBOL-SERDE-CP-UTF16-BE C ABI item.
          88 IS-COBOL-SERDE-CP-UTF16-BE VALUE 6.
      *> @field IS-COBOL-SERDE-CP-UTF16-LE C ABI item.
          88 IS-COBOL-SERDE-CP-UTF16-LE VALUE 7.

      *> | @brief Rounding modes for 38-digit fixed-point decimal
      *> | rescaling.
      *> | @brief Truncate toward zero (standard COBOL default without
      *> | `ROUNDED`).
      *> @record COBOL-SERDE-ROUND-TRUNCATE C ABI item.
       01 COBOL-SERDE-ROUND-TRUNCATE CONSTANT AS 0.
      *> | @brief Round half away from zero (standard COBOL `ROUNDED`).
      *> @record COBOL-SERDE-ROUND-HALF-UP C ABI item.
       01 COBOL-SERDE-ROUND-HALF-UP CONSTANT AS 1.
      *> | @brief Round half to nearest even digit (Banker's / IEEE
      *> | 754-2008).
      *> @record COBOL-SERDE-ROUND-HALF-EVEN C ABI item.
       01 COBOL-SERDE-ROUND-HALF-EVEN CONSTANT AS 2.
      *> | @brief Fail with `COBOL_SERDE_ERR_DECIMAL_INEXACT` on
      *> | non-zero loss.
      *> @record COBOL-SERDE-ROUND-ERROR-IF-C83 C ABI item.
       01 COBOL-SERDE-ROUND-ERROR-IF-C83 CONSTANT AS 3.
      *> @record COBOL-SERDE-ROUND-MODE-ITEM C ABI item.
       01 COBOL-SERDE-ROUND-MODE-ITEM USAGE BINARY-LONG SIGNED.
      *> @field IS-COBOL-SERDE-ROUND-TRUNCATE C ABI item.
          88 IS-COBOL-SERDE-ROUND-TRUNCATE VALUE 0.
      *> @field IS-COBOL-SERDE-ROUND-HALF-UP C ABI item.
          88 IS-COBOL-SERDE-ROUND-HALF-UP VALUE 1.
      *> @field IS-COBOL-SERDE-ROUND-HALF-EVEN C ABI item.
          88 IS-COBOL-SERDE-ROUND-HALF-EVEN VALUE 2.
      *> @field IS-COBOL-SERDE-ROUND-ERROR-C83 C ABI item.
          88 IS-COBOL-SERDE-ROUND-ERROR-C83 VALUE 3.

      *> | @brief Identifier and enum wire naming case conventions.
      *> | @brief Preserve exact identifier spelling.
      *> @record COBOL-SERDE-CASE-PRESERVE C ABI item.
       01 COBOL-SERDE-CASE-PRESERVE CONSTANT AS 0.
      *> | @brief `camelCase` (`ACCT-BAL-AMT` -> `"acctBalAmt"`).
      *> @record COBOL-SERDE-CASE-CAMEL C ABI item.
       01 COBOL-SERDE-CASE-CAMEL CONSTANT AS 1.
      *> | @brief `PascalCase` (`ACCT-BAL-AMT` -> `"AcctBalAmt"`).
      *> @record COBOL-SERDE-CASE-PASCAL C ABI item.
       01 COBOL-SERDE-CASE-PASCAL CONSTANT AS 2.
      *> | @brief `snake_case` (`ACCT-BAL-AMT` -> `"acct_bal_amt"`).
      *> @record COBOL-SERDE-CASE-SNAKE C ABI item.
       01 COBOL-SERDE-CASE-SNAKE CONSTANT AS 3.
      *> | @brief `SCREAMING_SNAKE_CASE` (`ACCT-BAL-AMT` ->
      *> | `"ACCT_BAL_AMT"`).
      *> @record COBOL-SERDE-CASE-SCREAMING-6A4 C ABI item.
       01 COBOL-SERDE-CASE-SCREAMING-6A4 CONSTANT AS 4.
      *> | @brief `kebab-case` (`ACCT-BAL-AMT` -> `"acct-bal-amt"`).
      *> @record COBOL-SERDE-CASE-KEBAB C ABI item.
       01 COBOL-SERDE-CASE-KEBAB CONSTANT AS 5.
      *> | @brief `COBOL-HYPHEN-CASE` (`acct_bal_amt` ->
      *> | `"ACCT-BAL-AMT"`).
      *> @record COBOL-SERDE-CASE-COBOL-HYPHEN C ABI item.
       01 COBOL-SERDE-CASE-COBOL-HYPHEN CONSTANT AS 6.
      *> @record COBOL-SERDE-CASE-STYLE-ITEM C ABI item.
       01 COBOL-SERDE-CASE-STYLE-ITEM USAGE BINARY-LONG SIGNED.
      *> @field IS-COBOL-SERDE-CASE-PRESERVE C ABI item.
          88 IS-COBOL-SERDE-CASE-PRESERVE VALUE 0.
      *> @field IS-COBOL-SERDE-CASE-CAMEL C ABI item.
          88 IS-COBOL-SERDE-CASE-CAMEL VALUE 1.
      *> @field IS-COBOL-SERDE-CASE-PASCAL C ABI item.
          88 IS-COBOL-SERDE-CASE-PASCAL VALUE 2.
      *> @field IS-COBOL-SERDE-CASE-SNAKE C ABI item.
          88 IS-COBOL-SERDE-CASE-SNAKE VALUE 3.
      *> @field IS-COBOL-SERDE-CASE-SCREAM-6A4 C ABI item.
          88 IS-COBOL-SERDE-CASE-SCREAM-6A4 VALUE 4.
      *> @field IS-COBOL-SERDE-CASE-KEBAB C ABI item.
          88 IS-COBOL-SERDE-CASE-KEBAB VALUE 5.
      *> @field IS-COBOL-SERDE-CASE-COBOL-EFC C ABI item.
          88 IS-COBOL-SERDE-CASE-COBOL-EFC VALUE 6.

      *> | @brief COBOL Copybook source column layout format.
      *> | @brief Auto-detect fixed 80-column vs. free format.
      *> @record COBOL-SERDE-CPY-AUTO C ABI item.
       01 COBOL-SERDE-CPY-AUTO CONSTANT AS 0.
      *> | @brief Strict 80-column fixed format (cols 7..72).
      *> @record COBOL-SERDE-CPY-FIXED C ABI item.
       01 COBOL-SERDE-CPY-FIXED CONSTANT AS 1.
      *> | @brief Free-format COBOL source.
      *> @record COBOL-SERDE-CPY-FREE C ABI item.
       01 COBOL-SERDE-CPY-FREE CONSTANT AS 2.
      *> @record COBOL-SERDE-CPY-FORMAT-ITEM C ABI item.
       01 COBOL-SERDE-CPY-FORMAT-ITEM USAGE BINARY-LONG SIGNED.
      *> @field IS-COBOL-SERDE-CPY-AUTO C ABI item.
          88 IS-COBOL-SERDE-CPY-AUTO VALUE 0.
      *> @field IS-COBOL-SERDE-CPY-FIXED C ABI item.
          88 IS-COBOL-SERDE-CPY-FIXED VALUE 1.
      *> @field IS-COBOL-SERDE-CPY-FREE C ABI item.
          88 IS-COBOL-SERDE-CPY-FREE VALUE 2.

      *> | @brief Standalone COBOL wire scalar storage kinds for JSON
      *> | and SQL codecs.
      *> | @brief Alphanumeric `PIC X(n)` (ASCII or EBCDIC per
      *> | `wire_opts`).
      *> @record COBOL-SERDE-SCALAR-STR C ABI item.
       01 COBOL-SERDE-SCALAR-STR CONSTANT AS 0.
      *> | @brief National UTF-16 `PIC N(n)` (`UTF16BE` or `UTF16LE`).
      *> @record COBOL-SERDE-SCALAR-NATIONAL C ABI item.
       01 COBOL-SERDE-SCALAR-NATIONAL CONSTANT AS 1.
      *> | @brief Strict RFC 3629 UTF-8 `PIC U(n)` (COBOL-2023).
      *> @record COBOL-SERDE-SCALAR-UTF8 C ABI item.
       01 COBOL-SERDE-SCALAR-UTF8 CONSTANT AS 2.
      *> | @brief Raw binary byte sequence (`BLOB` / hex).
      *> @record COBOL-SERDE-SCALAR-BLOB C ABI item.
       01 COBOL-SERDE-SCALAR-BLOB CONSTANT AS 3.
      *> | @brief Native 32-bit integer (`COMP-5` / `BINARY-LONG`).
      *> @record COBOL-SERDE-SCALAR-I32 C ABI item.
       01 COBOL-SERDE-SCALAR-I32 CONSTANT AS 4.
      *> | @brief Native 64-bit integer (`COMP-5` / `BINARY-DOUBLE`).
      *> @record COBOL-SERDE-SCALAR-I64 C ABI item.
       01 COBOL-SERDE-SCALAR-I64 CONSTANT AS 5.
      *> | @brief IEEE-754 64-bit double (`COMP-2` / `FLOAT-LONG`).
      *> @record COBOL-SERDE-SCALAR-F64 C ABI item.
       01 COBOL-SERDE-SCALAR-F64 CONSTANT AS 6.
      *> | @brief Packed BCD decimal `COMP-3` / `PACKED-DECIMAL`.
      *> @record COBOL-SERDE-SCALAR-COMP3 C ABI item.
       01 COBOL-SERDE-SCALAR-COMP3 CONSTANT AS 7.
      *> | @brief Zoned decimal `USAGE DISPLAY` (`PIC 9(p)V9(s)` / `PIC
      *> | S9`).
      *> @record COBOL-SERDE-SCALAR-ZONED C ABI item.
       01 COBOL-SERDE-SCALAR-ZONED CONSTANT AS 8.
      *> | @brief Boolean flag (`0` / non-zero or ASCII `0`/`1`).
      *> @record COBOL-SERDE-SCALAR-BOOL C ABI item.
       01 COBOL-SERDE-SCALAR-BOOL CONSTANT AS 9.
      *> | @brief Big-endian binary integer `USAGE COMP` / `COMP-4`
      *> | (2/4/8 bytes).
      *> @record COBOL-SERDE-SCALAR-COMP C ABI item.
       01 COBOL-SERDE-SCALAR-COMP CONSTANT AS 10.
      *> @record COBOL-SERDE-SCALAR-KIND-ITEM C ABI item.
       01 COBOL-SERDE-SCALAR-KIND-ITEM USAGE BINARY-LONG SIGNED.
      *> @field IS-COBOL-SERDE-SCALAR-STR C ABI item.
          88 IS-COBOL-SERDE-SCALAR-STR VALUE 0.
      *> @field IS-COBOL-SERDE-SCALAR-NATIONAL C ABI item.
          88 IS-COBOL-SERDE-SCALAR-NATIONAL VALUE 1.
      *> @field IS-COBOL-SERDE-SCALAR-UTF8 C ABI item.
          88 IS-COBOL-SERDE-SCALAR-UTF8 VALUE 2.
      *> @field IS-COBOL-SERDE-SCALAR-BLOB C ABI item.
          88 IS-COBOL-SERDE-SCALAR-BLOB VALUE 3.
      *> @field IS-COBOL-SERDE-SCALAR-I32 C ABI item.
          88 IS-COBOL-SERDE-SCALAR-I32 VALUE 4.
      *> @field IS-COBOL-SERDE-SCALAR-I64 C ABI item.
          88 IS-COBOL-SERDE-SCALAR-I64 VALUE 5.
      *> @field IS-COBOL-SERDE-SCALAR-F64 C ABI item.
          88 IS-COBOL-SERDE-SCALAR-F64 VALUE 6.
      *> @field IS-COBOL-SERDE-SCALAR-COMP3 C ABI item.
          88 IS-COBOL-SERDE-SCALAR-COMP3 VALUE 7.
      *> @field IS-COBOL-SERDE-SCALAR-ZONED C ABI item.
          88 IS-COBOL-SERDE-SCALAR-ZONED VALUE 8.
      *> @field IS-COBOL-SERDE-SCALAR-BOOL C ABI item.
          88 IS-COBOL-SERDE-SCALAR-BOOL VALUE 9.
      *> @field IS-COBOL-SERDE-SCALAR-COMP C ABI item.
          88 IS-COBOL-SERDE-SCALAR-COMP VALUE 10.

      *> | @brief Connectionless SQL dialect targets for DDL, literals,
      *> | and DML text.
      *> | @brief SQLite 3 (`?` / `:N` placeholders, `"ident"`, `ON
      *> | CONFLICT`).
      *> @record COBOL-SERDE-SQL-SQLITE C ABI item.
       01 COBOL-SERDE-SQL-SQLITE CONSTANT AS 0.
      *> | @brief PostgreSQL (`$1..$N`, `"ident"`, hex bytea,
      *> | `ARRAY[...]`).
      *> @record COBOL-SERDE-SQL-POSTGRES C ABI item.
       01 COBOL-SERDE-SQL-POSTGRES CONSTANT AS 1.
      *> | @brief MySQL / MariaDB (`?`, backtick-quoted ident, `ON
      *> | DUPLICATE KEY`).
      *> @record COBOL-SERDE-SQL-MYSQL C ABI item.
       01 COBOL-SERDE-SQL-MYSQL CONSTANT AS 2.
      *> | @brief IBM Db2 for z/OS & LUW (`?`, `"ident"`, `BX` hex,
      *> | `MERGE INTO`).
      *> @record COBOL-SERDE-SQL-DB2 C ABI item.
       01 COBOL-SERDE-SQL-DB2 CONSTANT AS 3.
      *> | @brief Generic ODBC 3.8 / T-SQL (`?`, `[ident]`, `0x..`).
      *> @record COBOL-SERDE-SQL-ODBC C ABI item.
       01 COBOL-SERDE-SQL-ODBC CONSTANT AS 4.
      *> | @brief Strict ISO/IEC 9075 ANSI SQL (`?`, `"ident"`, `X`
      *> | hex).
      *> @record COBOL-SERDE-SQL-ANSI C ABI item.
       01 COBOL-SERDE-SQL-ANSI CONSTANT AS 5.
      *> @record COBOL-SERDE-SQL-DIALECT-ITEM C ABI item.
       01 COBOL-SERDE-SQL-DIALECT-ITEM USAGE BINARY-LONG SIGNED.
      *> @field IS-COBOL-SERDE-SQL-SQLITE C ABI item.
          88 IS-COBOL-SERDE-SQL-SQLITE VALUE 0.
      *> @field IS-COBOL-SERDE-SQL-POSTGRES C ABI item.
          88 IS-COBOL-SERDE-SQL-POSTGRES VALUE 1.
      *> @field IS-COBOL-SERDE-SQL-MYSQL C ABI item.
          88 IS-COBOL-SERDE-SQL-MYSQL VALUE 2.
      *> @field IS-COBOL-SERDE-SQL-DB2 C ABI item.
          88 IS-COBOL-SERDE-SQL-DB2 VALUE 3.
      *> @field IS-COBOL-SERDE-SQL-ODBC C ABI item.
          88 IS-COBOL-SERDE-SQL-ODBC VALUE 4.
      *> @field IS-COBOL-SERDE-SQL-ANSI C ABI item.
          88 IS-COBOL-SERDE-SQL-ANSI VALUE 5.

      *> | @brief SQL value emission mode (inline escaped literals vs.
      *> | bind params).
      *> | @brief Emit inline SQL-injection-safe escaped literals
      *> | (`params` unused).
      *> @record COBOL-SERDE-SQL-PARAM-INLINE C ABI item.
       01 COBOL-SERDE-SQL-PARAM-INLINE CONSTANT AS 0.
      *> | @brief Emit `?` positional placeholders and populate
      *> | `sql_params_t`.
      *> @record COBOL-SERDE-SQL-PARAM-QMARK C ABI item.
       01 COBOL-SERDE-SQL-PARAM-QMARK CONSTANT AS 1.
      *> | @brief Emit `$1, $2, ...` numbered placeholders and populate
      *> | `params`.
      *> @record COBOL-SERDE-SQL-PARAM-DOLLAR C ABI item.
       01 COBOL-SERDE-SQL-PARAM-DOLLAR CONSTANT AS 2.
      *> | @brief Emit `:1, :2, ...` host-variable placeholders and
      *> | populate
      *> | `params`.
      *> @record COBOL-SERDE-SQL-PARAM-COLON C ABI item.
       01 COBOL-SERDE-SQL-PARAM-COLON CONSTANT AS 3.
      *> @record COBOL-SERDE-SQL-PARAM-MODE-D68 C ABI item.
       01 COBOL-SERDE-SQL-PARAM-MODE-D68 USAGE BINARY-LONG SIGNED.
      *> @field IS-COBOL-SERDE-SQL-PARAM-I-8E4 C ABI item.
          88 IS-COBOL-SERDE-SQL-PARAM-I-8E4 VALUE 0.
      *> @field IS-COBOL-SERDE-SQL-PARAM-QMARK C ABI item.
          88 IS-COBOL-SERDE-SQL-PARAM-QMARK VALUE 1.
      *> @field IS-COBOL-SERDE-SQL-PARAM-D-BD8 C ABI item.
          88 IS-COBOL-SERDE-SQL-PARAM-D-BD8 VALUE 2.
      *> @field IS-COBOL-SERDE-SQL-PARAM-COLON C ABI item.
          88 IS-COBOL-SERDE-SQL-PARAM-COLON VALUE 3.

      *> | @brief Typed SQL cell value discriminants inside `sql_row_t`
      *> | &
      *> | `sql_params_t`.
      *> | @brief SQL `NULL` value.
      *> @record COBOL-SERDE-SQL-VAL-NULL C ABI item.
       01 COBOL-SERDE-SQL-VAL-NULL CONSTANT AS 0.
      *> | @brief 64-bit signed integer value.
      *> @record COBOL-SERDE-SQL-VAL-I64 C ABI item.
       01 COBOL-SERDE-SQL-VAL-I64 CONSTANT AS 1.
      *> | @brief 64-bit IEEE double floating-point value.
      *> @record COBOL-SERDE-SQL-VAL-F64 C ABI item.
       01 COBOL-SERDE-SQL-VAL-F64 CONSTANT AS 2.
      *> | @brief Lossless 38-digit fixed-point decimal value.
      *> @record COBOL-SERDE-SQL-VAL-DECIMAL C ABI item.
       01 COBOL-SERDE-SQL-VAL-DECIMAL CONSTANT AS 3.
      *> | @brief UTF-8 character string value.
      *> @record COBOL-SERDE-SQL-VAL-STR C ABI item.
       01 COBOL-SERDE-SQL-VAL-STR CONSTANT AS 4.
      *> | @brief Raw binary BLOB byte array.
      *> @record COBOL-SERDE-SQL-VAL-BLOB C ABI item.
       01 COBOL-SERDE-SQL-VAL-BLOB CONSTANT AS 5.
      *> @record COBOL-SERDE-SQL-VAL-KIND-ITEM C ABI item.
       01 COBOL-SERDE-SQL-VAL-KIND-ITEM USAGE BINARY-LONG SIGNED.
      *> @field IS-COBOL-SERDE-SQL-VAL-NULL C ABI item.
          88 IS-COBOL-SERDE-SQL-VAL-NULL VALUE 0.
      *> @field IS-COBOL-SERDE-SQL-VAL-I64 C ABI item.
          88 IS-COBOL-SERDE-SQL-VAL-I64 VALUE 1.
      *> @field IS-COBOL-SERDE-SQL-VAL-F64 C ABI item.
          88 IS-COBOL-SERDE-SQL-VAL-F64 VALUE 2.
      *> @field IS-COBOL-SERDE-SQL-VAL-DECIMAL C ABI item.
          88 IS-COBOL-SERDE-SQL-VAL-DECIMAL VALUE 3.
      *> @field IS-COBOL-SERDE-SQL-VAL-STR C ABI item.
          88 IS-COBOL-SERDE-SQL-VAL-STR VALUE 4.
      *> @field IS-COBOL-SERDE-SQL-VAL-BLOB C ABI item.
          88 IS-COBOL-SERDE-SQL-VAL-BLOB VALUE 5.

      *> | @brief Handle kind tags for the 256-slot generation-counted
      *> | legacy registry.
      *> | @brief `cobol_serde_val_t` slot table.
      *> @record COBOL-SERDE-HDL-VAL C ABI item.
       01 COBOL-SERDE-HDL-VAL CONSTANT AS 1.
      *> | @brief `cobol_serde_obj_t` slot table.
      *> @record COBOL-SERDE-HDL-OBJ C ABI item.
       01 COBOL-SERDE-HDL-OBJ CONSTANT AS 2.
      *> | @brief `cobol_serde_arr_t` slot table.
      *> @record COBOL-SERDE-HDL-ARR C ABI item.
       01 COBOL-SERDE-HDL-ARR CONSTANT AS 3.
      *> | @brief `cobol_serde_push_t` slot table.
      *> @record COBOL-SERDE-HDL-PUSH C ABI item.
       01 COBOL-SERDE-HDL-PUSH CONSTANT AS 4.
      *> | @brief `cobol_serde_type_t` slot table.
      *> @record COBOL-SERDE-HDL-TYPE C ABI item.
       01 COBOL-SERDE-HDL-TYPE CONSTANT AS 5.
      *> | @brief `cobol_serde_enum_t` slot table.
      *> @record COBOL-SERDE-HDL-ENUM C ABI item.
       01 COBOL-SERDE-HDL-ENUM CONSTANT AS 6.
      *> | @brief `cobol_serde_sql_row_t` slot table.
      *> @record COBOL-SERDE-HDL-SQL-ROW C ABI item.
       01 COBOL-SERDE-HDL-SQL-ROW CONSTANT AS 7.
      *> | @brief `cobol_serde_sql_rowset_t` slot table.
      *> @record COBOL-SERDE-HDL-SQL-ROWSET C ABI item.
       01 COBOL-SERDE-HDL-SQL-ROWSET CONSTANT AS 8.
      *> | @brief `cobol_serde_sql_params_t` slot table.
      *> @record COBOL-SERDE-HDL-SQL-PARAMS C ABI item.
       01 COBOL-SERDE-HDL-SQL-PARAMS CONSTANT AS 9.
      *> @record COBOL-SERDE-HANDLE-KIND-ITEM C ABI item.
       01 COBOL-SERDE-HANDLE-KIND-ITEM USAGE BINARY-LONG SIGNED.
      *> @field IS-COBOL-SERDE-HDL-VAL C ABI item.
          88 IS-COBOL-SERDE-HDL-VAL VALUE 1.
      *> @field IS-COBOL-SERDE-HDL-OBJ C ABI item.
          88 IS-COBOL-SERDE-HDL-OBJ VALUE 2.
      *> @field IS-COBOL-SERDE-HDL-ARR C ABI item.
          88 IS-COBOL-SERDE-HDL-ARR VALUE 3.
      *> @field IS-COBOL-SERDE-HDL-PUSH C ABI item.
          88 IS-COBOL-SERDE-HDL-PUSH VALUE 4.
      *> @field IS-COBOL-SERDE-HDL-TYPE C ABI item.
          88 IS-COBOL-SERDE-HDL-TYPE VALUE 5.
      *> @field IS-COBOL-SERDE-HDL-ENUM C ABI item.
          88 IS-COBOL-SERDE-HDL-ENUM VALUE 6.
      *> @field IS-COBOL-SERDE-HDL-SQL-ROW C ABI item.
          88 IS-COBOL-SERDE-HDL-SQL-ROW VALUE 7.
      *> @field IS-COBOL-SERDE-HDL-SQL-ROWSET C ABI item.
          88 IS-COBOL-SERDE-HDL-SQL-ROWSET VALUE 8.
      *> @field IS-COBOL-SERDE-HDL-SQL-PARAMS C ABI item.
          88 IS-COBOL-SERDE-HDL-SQL-PARAMS VALUE 9.

      *> | @brief Operation codes for `cobol_serde_commarea_dispatch`,
      *> | `cobol_serde_display_dispatch`, and
      *> | `cobol_serde_comm60_exec`.
      *> | @brief Return library version string in `out_buf`.
      *> @record COBOL-SERDE-OP-VERSION C ABI item.
       01 COBOL-SERDE-OP-VERSION CONSTANT AS 1.
      *> | @brief Parse JSON in `in_buf` into a new `HDL_VAL`
      *> | (`out_slot`/`out_gen`).
      *> @record COBOL-SERDE-OP-JSON-PARSE C ABI item.
       01 COBOL-SERDE-OP-JSON-PARSE CONSTANT AS 2.
      *> | @brief Serialize `HDL_VAL` (`handle_slot`/`handle_gen`) to
      *> | `out_buf`.
      *> @record COBOL-SERDE-OP-JSON-SERIALIZE C ABI item.
       01 COBOL-SERDE-OP-JSON-SERIALIZE CONSTANT AS 3.
      *> | @brief Free any registered handle (`arg_i32` = kind,
      *> | `handle_slot`/`gen`).
      *> @record COBOL-SERDE-OP-HANDLE-FREE C ABI item.
       01 COBOL-SERDE-OP-HANDLE-FREE CONSTANT AS 4.
      *> | @brief Evaluate RFC 9535 JSONPath (`in_buf`) on `HDL_VAL` ->
      *> | `out_buf`.
      *> @record COBOL-SERDE-OP-JSONPATH-GE-84F C ABI item.
       01 COBOL-SERDE-OP-JSONPATH-GE-84F CONSTANT AS 5.
      *> | @brief Evaluate RFC 6901 Pointer (`in_buf`) on `HDL_VAL` ->
      *> | `out_buf`.
      *> @record COBOL-SERDE-OP-PTR-GET-STR C ABI item.
       01 COBOL-SERDE-OP-PTR-GET-STR CONSTANT AS 6.
      *> | @brief Parse Copybook in `in_buf` into a new `HDL_TYPE`
      *> | (`out_slot`/`gen`).
      *> @record COBOL-SERDE-OP-TYPE-PARSE C ABI item.
       01 COBOL-SERDE-OP-TYPE-PARSE CONSTANT AS 7.
      *> | @brief Serialize wire record (`in_buf`) via `HDL_TYPE` to
      *> | JSON `out_buf`.
      *> @record COBOL-SERDE-OP-REC-TO-JSON C ABI item.
       01 COBOL-SERDE-OP-REC-TO-JSON CONSTANT AS 8.
      *> | @brief Hydrate wire record (`out_buf`) via `HDL_TYPE` from
      *> | JSON `in_buf`.
      *> @record COBOL-SERDE-OP-REC-FROM-JSON C ABI item.
       01 COBOL-SERDE-OP-REC-FROM-JSON CONSTANT AS 9.
      *> | @brief Parse level-88 enum from Copybook (`in_buf`, `out_buf`
      *> | = field).
      *> @record COBOL-SERDE-OP-ENUM-FROM-CPY C ABI item.
       01 COBOL-SERDE-OP-ENUM-FROM-CPY CONSTANT AS 10.
      *> | @brief Convert enum integer `arg_i32` via `HDL_ENUM` to wire
      *> | `out_buf`.
      *> @record COBOL-SERDE-OP-ENUM-TO-STR C ABI item.
       01 COBOL-SERDE-OP-ENUM-TO-STR CONSTANT AS 11.
      *> | @brief Parse enum wire string `in_buf` via `HDL_ENUM` ->
      *> | `arg_i32`.
      *> @record COBOL-SERDE-OP-ENUM-FROM-STR C ABI item.
       01 COBOL-SERDE-OP-ENUM-FROM-STR CONSTANT AS 12.
      *> | @brief Format scalar (`in_buf`, `arg_i32`=kind) to SQL
      *> | literal `out_buf`.
      *> @record COBOL-SERDE-OP-SQL-SCALAR-2AE C ABI item.
       01 COBOL-SERDE-OP-SQL-SCALAR-2AE CONSTANT AS 13.
      *> | @brief Parse SQL literal (`in_buf`, `arg_i32`=kind) to scalar
      *> | `out_buf`.
      *> @record COBOL-SERDE-OP-SQL-SCALAR-EBE C ABI item.
       01 COBOL-SERDE-OP-SQL-SCALAR-EBE CONSTANT AS 14.
      *> | @brief Emit SQL `INSERT` (`out_buf` = table->SQL, `in_buf` =
      *> | record).
      *> @record COBOL-SERDE-OP-SQL-REC-TO-0B7 C ABI item.
       01 COBOL-SERDE-OP-SQL-REC-TO-0B7 CONSTANT AS 15.
      *> | @brief Parse SQL `INSERT ... VALUES` (`in_buf`) into wire
      *> | record
      *> | `out_buf`.
      *> @record COBOL-SERDE-OP-SQL-REC-FRO-F35 C ABI item.
       01 COBOL-SERDE-OP-SQL-REC-FRO-F35 CONSTANT AS 16.
      *> | @brief Emit SQL `IN (...)` list (`out_buf`) from scalar array
      *> | (`in_buf`).
      *> @record COBOL-SERDE-OP-SQL-SARR-TO-IN C ABI item.
       01 COBOL-SERDE-OP-SQL-SARR-TO-IN CONSTANT AS 17.
      *> | @brief Emit multi-row batch `INSERT` (`out_buf`) from record
      *> | array.
      *> @record COBOL-SERDE-OP-SQL-RARR-TO-309 C ABI item.
       01 COBOL-SERDE-OP-SQL-RARR-TO-309 CONSTANT AS 18.
      *> | @brief Append chunk (`in_buf`) to legacy staging buffer for
      *> | >512B inputs.
      *> @record COBOL-SERDE-OP-SLICE-APPEND C ABI item.
       01 COBOL-SERDE-OP-SLICE-APPEND CONSTANT AS 19.
      *> | @brief Read slice at `slice_offset` from staged output into
      *> | `out_buf`.
      *> @record COBOL-SERDE-OP-SLICE-READ C ABI item.
       01 COBOL-SERDE-OP-SLICE-READ CONSTANT AS 20.
      *> | @brief Reset all legacy slots and staging buffers.
      *> @record COBOL-SERDE-OP-RESET C ABI item.
       01 COBOL-SERDE-OP-RESET CONSTANT AS 21.
      *> | @brief Apply RFC 7396 Merge Patch (`in_buf`) to `HDL_VAL` ->
      *> | `out_slot`.
      *> @record COBOL-SERDE-OP-MERGE-PATCH C ABI item.
       01 COBOL-SERDE-OP-MERGE-PATCH CONSTANT AS 22.
      *> | @brief Validate `HDL_VAL` (`handle_slot`) against Schema
      *> | (`aux_slot`).
      *> @record COBOL-SERDE-OP-SCHEMA-VALIDATE C ABI item.
       01 COBOL-SERDE-OP-SCHEMA-VALIDATE CONSTANT AS 23.
      *> | @brief Round-trip `OCCURS` records (`in_buf`) via
      *> | `sql_rowset` ->
      *> | `out_buf`.
      *> @record COBOL-SERDE-OP-SQL-RARR-ROWSET C ABI item.
       01 COBOL-SERDE-OP-SQL-RARR-ROWSET CONSTANT AS 24.
      *> @record COBOL-SERDE-LEGACY-OP-ITEM C ABI item.
       01 COBOL-SERDE-LEGACY-OP-ITEM USAGE BINARY-LONG SIGNED.
      *> @field IS-COBOL-SERDE-OP-VERSION C ABI item.
          88 IS-COBOL-SERDE-OP-VERSION VALUE 1.
      *> @field IS-COBOL-SERDE-OP-JSON-PARSE C ABI item.
          88 IS-COBOL-SERDE-OP-JSON-PARSE VALUE 2.
      *> @field IS-COBOL-SERDE-OP-JSON-SER-6CE C ABI item.
          88 IS-COBOL-SERDE-OP-JSON-SER-6CE VALUE 3.
      *> @field IS-COBOL-SERDE-OP-HANDLE-FREE C ABI item.
          88 IS-COBOL-SERDE-OP-HANDLE-FREE VALUE 4.
      *> @field IS-COBOL-SERDE-OP-JSONPATH-84F C ABI item.
          88 IS-COBOL-SERDE-OP-JSONPATH-84F VALUE 5.
      *> @field IS-COBOL-SERDE-OP-PTR-GET-STR C ABI item.
          88 IS-COBOL-SERDE-OP-PTR-GET-STR VALUE 6.
      *> @field IS-COBOL-SERDE-OP-TYPE-PARSE C ABI item.
          88 IS-COBOL-SERDE-OP-TYPE-PARSE VALUE 7.
      *> @field IS-COBOL-SERDE-OP-REC-TO-JSON C ABI item.
          88 IS-COBOL-SERDE-OP-REC-TO-JSON VALUE 8.
      *> @field IS-COBOL-SERDE-OP-REC-FROM-A73 C ABI item.
          88 IS-COBOL-SERDE-OP-REC-FROM-A73 VALUE 9.
      *> @field IS-COBOL-SERDE-OP-ENUM-FRO-60E C ABI item.
          88 IS-COBOL-SERDE-OP-ENUM-FRO-60E VALUE 10.
      *> @field IS-COBOL-SERDE-OP-ENUM-TO-STR C ABI item.
          88 IS-COBOL-SERDE-OP-ENUM-TO-STR VALUE 11.
      *> @field IS-COBOL-SERDE-OP-ENUM-FRO-E59 C ABI item.
          88 IS-COBOL-SERDE-OP-ENUM-FRO-E59 VALUE 12.
      *> @field IS-COBOL-SERDE-OP-SQL-SCAL-2AE C ABI item.
          88 IS-COBOL-SERDE-OP-SQL-SCAL-2AE VALUE 13.
      *> @field IS-COBOL-SERDE-OP-SQL-SCAL-EBE C ABI item.
          88 IS-COBOL-SERDE-OP-SQL-SCAL-EBE VALUE 14.
      *> @field IS-COBOL-SERDE-OP-SQL-REC-0B7 C ABI item.
          88 IS-COBOL-SERDE-OP-SQL-REC-0B7 VALUE 15.
      *> @field IS-COBOL-SERDE-OP-SQL-REC-F35 C ABI item.
          88 IS-COBOL-SERDE-OP-SQL-REC-F35 VALUE 16.
      *> @field IS-COBOL-SERDE-OP-SQL-SARR-C24 C ABI item.
          88 IS-COBOL-SERDE-OP-SQL-SARR-C24 VALUE 17.
      *> @field IS-COBOL-SERDE-OP-SQL-RARR-309 C ABI item.
          88 IS-COBOL-SERDE-OP-SQL-RARR-309 VALUE 18.
      *> @field IS-COBOL-SERDE-OP-SLICE-APPEND C ABI item.
          88 IS-COBOL-SERDE-OP-SLICE-APPEND VALUE 19.
      *> @field IS-COBOL-SERDE-OP-SLICE-READ C ABI item.
          88 IS-COBOL-SERDE-OP-SLICE-READ VALUE 20.
      *> @field IS-COBOL-SERDE-OP-RESET C ABI item.
          88 IS-COBOL-SERDE-OP-RESET VALUE 21.
      *> @field IS-COBOL-SERDE-OP-MERGE-PATCH C ABI item.
          88 IS-COBOL-SERDE-OP-MERGE-PATCH VALUE 22.
      *> @field IS-COBOL-SERDE-OP-SCHEMA-V-C35 C ABI item.
          88 IS-COBOL-SERDE-OP-SCHEMA-V-C35 VALUE 23.
      *> @field IS-COBOL-SERDE-OP-SQL-RARR-F97 C ABI item.
          88 IS-COBOL-SERDE-OP-SQL-RARR-F97 VALUE 24.

      *> | @brief Configurable JSON parser options (`16` bytes exact,
      *> | align `4`).
      *> @record COBOL-SERDE-PARSE-OPTS C ABI struct.
       01 COBOL-SERDE-PARSE-OPTS.
      *> | @brief Non-zero to permit `//` and block comments.
      *> @field ALLOW-COMMENTS C ABI item.
          05 ALLOW-COMMENTS USAGE BINARY-LONG SIGNED.
      *> | @brief Non-zero to permit trailing commas in objects and
      *> | arrays.
      *> @field ALLOW-TRAILING-COMMAS C ABI item.
          05 ALLOW-TRAILING-COMMAS USAGE BINARY-LONG SIGNED.
      *> | @brief Non-zero to fail with `COBOL_SERDE_ERR_DUP_KEY` on
      *> | duplicate keys.
      *> @field REJECT-DUPLICATE-KEYS C ABI item.
          05 REJECT-DUPLICATE-KEYS USAGE BINARY-LONG SIGNED.
      *> | @brief Maximum container nesting depth (`0` uses default
      *> | `2048`).
      *> @field MAX-DEPTH C ABI item.
          05 MAX-DEPTH USAGE BINARY-LONG UNSIGNED.

      *> | @brief Structured JSON/Copybook/SQL parse diagnostics (`24`
      *> | bytes, align
      *> | `4`).
      *> @record COBOL-SERDE-DIAG C ABI struct.
       01 COBOL-SERDE-DIAG.
      *> | @brief Error status code (`cobol_serde_error_t`).
      *> @field ERR-CODE C ABI item.
          05 ERR-CODE USAGE BINARY-LONG SIGNED.
      *> | @brief 1-based line number where failure occurred (`0` if
      *> | N/A).
      *> @field CDD-LINE C ABI item.
          05 CDD-LINE USAGE BINARY-LONG UNSIGNED.
      *> | @brief 1-based column number where failure occurred (`0` if
      *> | N/A).
      *> @field CDD-COLUMN C ABI item.
          05 CDD-COLUMN USAGE BINARY-LONG UNSIGNED.
      *> | @brief 0-based byte offset from start of input (`0` if N/A).
      *> @field BYTE-OFFSET C ABI item.
          05 BYTE-OFFSET USAGE BINARY-LONG UNSIGNED.
      *> | @brief Optional detail length or offending token length.
      *> @field DETAIL-LEN C ABI item.
          05 DETAIL-LEN USAGE BINARY-LONG UNSIGNED.
      *> | @brief Reserved alignment/extension field (always `0`).
      *> @field RESERVED C ABI item.
          05 RESERVED USAGE BINARY-LONG UNSIGNED.

      *> | @brief Portable 128-bit integer value (`16` bytes exact,
      *> | align `8`).
      *> | Binary-compatible 1:1 with `cdd_int128_t` and
      *> | `cdd_uint128_t`.
      *> @record COBOL-SERDE-I128 C ABI struct.
       01 COBOL-SERDE-I128.
      *> | @brief Lower 64 bits.
      *> @field LOW C ABI item.
          05 LOW USAGE BINARY-DOUBLE UNSIGNED.
      *> | @brief Upper 64 bits (signed for `i128`, reinterpret as `u64`
      *> | for `u128`).
      *> @field HIGH C ABI item.
          05 HIGH USAGE BINARY-DOUBLE SIGNED.

      *> | @brief Lossless 38-digit base-10 fixed-point decimal (`44`
      *> | bytes, align `1`).
      *> | Represents `(-1)^sign * sum(digits[i] * 10^i) * 10^(-scale)`
      *> | with zero
      *> | IEEE-754 binary floating-point rounding error.
      *> @record COBOL-SERDE-DECIMAL C ABI struct.
       01 COBOL-SERDE-DECIMAL.
      *> | @brief `0` for non-negative, `1` for negative.
      *> @field CDD-SIGN C ABI item.
          05 CDD-SIGN USAGE BINARY-CHAR UNSIGNED.
      *> | @brief Total active base-10 digits (`1..38`).
      *> @field PRECISION C ABI item.
          05 PRECISION USAGE BINARY-CHAR UNSIGNED.
      *> | @brief Fractional digits after decimal point (`0..38`).
      *> @field SCALE C ABI item.
          05 SCALE USAGE BINARY-CHAR UNSIGNED.
      *> | @brief Special state flags (`0` = normal finite decimal).
      *> @field FLAGS C ABI item.
          05 FLAGS USAGE BINARY-CHAR UNSIGNED.
      *> | @brief Little-endian base-10 digits (`0..9`), `digits[0]` =
      *> | `10^-scale`.
      *> @field DIGITS C ABI item.
          05 DIGITS OCCURS 38 TIMES USAGE BINARY-CHAR UNSIGNED.
      *> | @brief Explicit padding bytes locking struct size to `44`
      *> | bytes.
      *> @field RESERVED C ABI item.
          05 RESERVED OCCURS 2 TIMES USAGE BINARY-CHAR UNSIGNED.

      *> | @brief Wire-encoding options for COBOL records, scalars, and
      *> | enums (`16` B).
      *> @record COBOL-SERDE-WIRE-OPTS C ABI struct.
       01 COBOL-SERDE-WIRE-OPTS.
      *> | @brief Character codepage (`cobol_serde_codepage_t`).
      *> @field CODEPAGE C ABI item.
          05 CODEPAGE USAGE BINARY-LONG SIGNED.
      *> | @brief Non-zero for big-endian `COMP`, `0` for host-native
      *> | `COMP-5`.
      *> @field BIG-ENDIAN C ABI item.
          05 BIG-ENDIAN USAGE BINARY-LONG SIGNED.
      *> | @brief Decimal rounding mode (`cobol_serde_round_mode_t`).
      *> @field ROUND-MODE C ABI item.
          05 ROUND-MODE USAGE BINARY-LONG SIGNED.
      *> | @brief Wire naming case transform
      *> | (`cobol_serde_case_style_t`).
      *> @field NAMING-CASE C ABI item.
          05 NAMING-CASE USAGE BINARY-LONG SIGNED.

      *> | @brief Summary metadata for a parsed COBOL `01` record /
      *> | `TYPEDEF` (`16` B).
      *> @record COBOL-SERDE-TYPE-INFO C ABI struct.
       01 COBOL-SERDE-TYPE-INFO.
      *> | @brief Static wire byte length of one record instance.
      *> @field RECORD-BYTE-SIZE C ABI item.
          05 RECORD-BYTE-SIZE USAGE BINARY-LONG UNSIGNED.
      *> | @brief Number of serialized elementary/array fields.
      *> @field FIELD-COUNT C ABI item.
          05 FIELD-COUNT USAGE BINARY-LONG UNSIGNED.
      *> | @brief Maximum `OCCURS` cardinality (`1` if non-array).
      *> @field OCCURS-MAX C ABI item.
          05 OCCURS-MAX USAGE BINARY-LONG UNSIGNED.
      *> | @brief Bit-flags (`1`=has DCLGEN, `2`=is TYPEDEF, `4`=is
      *> | CLASS-ID).
      *> @field FLAGS C ABI item.
          05 FLAGS USAGE BINARY-LONG UNSIGNED.

      *> | @brief Native-binary single-argument `COMMAREA` block (`1088`
      *> | bytes, align
      *> | `8`).
      *> | Layout is identical across LP64, LLP64, and ILP32 with zero
      *> | implicit padding:
      *> | `12 * 4` (`48` B) + `8` B (`val_i64`) + `2 * 4` (`8` B) +
      *> | `512` B + `512` B.
      *> @record COBOL-SERDE-COMMAREA C ABI struct.
       01 COBOL-SERDE-COMMAREA.
      *> | @brief Dispatcher operation code (`cobol_serde_legacy_op_t`).
      *> @field OPCODE C ABI item.
          05 OPCODE USAGE BINARY-LONG SIGNED.
      *> | @brief Output error status (`cobol_serde_error_t`).
      *> @field CDD-STATUS C ABI item.
          05 CDD-STATUS USAGE BINARY-LONG SIGNED.
      *> | @brief Primary handle slot index (`1..256`, or `0`).
      *> @field HANDLE-SLOT C ABI item.
          05 HANDLE-SLOT USAGE BINARY-LONG UNSIGNED.
      *> | @brief Primary handle generation counter.
      *> @field HANDLE-GEN C ABI item.
          05 HANDLE-GEN USAGE BINARY-LONG UNSIGNED.
      *> | @brief Auxiliary handle slot index (`1..256`, or `0`).
      *> @field AUX-SLOT C ABI item.
          05 AUX-SLOT USAGE BINARY-LONG UNSIGNED.
      *> | @brief Auxiliary handle generation counter.
      *> @field AUX-GEN C ABI item.
          05 AUX-GEN USAGE BINARY-LONG UNSIGNED.
      *> | @brief Primary 32-bit integer argument/result (mode, dialect,
      *> | enum val).
      *> @field ARG-I32 C ABI item.
          05 ARG-I32 USAGE BINARY-LONG SIGNED.
      *> | @brief Secondary 32-bit integer argument
      *> | (precision/scale/stride/count).
      *> @field ARG2-I32 C ABI item.
          05 ARG2-I32 USAGE BINARY-LONG SIGNED.
      *> | @brief Newly allocated output handle slot (`1..256`).
      *> @field OUT-SLOT C ABI item.
          05 OUT-SLOT USAGE BINARY-LONG UNSIGNED.
      *> | @brief Newly allocated output handle generation counter.
      *> @field OUT-GEN C ABI item.
          05 OUT-GEN USAGE BINARY-LONG UNSIGNED.
      *> | @brief Active byte length in `in_buf` (`0` = trim trailing
      *> | spaces).
      *> @field IN-LEN C ABI item.
          05 IN-LEN USAGE BINARY-LONG UNSIGNED.
      *> | @brief Active byte length written to `out_buf`.
      *> @field OUT-LEN C ABI item.
          05 OUT-LEN USAGE BINARY-LONG UNSIGNED.
      *> | @brief 64-bit signed integer value (aligned at byte offset
      *> | `48`).
      *> @field VAL-I64 C ABI item.
          05 VAL-I64 USAGE BINARY-DOUBLE SIGNED.
      *> | @brief 0-based byte offset for multi-slice `OP_SLICE_READ`.
      *> @field SLICE-OFFSET C ABI item.
          05 SLICE-OFFSET USAGE BINARY-LONG UNSIGNED.
      *> | @brief Total unpadded payload length available across slices.
      *> @field TOTAL-LEN C ABI item.
          05 TOTAL-LEN USAGE BINARY-LONG UNSIGNED.
      *> | @brief Input payload slice buffer (`512` bytes).
      *> @field IN-BUF C ABI item.
          05 IN-BUF OCCURS 512 TIMES USAGE BINARY-CHAR SIGNED.
      *> | @brief Output payload slice buffer (`512` bytes).
      *> @field OUT-BUF C ABI item.
          05 OUT-BUF OCCURS 512 TIMES USAGE BINARY-CHAR SIGNED.

      * @file cobol_serde_types.cpy
      * @module cobol_serde_copybooks
      * @brief 9 distinct magic-tagged handle records, strongly-typed
      * buffer and wire
      * option envelopes, domain enumerations, and ABI-exact C89 POD
      * mirror records.

      * @record CSRD-VAL-HDL Magic-tagged JSON DOM value handle
      * ("CSRDVL01").
       01 CSRD-VAL-HDL.
      * @field CSRD-VAL-TAG 8-byte handle magic tag ("CSRDVL01").
           05 CSRD-VAL-TAG PIC X(8) VALUE "CSRDVL01".
      * @field CSRD-VAL-TAG-VALID True when CSRD-VAL-HDL holds live
      * magic.
           88 CSRD-VAL-TAG-VALID             VALUE "CSRDVL01".
      * @field CSRD-VAL-SLOT Legacy 1-based slot index (0 when direct
      * pointer).
           05 CSRD-VAL-SLOT                     PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-VAL-GEN Handle generation counter.
           05 CSRD-VAL-GEN                      PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-VAL-PTR Opaque cobol_serde_val_t C pointer.
           05 CSRD-VAL-PTR USAGE POINTER VALUE NULL.

      * @record CSRD-OBJ-HDL Magic-tagged JSON DOM object handle
      * ("CSRDOB01").
       01 CSRD-OBJ-HDL.
      * @field CSRD-OBJ-TAG 8-byte handle magic tag ("CSRDOB01").
           05 CSRD-OBJ-TAG PIC X(8) VALUE "CSRDOB01".
      * @field CSRD-OBJ-TAG-VALID True when CSRD-OBJ-HDL holds live
      * magic.
           88 CSRD-OBJ-TAG-VALID             VALUE "CSRDOB01".
      * @field CSRD-OBJ-SLOT Legacy 1-based slot index.
           05 CSRD-OBJ-SLOT                     PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-OBJ-GEN Handle generation counter.
           05 CSRD-OBJ-GEN                      PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-OBJ-PTR Opaque cobol_serde_obj_t C pointer.
           05 CSRD-OBJ-PTR USAGE POINTER VALUE NULL.

      * @record CSRD-ARR-HDL Magic-tagged JSON DOM array handle
      * ("CSRDAR01").
       01 CSRD-ARR-HDL.
      * @field CSRD-ARR-TAG 8-byte handle magic tag ("CSRDAR01").
           05 CSRD-ARR-TAG PIC X(8) VALUE "CSRDAR01".
      * @field CSRD-ARR-TAG-VALID True when CSRD-ARR-HDL holds live
      * magic.
           88 CSRD-ARR-TAG-VALID             VALUE "CSRDAR01".
      * @field CSRD-ARR-SLOT Legacy 1-based slot index.
           05 CSRD-ARR-SLOT                     PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-ARR-GEN Handle generation counter.
           05 CSRD-ARR-GEN                      PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-ARR-PTR Opaque cobol_serde_arr_t C pointer.
           05 CSRD-ARR-PTR USAGE POINTER VALUE NULL.

      * @record CSRD-PUSH-HDL Magic-tagged non-blocking push parser
      * ("CSRDPS01").
       01 CSRD-PUSH-HDL.
      * @field CSRD-PUSH-TAG 8-byte handle magic tag ("CSRDPS01").
           05 CSRD-PUSH-TAG PIC X(8) VALUE "CSRDPS01".
      * @field CSRD-PUSH-TAG-VALID True when CSRD-PUSH-HDL holds live
      * magic.
           88 CSRD-PUSH-TAG-VALID            VALUE "CSRDPS01".
      * @field CSRD-PUSH-SLOT Legacy 1-based slot index.
           05 CSRD-PUSH-SLOT                    PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-PUSH-GEN Handle generation counter.
           05 CSRD-PUSH-GEN                     PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-PUSH-PTR Opaque cobol_serde_push_t C pointer.
           05 CSRD-PUSH-PTR USAGE POINTER VALUE NULL.

      * @record CSRD-TYPE-HDL Magic-tagged Copybook/Record/Class
      * descriptor ("CSRDTY01").
       01 CSRD-TYPE-HDL.
      * @field CSRD-TYPE-TAG 8-byte handle magic tag ("CSRDTY01").
           05 CSRD-TYPE-TAG PIC X(8) VALUE "CSRDTY01".
      * @field CSRD-TYPE-TAG-VALID True when CSRD-TYPE-HDL holds live
      * magic.
           88 CSRD-TYPE-TAG-VALID            VALUE "CSRDTY01".
      * @field CSRD-TYPE-SLOT Legacy 1-based slot index.
           05 CSRD-TYPE-SLOT                    PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-TYPE-GEN Handle generation counter.
           05 CSRD-TYPE-GEN                     PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-TYPE-PTR Opaque cobol_serde_type_t C pointer.
           05 CSRD-TYPE-PTR USAGE POINTER VALUE NULL.

      * @record CSRD-ENUM-HDL Magic-tagged Enum / Level-88 descriptor
      * ("CSRDEN01").
       01 CSRD-ENUM-HDL.
      * @field CSRD-ENUM-TAG 8-byte handle magic tag ("CSRDEN01").
           05 CSRD-ENUM-TAG PIC X(8) VALUE "CSRDEN01".
      * @field CSRD-ENUM-TAG-VALID True when CSRD-ENUM-HDL holds live
      * magic.
           88 CSRD-ENUM-TAG-VALID            VALUE "CSRDEN01".
      * @field CSRD-ENUM-SLOT Legacy 1-based slot index.
           05 CSRD-ENUM-SLOT                    PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-ENUM-GEN Handle generation counter.
           05 CSRD-ENUM-GEN                     PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-ENUM-PTR Opaque cobol_serde_enum_t C pointer.
           05 CSRD-ENUM-PTR USAGE POINTER VALUE NULL.

      * @record CSRD-ROW-HDL Magic-tagged driver-agnostic SQL row map
      * ("CSRDRW01").
       01 CSRD-ROW-HDL.
      * @field CSRD-ROW-TAG 8-byte handle magic tag ("CSRDRW01").
           05 CSRD-ROW-TAG PIC X(8) VALUE "CSRDRW01".
      * @field CSRD-ROW-TAG-VALID True when CSRD-ROW-HDL holds live
      * magic.
           88 CSRD-ROW-TAG-VALID             VALUE "CSRDRW01".
      * @field CSRD-ROW-SLOT Legacy 1-based slot index.
           05 CSRD-ROW-SLOT                     PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-ROW-GEN Handle generation counter.
           05 CSRD-ROW-GEN                      PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-ROW-PTR Opaque cobol_serde_sql_row_t C pointer.
           05 CSRD-ROW-PTR USAGE POINTER VALUE NULL.

      * @record CSRD-ROWSET-HDL Magic-tagged SQL rowset collection
      * ("CSRDRS01").
       01 CSRD-ROWSET-HDL.
      * @field CSRD-ROWSET-TAG 8-byte handle magic tag ("CSRDRS01").
           05 CSRD-ROWSET-TAG PIC X(8) VALUE "CSRDRS01".
      * @field CSRD-ROWSET-TAG-VALID True when CSRD-ROWSET-HDL holds
      * live magic.
           88 CSRD-ROWSET-TAG-VALID          VALUE "CSRDRS01".
      * @field CSRD-ROWSET-SLOT Legacy 1-based slot index.
           05 CSRD-ROWSET-SLOT                  PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-ROWSET-GEN Handle generation counter.
           05 CSRD-ROWSET-GEN                   PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-ROWSET-PTR Opaque cobol_serde_sql_rowset_t C
      * pointer.
           05 CSRD-ROWSET-PTR USAGE POINTER VALUE NULL.

      * @record CSRD-PARAMS-HDL Magic-tagged SQL bind-parameter vector
      * ("CSRDPM01").
       01 CSRD-PARAMS-HDL.
      * @field CSRD-PARAMS-TAG 8-byte handle magic tag ("CSRDPM01").
           05 CSRD-PARAMS-TAG PIC X(8) VALUE "CSRDPM01".
      * @field CSRD-PARAMS-TAG-VALID True when CSRD-PARAMS-HDL holds
      * live magic.
           88 CSRD-PARAMS-TAG-VALID          VALUE "CSRDPM01".
      * @field CSRD-PARAMS-SLOT Legacy 1-based slot index.
           05 CSRD-PARAMS-SLOT                  PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-PARAMS-GEN Handle generation counter.
           05 CSRD-PARAMS-GEN                   PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-PARAMS-PTR Opaque cobol_serde_sql_params_t C
      * pointer.
           05 CSRD-PARAMS-PTR USAGE POINTER VALUE NULL.

      * @record CSRD-BUF-DESC Strongly-typed caller buffer descriptor
      * ("CSRDBF01").
       01 CSRD-BUF-DESC.
      * @field CSRD-BUF-TAG 8-byte descriptor magic tag ("CSRDBF01").
           05 CSRD-BUF-TAG PIC X(8) VALUE "CSRDBF01".
      * @field CSRD-BUF-TAG-VALID True when CSRD-BUF-DESC is
      * initialized.
           88 CSRD-BUF-TAG-VALID             VALUE "CSRDBF01".
      * @field CSRD-BUF-LEN Active input or returned output byte length.
           05 CSRD-BUF-LEN                      PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-BUF-CAP Caller buffer byte capacity.
           05 CSRD-BUF-CAP                      PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-BUF-TRIM Trim trailing spaces flag (1 = trim, 0 =
      * raw).
           05 CSRD-BUF-TRIM PIC S9(9) COMP-5 VALUE 1.
      * @field CSRD-BUF-RAW Preserve trailing spaces and NUL bytes.
           88 CSRD-BUF-RAW                   VALUE 0.
      * @field CSRD-BUF-TRIM-SPACES Strip trailing COBOL spaces.
           88 CSRD-BUF-TRIM-SPACES           VALUE 1.

      * @record CSRD-WIRE-OPTS Strongly-typed wire-encoding options
      * ("CSRDWO01").
       01 CSRD-WIRE-OPTS.
      * @field CSRD-WO-TAG 8-byte options magic tag ("CSRDWO01").
           05 CSRD-WO-TAG PIC X(8) VALUE "CSRDWO01".
      * @field CSRD-WO-TAG-VALID True when CSRD-WIRE-OPTS is
      * initialized.
           88 CSRD-WO-TAG-VALID              VALUE "CSRDWO01".
      * @field CSRD-WIRE-OPTS-REC Exact 16-byte ABI mirror of
      * cobol_serde_wire_opts_t.
           05 CSRD-WIRE-OPTS-REC.
      * @field CSRD-WO-CODEPAGE Character codepage / IBM EBCDIC CCSID
      * selector.
           10 CSRD-WO-CODEPAGE               PIC S9(9) COMP-5 VALUE 0.
      * @field CSRD-CP-UTF8 UTF-8 (CCSID 1208).
           88 CSRD-CP-UTF8                VALUE 0.
      * @field CSRD-CP-ASCII 7-bit ASCII / ISO-8859-1 (CCSID 819).
           88 CSRD-CP-ASCII               VALUE 1.
      * @field CSRD-CP-IBM037 US/Canada z/OS MVS & Db2 EBCDIC (CCSID
      * 37).
           88 CSRD-CP-IBM037              VALUE 2.
      * @field CSRD-CP-IBM1047 z/OS USS Open Systems EBCDIC (CCSID
      * 1047).
           88 CSRD-CP-IBM1047             VALUE 3.
      * @field CSRD-CP-IBM500 International EBCDIC (CCSID 500).
           88 CSRD-CP-IBM500              VALUE 4.
      * @field CSRD-CP-IBM1140 Euro-enabled EBCDIC (CCSID 1140).
           88 CSRD-CP-IBM1140             VALUE 5.
      * @field CSRD-CP-UTF16BE Big-endian UTF-16 PIC N.
           88 CSRD-CP-UTF16BE             VALUE 6.
      * @field CSRD-CP-UTF16LE Little-endian UTF-16 PIC N.
           88 CSRD-CP-UTF16LE             VALUE 7.
      * @field CSRD-WO-BIG-END Endianness flag (1 = big-endian COMP, 0 =
      * COMP-5).
           10 CSRD-WO-BIG-END                PIC S9(9) COMP-5 VALUE 0.
      * @field CSRD-HOST-ENDIAN Native host endianness.
           88 CSRD-HOST-ENDIAN            VALUE 0.
      * @field CSRD-BIG-ENDIAN Mainframe big-endian binary.
           88 CSRD-BIG-ENDIAN             VALUE 1.
      * @field CSRD-WO-ROUND Decimal rescaling rounding mode.
           10 CSRD-WO-ROUND                  PIC S9(9) COMP-5 VALUE 0.
      * @field CSRD-ROUND-TRUNCATE Truncate toward zero.
           88 CSRD-ROUND-TRUNCATE         VALUE 0.
      * @field CSRD-ROUND-HALF-UP Round half away from zero.
           88 CSRD-ROUND-HALF-UP          VALUE 1.
      * @field CSRD-ROUND-HALF-EVEN Banker round half to even.
           88 CSRD-ROUND-HALF-EVEN        VALUE 2.
      * @field CSRD-ROUND-EXACT Error if rounding loses non-zero digits.
           88 CSRD-ROUND-EXACT            VALUE 3.
      * @field CSRD-WO-CASE Wire identifier naming case convention.
           10 CSRD-WO-CASE                   PIC S9(9) COMP-5 VALUE 0.
      * @field CSRD-CASE-PRESERVE Keep original identifier spelling.
           88 CSRD-CASE-PRESERVE          VALUE 0.
      * @field CSRD-CASE-CAMEL camelCase wire keys.
           88 CSRD-CASE-CAMEL             VALUE 1.
      * @field CSRD-CASE-PASCAL PascalCase wire keys.
           88 CSRD-CASE-PASCAL            VALUE 2.
      * @field CSRD-CASE-SNAKE snake_case wire keys.
           88 CSRD-CASE-SNAKE             VALUE 3.
      * @field CSRD-CASE-SCREAMING SCREAMING_SNAKE_CASE wire keys.
           88 CSRD-CASE-SCREAMING         VALUE 4.
      * @field CSRD-CASE-KEBAB kebab-case wire keys.
           88 CSRD-CASE-KEBAB             VALUE 5.
      * @field CSRD-CASE-COBOL COBOL-HYPHEN-CASE wire keys.
           88 CSRD-CASE-COBOL             VALUE 6.

      * @record CSRD-DOMAINS Strongly-typed domain enum selectors with
      * level-88 names.
       01 CSRD-DOMAINS.
      * @field CSRD-DOM-TAG 8-byte domain block magic tag ("CSRDDM01").
           05 CSRD-DOM-TAG PIC X(8) VALUE "CSRDDM01".
      * @field CSRD-DOM-TAG-VALID True when CSRD-DOMAINS is initialized.
           88 CSRD-DOM-TAG-VALID             VALUE "CSRDDM01".
      * @field CSRD-JSON-KIND JSON DOM value type discriminant.
           05 CSRD-JSON-KIND PIC S9(9) COMP-5 VALUE -1.
      * @field CSRD-JTYPE-ERROR Invalid JSON value (-1).
           88 CSRD-JTYPE-ERROR               VALUE -1.
      * @field CSRD-JTYPE-NULL JSON null literal (1).
           88 CSRD-JTYPE-NULL                VALUE 1.
      * @field CSRD-JTYPE-STRING JSON string value (2).
           88 CSRD-JTYPE-STRING              VALUE 2.
      * @field CSRD-JTYPE-NUMBER JSON number value (3).
           88 CSRD-JTYPE-NUMBER              VALUE 3.
      * @field CSRD-JTYPE-OBJECT JSON object value (4).
           88 CSRD-JTYPE-OBJECT              VALUE 4.
      * @field CSRD-JTYPE-ARRAY JSON array value (5).
           88 CSRD-JTYPE-ARRAY               VALUE 5.
      * @field CSRD-JTYPE-BOOL JSON boolean value (6).
           88 CSRD-JTYPE-BOOL                VALUE 6.
      * @field CSRD-SER-MODE JSON output serialization mode.
           05 CSRD-SER-MODE PIC S9(9) COMP-5 VALUE 0.
      * @field CSRD-SER-COMPACT Compact single-line JSON (0).
           88 CSRD-SER-COMPACT               VALUE 0.
      * @field CSRD-SER-PRETTY Indented human-readable JSON (1).
           88 CSRD-SER-PRETTY                VALUE 1.
      * @field CSRD-SER-CANONICAL-JCS RFC 8785 JCS canonical JSON (2).
           88 CSRD-SER-CANONICAL-JCS         VALUE 2.
      * @field CSRD-SQL-DIALECT Target connectionless SQL dialect.
           05 CSRD-SQL-DIALECT PIC S9(9) COMP-5 VALUE 0.
      * @field CSRD-DIALECT-SQLITE SQLite 3 dialect (0).
           88 CSRD-DIALECT-SQLITE            VALUE 0.
      * @field CSRD-DIALECT-POSTGRES PostgreSQL dialect (1).
           88 CSRD-DIALECT-POSTGRES          VALUE 1.
      * @field CSRD-DIALECT-MYSQL MySQL / MariaDB dialect (2).
           88 CSRD-DIALECT-MYSQL             VALUE 2.
      * @field CSRD-DIALECT-DB2 IBM Db2 for z/OS & LUW dialect (3).
           88 CSRD-DIALECT-DB2               VALUE 3.
      * @field CSRD-DIALECT-ODBC Generic ODBC / T-SQL dialect (4).
           88 CSRD-DIALECT-ODBC              VALUE 4.
      * @field CSRD-DIALECT-ANSI-SQL ISO/IEC 9075 ANSI SQL dialect (5).
           88 CSRD-DIALECT-ANSI-SQL          VALUE 5.
      * @field CSRD-SQL-PARAM-MODE SQL literal vs placeholder emission
      * mode.
           05 CSRD-SQL-PARAM-MODE PIC S9(9) COMP-5 VALUE 0.
      * @field CSRD-PARAM-INLINE-LITERALS Inline SQL-injection-safe
      * literals (0).
           88 CSRD-PARAM-INLINE-LITERALS     VALUE 0.
      * @field CSRD-PARAM-QMARK Positional ? placeholders (1).
           88 CSRD-PARAM-QMARK               VALUE 1.
      * @field CSRD-PARAM-DOLLAR-NUM Numbered $1..$N placeholders (2).
           88 CSRD-PARAM-DOLLAR-NUM          VALUE 2.
      * @field CSRD-PARAM-COLON-NUM Host-variable :1..:N placeholders
      * (3).
           88 CSRD-PARAM-COLON-NUM           VALUE 3.
      * @field CSRD-SCALAR-KIND Standalone COBOL wire scalar storage
      * kind.
           05 CSRD-SCALAR-KIND PIC S9(9) COMP-5 VALUE 0.
      * @field CSRD-SCAL-STR PIC X alphanumeric string (0).
           88 CSRD-SCAL-STR                  VALUE 0.
      * @field CSRD-SCAL-NATIONAL PIC N UTF-16 national string (1).
           88 CSRD-SCAL-NATIONAL             VALUE 1.
      * @field CSRD-SCAL-UTF8 PIC U strict UTF-8 string (2).
           88 CSRD-SCAL-UTF8                 VALUE 2.
      * @field CSRD-SCAL-BLOB Raw binary byte array (3).
           88 CSRD-SCAL-BLOB                 VALUE 3.
      * @field CSRD-SCAL-I32 Native 32-bit COMP-5 integer (4).
           88 CSRD-SCAL-I32                  VALUE 4.
      * @field CSRD-SCAL-I64 Native 64-bit COMP-5 integer (5).
           88 CSRD-SCAL-I64                  VALUE 5.
      * @field CSRD-SCAL-F64 IEEE-754 COMP-2 double (6).
           88 CSRD-SCAL-F64                  VALUE 6.
      * @field CSRD-SCAL-COMP3 Packed BCD COMP-3 decimal (7).
           88 CSRD-SCAL-COMP3                VALUE 7.
      * @field CSRD-SCAL-ZONED Zoned USAGE DISPLAY decimal (8).
           88 CSRD-SCAL-ZONED                VALUE 8.
      * @field CSRD-SCAL-BOOL Boolean flag byte (9).
           88 CSRD-SCAL-BOOL                 VALUE 9.
      * @field CSRD-SCAL-COMP Big-endian COMP binary integer (10).
           88 CSRD-SCAL-COMP                 VALUE 10.
      * @field CSRD-CPY-FMT Copybook source column layout format.
           05 CSRD-CPY-FMT PIC S9(9) COMP-5 VALUE 0.
      * @field CSRD-FMT-AUTO Auto-detect fixed vs free format (0).
           88 CSRD-FMT-AUTO                  VALUE 0.
      * @field CSRD-FMT-FIXED Strict 80-column fixed format (1).
           88 CSRD-FMT-FIXED                 VALUE 1.
      * @field CSRD-FMT-FREE Free-format COBOL source (2).
           88 CSRD-FMT-FREE                  VALUE 2.

      * @record CSRD-PARSE-OPTS-REC Exact 16-byte ABI mirror of
      * cobol_serde_parse_opts_t.
       01 CSRD-PARSE-OPTS-REC.
      * @field CSRD-PO-COMMENTS Non-zero to permit // and /* */
      * comments.
           05 CSRD-PO-COMMENTS PIC S9(9) COMP-5 VALUE 0.
      * @field CSRD-PO-TRAIL-COMMA Non-zero to permit trailing commas.
           05 CSRD-PO-TRAIL-COMMA PIC S9(9) COMP-5 VALUE 0.
      * @field CSRD-PO-REJECT-DUP Non-zero to fail on duplicate object
      * keys.
           05 CSRD-PO-REJECT-DUP PIC S9(9) COMP-5 VALUE 0.
      * @field CSRD-PO-MAX-DEPTH Maximum nesting depth (0 = default
      * 2048).
           05 CSRD-PO-MAX-DEPTH                 PIC 9(9) COMP-5 VALUE 0.

      * @record CSRD-DIAG-REC Exact 24-byte ABI mirror of
      * cobol_serde_diag_t.
       01 CSRD-DIAG-REC.
      * @field CSRD-DG-ERR-CODE Parse error code.
           05 CSRD-DG-ERR-CODE PIC S9(9) COMP-5 VALUE 0.
      * @field CSRD-DG-LINE 1-based error line number.
           05 CSRD-DG-LINE                      PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-DG-COL 1-based error column number.
           05 CSRD-DG-COL                       PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-DG-OFFSET 0-based error byte offset.
           05 CSRD-DG-OFFSET                    PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-DG-DETAIL-LEN Offending token byte length.
           05 CSRD-DG-DETAIL-LEN                PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-DG-RESERVED Explicit alignment field (always 0).
           05 CSRD-DG-RESERVED                  PIC 9(9) COMP-5 VALUE 0.

      * @record CSRD-I128-REC Exact 16-byte ABI mirror of
      * cobol_serde_i128_t.
       01 CSRD-I128-REC.
      * @field CSRD-I128-LOW Lower 64 bits.
           05 CSRD-I128-LOW PIC 9(18) COMP-5 VALUE 0.
      * @field CSRD-I128-HIGH Upper 64 bits.
           05 CSRD-I128-HIGH PIC S9(18) COMP-5 VALUE 0.

      * @record CSRD-DECIMAL-REC Exact 44-byte ABI mirror of
      * cobol_serde_decimal_t.
       01 CSRD-DECIMAL-REC.
      * @field CSRD-DEC-SIGN Sign byte (0 = positive, 1 = negative).
           05 CSRD-DEC-SIGN PIC X(1) VALUE LOW-VALUE.
      * @field CSRD-DEC-PREC Active base-10 precision digits (1..38).
           05 CSRD-DEC-PREC PIC X(1) VALUE LOW-VALUE.
      * @field CSRD-DEC-SCALE Fractional digits after decimal point
      * (0..38).
           05 CSRD-DEC-SCALE PIC X(1) VALUE LOW-VALUE.
      * @field CSRD-DEC-FLAGS State flags byte (0 = finite).
           05 CSRD-DEC-FLAGS PIC X(1) VALUE LOW-VALUE.
      * @field CSRD-DEC-DIGITS Little-endian unpacked base-10 digits
      * (0..9).
           05 CSRD-DEC-DIGITS PIC X(38) VALUE LOW-VALUES.
      * @field CSRD-DEC-RESERVED Explicit padding bytes locking size to
      * 44B.
           05 CSRD-DEC-RESERVED PIC X(2) VALUE LOW-VALUES.

      * @record CSRD-TYPE-INFO-REC Exact 16-byte ABI mirror of
      * cobol_serde_type_info_t.
       01 CSRD-TYPE-INFO-REC.
      * @field CSRD-TI-BYTE-SIZE Static wire byte length of one 01
      * record.
           05 CSRD-TI-BYTE-SIZE                 PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-TI-FIELD-COUNT Number of serialized elementary/array
      * fields.
           05 CSRD-TI-FIELD-COUNT               PIC 9(9) COMP-5 VALUE 0.
      * @field CSRD-TI-OCCURS-MAX Maximum OCCURS cardinality.
           05 CSRD-TI-OCCURS-MAX                PIC 9(9) COMP-5 VALUE 1.
      * @field CSRD-TI-FLAGS Bit-flags (1=DCLGEN, 2=TYPEDEF,
      * 4=CLASS-ID).
           05 CSRD-TI-FLAGS                     PIC 9(9) COMP-5 VALUE 0.

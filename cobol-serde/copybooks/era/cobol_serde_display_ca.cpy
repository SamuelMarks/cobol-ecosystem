      * @file cobol_serde_display_ca.cpy
      * @module cobol_serde_era
      * @brief Endian-independent 1152-byte pure ASCII USAGE DISPLAY
      * communication area for COBOL-60 through COBOL-85 legacy serde.

      * @record CSRD-DISP-CA 1152-byte pure ASCII communication block.
       01 CSRD-DISP-CA.
      * @field CSRD-CA-MAGIC 8-byte envelope tag ("CSRDCA01").
           05 CSRD-CA-MAGIC             PIC X(8) VALUE "CSRDCA01".
      * @field CSRD-CA-MAGIC-VALID True when CSRD-CA-MAGIC = "CSRDCA01".
              88 CSRD-CA-MAGIC-VALID    VALUE "CSRDCA01".
      * @field CSRD-CA-OPCODE Operation code (0001..0024).
           05 CSRD-CA-OPCODE            PIC 9(4) VALUE 0001.
      * @field CSRD-OP-VERSION Return library version string (1).
              88 CSRD-OP-VERSION        VALUE 0001.
      * @field CSRD-OP-JSON-PARSE Parse JSON in IN-BUF (2).
              88 CSRD-OP-JSON-PARSE     VALUE 0002.
      * @field CSRD-OP-JSON-SERIALIZE Serialize HDL_VAL to OUT-BUF (3).
              88 CSRD-OP-JSON-SERIALIZE VALUE 0003.
      * @field CSRD-OP-HANDLE-FREE Free registered handle slot+gen (4).
              88 CSRD-OP-HANDLE-FREE    VALUE 0004.
      * @field CSRD-OP-JSONPATH-STR Evaluate JSONPath -> OUT-BUF (5).
              88 CSRD-OP-JSONPATH-STR   VALUE 0005.
      * @field CSRD-OP-PTR-STR Evaluate JSON Pointer -> OUT-BUF (6).
              88 CSRD-OP-PTR-STR        VALUE 0006.
      * @field CSRD-OP-TYPE-PARSE Parse Copybook -> HDL_TYPE (7).
              88 CSRD-OP-TYPE-PARSE     VALUE 0007.
      * @field CSRD-OP-REC-TO-JSON Serialize 01 record -> JSON (8).
              88 CSRD-OP-REC-TO-JSON    VALUE 0008.
      * @field CSRD-OP-REC-FROM-JSON Hydrate 01 record <- JSON (9).
              88 CSRD-OP-REC-FROM-JSON  VALUE 0009.
      * @field CSRD-OP-ENUM-FROM-CPY Extract 88 enum <- Copybook (10).
              88 CSRD-OP-ENUM-FROM-CPY  VALUE 0010.
      * @field CSRD-OP-ENUM-TO-STR Convert enum int -> wire str (11).
              88 CSRD-OP-ENUM-TO-STR    VALUE 0011.
      * @field CSRD-OP-ENUM-FROM-STR Parse wire str -> enum int (12).
              88 CSRD-OP-ENUM-FROM-STR  VALUE 0012.
      * @field CSRD-OP-SQL-SCAL-LIT Format scalar -> SQL literal (13).
              88 CSRD-OP-SQL-SCAL-LIT   VALUE 0013.
      * @field CSRD-OP-SQL-LIT-SCAL Parse SQL literal -> scalar (14).
              88 CSRD-OP-SQL-LIT-SCAL   VALUE 0014.
      * @field CSRD-OP-SQL-REC-INS Emit SQL INSERT <- 01 record (15).
              88 CSRD-OP-SQL-REC-INS    VALUE 0015.
      * @field CSRD-OP-SQL-INS-REC Hydrate 01 record <- INSERT (16).
              88 CSRD-OP-SQL-INS-REC    VALUE 0016.
      * @field CSRD-OP-SQL-SARR-IN Emit SQL IN (...) <- array (17).
              88 CSRD-OP-SQL-SARR-IN    VALUE 0017.
      * @field CSRD-OP-SQL-RARR-INS Emit batch INSERT <- OCCURS (18).
              88 CSRD-OP-SQL-RARR-INS   VALUE 0018.
      * @field CSRD-OP-SLICE-APPEND Append >512B input chunk (19).
              88 CSRD-OP-SLICE-APPEND   VALUE 0019.
      * @field CSRD-OP-SLICE-READ Read >512B output slice (20).
              88 CSRD-OP-SLICE-READ     VALUE 0020.
      * @field CSRD-OP-RESET Reset all legacy slots and buffers (21).
              88 CSRD-OP-RESET          VALUE 0021.
      * @field CSRD-OP-MERGE-PATCH Apply RFC 7396 Merge Patch (22).
              88 CSRD-OP-MERGE-PATCH    VALUE 0022.
      * @field CSRD-OP-SCHEMA-VAL Validate DOM against Schema (23).
              88 CSRD-OP-SCHEMA-VAL     VALUE 0023.
      * @field CSRD-OP-SQL-ROWSET Round-trip OCCURS via rowset (24).
              88 CSRD-OP-SQL-ROWSET     VALUE 0024.
      * @field CSRD-CA-STATUS Returned cobol_serde_error_t code (0..32).
           05 CSRD-CA-STATUS            PIC 9(4) VALUE 0000.
      * @field CSRD-CA-OK Operation succeeded (0000).
              88 CSRD-CA-OK             VALUE 0000.
      * @field CSRD-CA-HDL-SLOT Primary handle slot (0001..0256).
           05 CSRD-CA-HDL-SLOT          PIC 9(4) VALUE 0000.
      * @field CSRD-CA-HDL-GEN Primary handle 32-bit generation ID.
           05 CSRD-CA-HDL-GEN           PIC 9(10) VALUE 0000000000.
      * @field CSRD-CA-AUX-SLOT Auxiliary handle slot (0001..0256).
           05 CSRD-CA-AUX-SLOT          PIC 9(4) VALUE 0000.
      * @field CSRD-CA-AUX-GEN Auxiliary handle generation ID.
           05 CSRD-CA-AUX-GEN           PIC 9(10) VALUE 0000000000.
      * @field CSRD-CA-ARG1-SIGN Sign of ARG1 ('+' or '-').
           05 CSRD-CA-ARG1-SIGN         PIC X(1) VALUE "+".
      * @field CSRD-CA-ARG1 Primary 32-bit integer magnitude.
           05 CSRD-CA-ARG1              PIC 9(10) VALUE 0000000000.
      * @field CSRD-CA-ARG2-SIGN Sign of ARG2 ('+' or '-').
           05 CSRD-CA-ARG2-SIGN         PIC X(1) VALUE "+".
      * @field CSRD-CA-ARG2 Secondary 32-bit integer magnitude.
           05 CSRD-CA-ARG2              PIC 9(10) VALUE 0000000000.
      * @field CSRD-CA-OUT-SLOT Newly allocated output handle slot.
           05 CSRD-CA-OUT-SLOT          PIC 9(4) VALUE 0000.
      * @field CSRD-CA-OUT-GEN Newly allocated output generation ID.
           05 CSRD-CA-OUT-GEN           PIC 9(10) VALUE 0000000000.
      * @field CSRD-CA-IN-LEN Active byte length in CSRD-CA-IN-BUF.
           05 CSRD-CA-IN-LEN            PIC 9(8) VALUE 00000000.
      * @field CSRD-CA-OUT-LEN Active byte length in CSRD-CA-OUT-BUF.
           05 CSRD-CA-OUT-LEN           PIC 9(8) VALUE 00000000.
      * @field CSRD-CA-VAL64-SIGN Sign of VAL64 ('+' or '-').
           05 CSRD-CA-VAL64-SIGN        PIC X(1) VALUE "+".
      * @field CSRD-CA-VAL64 64-bit integer magnitude (up to 19 digits).
           05 CSRD-CA-VAL64             PIC 9(19) VALUE ZEROES.
      * @field CSRD-CA-SLICE-OFF 0-based byte offset for SLICE-READ.
           05 CSRD-CA-SLICE-OFF         PIC 9(6) VALUE 000000.
      * @field CSRD-CA-TOTAL-LEN Total unpadded multi-slice byte length.
           05 CSRD-CA-TOTAL-LEN         PIC 9(6) VALUE 000000.
      * @field CSRD-CA-IN-BUF 512-byte input payload slice buffer.
           05 CSRD-CA-IN-BUF            PIC X(512) VALUE SPACES.
      * @field CSRD-CA-OUT-BUF 512-byte output payload slice buffer.
           05 CSRD-CA-OUT-BUF           PIC X(512) VALUE SPACES.

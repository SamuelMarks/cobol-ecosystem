      * @file cobol_serde_lib.cbl
      * @module cobol_serde_sdk
      * @brief Idiomatic strongly-typed COBOL SDK wrapper subprograms
      * (CSRD-*)
      * covering JSON DOM/Pointer/JSONPath/Patch/Schema/Push,
      * Enum/Level-88 <-> str,
      * Struct/Class/01-Record/Array/Scalar <-> JSON & Form, and
      * Connectionless SQL.

      * ================================================================
      * Internal Shared Safety & Error-Propagation Helpers
      * ================================================================

      * @subprogram CSRD-FILL-ERR Populate unified CSRD-ERROR envelope
      * from C status.
      * @param [in] LS-RC Raw cobol_serde_error_t status code from C89
      * FFI.
      * @param [in] LS-OP 32-byte subprogram name that executed.
      * @param [out] LS-ERR Unified CSRD-ERROR output envelope.
      * @return Populates LS-ERR tag, status, op, and human-readable
      * message.
      * @errors Sets CSRD-ERR-CODE to LS-RC; zero panics or STOP RUN.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-FILL-ERR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-STR-RC Status from cobol_serde_strerror.
       01 WS-STR-RC                            PIC S9(9) COMP-5 VALUE 0.
      * @record WS-MSG-CAP Capacity of CSRD-ERR-MSG (128 bytes).
       01 WS-MSG-CAP PIC 9(9) COMP-5 VALUE 128.
      * @record WS-MSG-LEN Written length of CSRD-ERR-MSG.
       01 WS-MSG-LEN                           PIC 9(9) COMP-5 VALUE 0.
      * @record WS-MSG Temporary 01-level diagnostic message buffer.
       01 WS-MSG                               PIC X(128) VALUE SPACES.
       LINKAGE SECTION.
      * @record LS-RC C89 status code.
       01 LS-RC                                PIC S9(9) COMP-5.
      * @record LS-OP Subprogram identifier.
       01 LS-OP                                PIC X(32).
      * @record LS-ERR Caller CSRD-ERROR envelope.
       01 LS-ERR.
      * @field LS-ERR-TAG Envelope magic tag.
           05 LS-ERR-TAG                        PIC X(8).
      * @field LS-ERR-CODE Error code.
           05 LS-ERR-CODE                       PIC S9(9) COMP-5.
      * @field LS-ERR-LINE Parse line.
           05 LS-ERR-LINE                       PIC 9(9) COMP-5.
      * @field LS-ERR-COL Parse column.
           05 LS-ERR-COL                        PIC 9(9) COMP-5.
      * @field LS-ERR-OFFSET Parse byte offset.
           05 LS-ERR-OFFSET                     PIC 9(9) COMP-5.
      * @field LS-ERR-DLEN Detail token length.
           05 LS-ERR-DLEN                       PIC 9(9) COMP-5.
      * @field LS-ERR-OP Operation name.
           05 LS-ERR-OP                         PIC X(32).
      * @field LS-ERR-MSG Diagnostic text.
           05 LS-ERR-MSG                        PIC X(128).
       PROCEDURE DIVISION USING LS-RC LS-OP LS-ERR.
      * @paragraph MAIN-PARA Populate CSRD-ERROR fields and message.
       MAIN-PARA.
           MOVE "CSRDER01" TO LS-ERR-TAG
           MOVE LS-RC TO LS-ERR-CODE
           MOVE LS-OP TO LS-ERR-OP
           IF LS-RC = 0
           MOVE 0 TO LS-ERR-LINE
           MOVE 0 TO LS-ERR-COL
           MOVE 0 TO LS-ERR-OFFSET
           MOVE 0 TO LS-ERR-DLEN
           MOVE SPACES TO LS-ERR-MSG
           ELSE
           CALL "cobol_serde_strerror"
           USING BY VALUE LS-RC
           BY REFERENCE WS-MSG
           BY VALUE WS-MSG-CAP
           BY REFERENCE WS-MSG-LEN
           RETURNING WS-STR-RC
           END-CALL
           MOVE WS-MSG TO LS-ERR-MSG
           END-IF
           GOBACK.
       END PROGRAM CSRD-FILL-ERR.

      * @subprogram CSRD-SYNC-PTR Verify 8-byte handle magic tag before
      * C call.
      * @param [in] LS-HDL Caller 24-byte handle envelope.
      * @param [in] LS-EXP Expected 8-byte magic tag for this handle
      * kind.
      * @param [out] LS-EFF-PTR Validated C pointer (or NULL on tag
      * mismatch).
      * @return Sets LS-EFF-PTR to LS-IN-PTR when LS-TAG = LS-EXP, else
      * NULL.
      * @errors Tag mismatch yields NULL so C returns
      * COBOL_SERDE_ERR_INVALID_HANDLE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SYNC-PTR.
       DATA DIVISION.
       LINKAGE SECTION.
      * @record LS-HDL Caller 24-byte handle envelope.
       01 LS-HDL.
      * @field LS-TAG Actual 8-byte handle tag.
           05 LS-TAG                            PIC X(8).
      * @field LS-SLOT Legacy slot index.
           05 LS-SLOT                           PIC 9(9) COMP-5.
      * @field LS-GEN Handle generation counter.
           05 LS-GEN                            PIC 9(9) COMP-5.
      * @field LS-IN-PTR Input C pointer.
           05 LS-IN-PTR                         USAGE POINTER.
      * @record LS-EXP Expected 8-byte handle tag.
       01 LS-EXP                               PIC X(8).
      * @record LS-EFF-PTR Effective validated C pointer.
       01 LS-EFF-PTR                           USAGE POINTER.
       PROCEDURE DIVISION USING LS-HDL LS-EXP LS-EFF-PTR.
      * @paragraph MAIN-PARA Check magic tag equality.
       MAIN-PARA.
           IF LS-TAG = LS-EXP
           SET LS-EFF-PTR TO LS-IN-PTR
           ELSE
           SET LS-EFF-PTR TO NULL
           END-IF
           GOBACK.
       END PROGRAM CSRD-SYNC-PTR.

      * @subprogram CSRD-INIT-HDL Stamp or clear a handle envelope after
      * creation.
      * @param [in] LS-RC C constructor status code.
      * @param [in] LS-EXP 8-byte magic tag to stamp on success.
      * @param [in] LS-NEW-PTR Newly allocated C handle pointer.
      * @param [out] LS-HDL Target 24-byte COBOL handle envelope.
      * @return Stamps tag, generation, and pointer when LS-RC = 0;
      * clears otherwise.
      * @errors Clears handle envelope on constructor failure.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-INIT-HDL.
       DATA DIVISION.
       LINKAGE SECTION.
      * @record LS-RC Constructor return code.
       01 LS-RC                                PIC S9(9) COMP-5.
      * @record LS-EXP Expected 8-byte magic tag.
       01 LS-EXP                               PIC X(8).
      * @record LS-NEW-PTR Allocated C handle pointer.
       01 LS-NEW-PTR                           USAGE POINTER.
      * @record LS-HDL Target handle envelope.
       01 LS-HDL.
      * @field LS-HDL-TAG Handle magic tag.
           05 LS-HDL-TAG                        PIC X(8).
      * @field LS-HDL-SLOT Legacy slot index.
           05 LS-HDL-SLOT                       PIC 9(9) COMP-5.
      * @field LS-HDL-GEN Handle generation counter.
           05 LS-HDL-GEN                        PIC 9(9) COMP-5.
      * @field LS-HDL-PTR Raw C pointer.
           05 LS-HDL-PTR                        USAGE POINTER.
       PROCEDURE DIVISION USING LS-RC LS-EXP LS-NEW-PTR LS-HDL.
      * @paragraph MAIN-PARA Stamp or scrub handle record.
       MAIN-PARA.
           IF LS-RC = 0
           MOVE LS-EXP TO LS-HDL-TAG
           MOVE 0 TO LS-HDL-SLOT
           MOVE 1 TO LS-HDL-GEN
           SET LS-HDL-PTR TO LS-NEW-PTR
           ELSE
           MOVE SPACES TO LS-HDL-TAG
           MOVE 0 TO LS-HDL-SLOT
           MOVE 0 TO LS-HDL-GEN
           SET LS-HDL-PTR TO NULL
           END-IF
           GOBACK.
       END PROGRAM CSRD-INIT-HDL.

      * @subprogram CSRD-SCRUB-HDL Scrub freed handle envelope on
      * successful destroy.
      * @param [in] LS-RC Destructor return code.
      * @param [inout] LS-HDL Handle envelope to scrub when LS-RC = 0.
      * @return Marks tag as "CSRDFREE" and pointer as NULL on success.
      * @errors Preserves envelope if destructor rejected handle.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SCRUB-HDL.
       DATA DIVISION.
       LINKAGE SECTION.
      * @record LS-RC Destructor return code.
       01 LS-RC                                PIC S9(9) COMP-5.
      * @record LS-HDL Handle envelope to scrub.
       01 LS-HDL.
      * @field LS-HDL-TAG Handle magic tag.
           05 LS-HDL-TAG                        PIC X(8).
      * @field LS-HDL-SLOT Legacy slot index.
           05 LS-HDL-SLOT                       PIC 9(9) COMP-5.
      * @field LS-HDL-GEN Handle generation counter.
           05 LS-HDL-GEN                        PIC 9(9) COMP-5.
      * @field LS-HDL-PTR Raw C pointer.
           05 LS-HDL-PTR                        USAGE POINTER.
       PROCEDURE DIVISION USING LS-RC LS-HDL.
      * @paragraph MAIN-PARA Zero-scrub destroyed handle.
       MAIN-PARA.
           IF LS-RC = 0
           MOVE "CSRDFREE" TO LS-HDL-TAG
           MOVE 0 TO LS-HDL-SLOT
           MOVE 0 TO LS-HDL-GEN
           SET LS-HDL-PTR TO NULL
           END-IF
           GOBACK.
       END PROGRAM CSRD-SCRUB-HDL.

      * ================================================================
      * Family 1: JSON Core, Query, Patch, Schema & Non-Blocking Push
      * ================================================================

      * @subprogram CSRD-JSON-PARSE Parse UTF-8 JSON buffer into
      * CSRD-VAL-HDL.
      * @param [in] LS-JSON Source JSON text buffer.
      * @param [in] LS-LEN Byte length of LS-JSON.
      * @param [in] LS-TRIM Non-zero to trim trailing COBOL spaces.
      * @param [out] LS-VAL-HDL Output JSON value handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope (includes
      * line/col on error).
      * @return Populates LS-VAL-HDL on CSRD-OK.
      * @errors CSRD-ERR-PARSE with 1-based line, column, and byte
      * offset.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-JSON-PARSE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR New C value pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-JSON-PARSE".
      * @record WS-DIAG Parse diagnostics mirror.
       01 WS-DIAG.
      * @field WS-DG-CODE Error code.
           05 WS-DG-CODE PIC S9(9) COMP-5 VALUE 0.
      * @field WS-DG-LINE 1-based line.
           05 WS-DG-LINE                        PIC 9(9) COMP-5 VALUE 0.
      * @field WS-DG-COL 1-based column.
           05 WS-DG-COL                         PIC 9(9) COMP-5 VALUE 0.
      * @field WS-DG-OFF 0-based byte offset.
           05 WS-DG-OFF                         PIC 9(9) COMP-5 VALUE 0.
      * @field WS-DG-DLEN Detail length.
           05 WS-DG-DLEN                        PIC 9(9) COMP-5 VALUE 0.
      * @field WS-DG-RSV Reserved.
           05 WS-DG-RSV                         PIC 9(9) COMP-5 VALUE 0.
       LINKAGE SECTION.
      * @record LS-JSON Source JSON character buffer.
       01 LS-JSON                              PIC X(65536).
      * @record LS-LEN Byte length of LS-JSON.
       01 LS-LEN                               PIC 9(9) COMP-5.
      * @record LS-TRIM Trim trailing spaces flag.
       01 LS-TRIM                              PIC S9(9) COMP-5.
      * @record LS-VAL-HDL Output value handle.
       01 LS-VAL-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR.
      * @field LS-E-TAG Tag.
           05 LS-E-TAG                          PIC X(8).
      * @field LS-E-CODE Code.
           05 LS-E-CODE                         PIC S9(9) COMP-5.
      * @field LS-E-LINE Line.
           05 LS-E-LINE                         PIC 9(9) COMP-5.
      * @field LS-E-COL Column.
           05 LS-E-COL                          PIC 9(9) COMP-5.
      * @field LS-E-OFF Offset.
           05 LS-E-OFF                          PIC 9(9) COMP-5.
      * @field LS-E-DLEN Detail len.
           05 LS-E-DLEN                         PIC 9(9) COMP-5.
      * @field LS-E-OP Op.
           05 LS-E-OP                           PIC X(32).
      * @field LS-E-MSG Message.
           05 LS-E-MSG                          PIC X(128).
       PROCEDURE DIVISION USING LS-JSON LS-LEN LS-TRIM LS-VAL-HDL
               LS-ERR.
      * @paragraph MAIN-PARA Parse JSON and transfer diagnostics.
       MAIN-PARA.
           SET WS-PTR TO NULL
           CALL "cobol_serde_json_parse"
           USING BY REFERENCE LS-JSON
           BY VALUE LS-LEN
           BY VALUE LS-TRIM
           BY REFERENCE WS-PTR
           BY REFERENCE WS-DIAG
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-PTR LS-VAL-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           MOVE WS-DG-LINE TO LS-E-LINE
           MOVE WS-DG-COL TO LS-E-COL
           MOVE WS-DG-OFF TO LS-E-OFF
           MOVE WS-DG-DLEN TO LS-E-DLEN
           GOBACK.
       END PROGRAM CSRD-JSON-PARSE.

      * @subprogram CSRD-JSON-PARSE-O Parse JSON with
      * CSRD-PARSE-OPTS-REC options.
      * @param [in] LS-JSON Source JSON text buffer.
      * @param [in] LS-LEN Byte length of LS-JSON.
      * @param [in] LS-TRIM Trim trailing spaces flag.
      * @param [in] LS-OPTS 16-byte CSRD-PARSE-OPTS-REC options block.
      * @param [out] LS-VAL-HDL Output JSON value handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-VAL-HDL on CSRD-OK.
      * @errors CSRD-ERR-PARSE, CSRD-ERR-DUP-KEY, or
      * CSRD-ERR-DEPTH-LIMIT.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-JSON-PARSE-O.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR New C value pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-JSON-PARSE-O".
      * @record WS-DIAG Parse diagnostics mirror.
       01 WS-DIAG.
      * @field WS-DG-CODE Error code.
           05 WS-DG-CODE PIC S9(9) COMP-5 VALUE 0.
      * @field WS-DG-LINE 1-based line.
           05 WS-DG-LINE                        PIC 9(9) COMP-5 VALUE 0.
      * @field WS-DG-COL 1-based column.
           05 WS-DG-COL                         PIC 9(9) COMP-5 VALUE 0.
      * @field WS-DG-OFF 0-based byte offset.
           05 WS-DG-OFF                         PIC 9(9) COMP-5 VALUE 0.
      * @field WS-DG-DLEN Detail length.
           05 WS-DG-DLEN                        PIC 9(9) COMP-5 VALUE 0.
      * @field WS-DG-RSV Reserved.
           05 WS-DG-RSV                         PIC 9(9) COMP-5 VALUE 0.
       LINKAGE SECTION.
      * @record LS-JSON Source JSON buffer.
       01 LS-JSON                              PIC X(65536).
      * @record LS-LEN Byte length of LS-JSON.
       01 LS-LEN                               PIC 9(9) COMP-5.
      * @record LS-TRIM Trim flag.
       01 LS-TRIM                              PIC S9(9) COMP-5.
      * @record LS-OPTS Parse options struct.
       01 LS-OPTS                              PIC X(16).
      * @record LS-VAL-HDL Output value handle.
       01 LS-VAL-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR.
      * @field LS-E-TAG Tag.
           05 LS-E-TAG                          PIC X(8).
      * @field LS-E-CODE Code.
           05 LS-E-CODE                         PIC S9(9) COMP-5.
      * @field LS-E-LINE Line.
           05 LS-E-LINE                         PIC 9(9) COMP-5.
      * @field LS-E-COL Column.
           05 LS-E-COL                          PIC 9(9) COMP-5.
      * @field LS-E-OFF Offset.
           05 LS-E-OFF                          PIC 9(9) COMP-5.
      * @field LS-E-DLEN Detail len.
           05 LS-E-DLEN                         PIC 9(9) COMP-5.
      * @field LS-E-OP Op.
           05 LS-E-OP                           PIC X(32).
      * @field LS-E-MSG Message.
           05 LS-E-MSG                          PIC X(128).
       PROCEDURE DIVISION USING LS-JSON LS-LEN LS-TRIM LS-OPTS
               LS-VAL-HDL LS-ERR.
      * @paragraph MAIN-PARA Parse JSON with custom options.
       MAIN-PARA.
           SET WS-PTR TO NULL
           CALL "cobol_serde_json_parse_opts"
           USING BY REFERENCE LS-JSON
           BY VALUE LS-LEN
           BY VALUE LS-TRIM
           BY REFERENCE LS-OPTS
           BY REFERENCE WS-PTR
           BY REFERENCE WS-DIAG
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-PTR LS-VAL-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           MOVE WS-DG-LINE TO LS-E-LINE
           MOVE WS-DG-COL TO LS-E-COL
           MOVE WS-DG-OFF TO LS-E-OFF
           MOVE WS-DG-DLEN TO LS-E-DLEN
           GOBACK.
       END PROGRAM CSRD-JSON-PARSE-O.

      * @subprogram CSRD-JSON-SER Serialize CSRD-VAL-HDL to
      * compact/pretty/JCS JSON.
      * @param [in] LS-VAL-HDL Input JSON value handle.
      * @param [in] LS-MODE Serialization mode (0=compact, 1=pretty,
      * 2=JCS).
      * @param [out] LS-OUT-BUF Destination space-padded buffer.
      * @param [in] LS-BUF-CAP Capacity of LS-OUT-BUF in bytes.
      * @param [out] LS-OUT-LEN Unpadded JSON byte length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes JSON text to LS-OUT-BUF and exact length to
      * LS-OUT-LEN.
      * @errors CSRD-ERR-INVALID-HANDLE or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-JSON-SER.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated C value pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-JSON-SER".
       LINKAGE SECTION.
      * @record LS-VAL-HDL Input JSON value handle.
       01 LS-VAL-HDL                           PIC X(24).
      * @record LS-MODE Serialization mode.
       01 LS-MODE                              PIC S9(9) COMP-5.
      * @record LS-OUT-BUF Output JSON buffer.
       01 LS-OUT-BUF                           PIC X(65536).
      * @record LS-BUF-CAP Buffer capacity.
       01 LS-BUF-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output unpadded length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-VAL-HDL LS-MODE LS-OUT-BUF LS-BUF-CAP
           LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Validate handle and serialize JSON.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-VAL-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_json_serialize"
           USING BY VALUE WS-PTR
           BY VALUE LS-MODE
           BY REFERENCE LS-OUT-BUF
           BY VALUE LS-BUF-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-JSON-SER.

      * @subprogram CSRD-JSON-JCS Serialize CSRD-VAL-HDL in RFC 8785
      * Canonical JCS.
      * @param [in] LS-VAL-HDL Input JSON value handle.
      * @param [out] LS-OUT-BUF Destination space-padded JCS buffer.
      * @param [in] LS-BUF-CAP Capacity of LS-OUT-BUF in bytes.
      * @param [out] LS-OUT-LEN Unpadded JCS byte length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes deterministic sorted-key RFC 8785 JCS JSON.
      * @errors CSRD-ERR-INVALID-HANDLE or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-JSON-JCS.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-JCS-MODE RFC 8785 JCS mode constant (2).
       01 WS-JCS-MODE                          PIC S9(9) COMP-5 VALUE 2.
      * @record WS-PTR Validated C value pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-JSON-JCS".
       LINKAGE SECTION.
      * @record LS-VAL-HDL Input JSON value handle.
       01 LS-VAL-HDL                           PIC X(24).
      * @record LS-OUT-BUF Output JCS buffer.
       01 LS-OUT-BUF                           PIC X(65536).
      * @record LS-BUF-CAP Buffer capacity.
       01 LS-BUF-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output unpadded length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-VAL-HDL LS-OUT-BUF LS-BUF-CAP
               LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Serialize JSON in canonical JCS mode.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-VAL-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_json_serialize"
           USING BY VALUE WS-PTR
           BY VALUE WS-JCS-MODE
           BY REFERENCE LS-OUT-BUF
           BY VALUE LS-BUF-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-JSON-JCS.

      * @subprogram CSRD-NDJ-PARSE Parse multi-line NDJSON text into
      * JSONArray value.
      * @param [in] LS-NDJ Multi-line NDJSON input buffer.
      * @param [in] LS-LEN Byte length of LS-NDJ.
      * @param [out] LS-ARR-VAL-HDL Output JSONArray value handle
      * ("CSRDVL01").
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-ARR-VAL-HDL on CSRD-OK.
      * @errors CSRD-ERR-PARSE on malformed JSON line.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-NDJ-PARSE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Output C value pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-NDJ-PARSE".
       LINKAGE SECTION.
      * @record LS-NDJ Multi-line NDJSON buffer.
       01 LS-NDJ                               PIC X(65536).
      * @record LS-LEN Byte length of LS-NDJ.
       01 LS-LEN                               PIC 9(9) COMP-5.
      * @record LS-ARR-VAL-HDL Output JSONArray value handle.
       01 LS-ARR-VAL-HDL                       PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-NDJ LS-LEN LS-ARR-VAL-HDL LS-ERR.
      * @paragraph MAIN-PARA Parse NDJSON lines into array value.
       MAIN-PARA.
           SET WS-PTR TO NULL
           CALL "cobol_serde_ndjson_parse_str"
           USING BY REFERENCE LS-NDJ
           BY VALUE LS-LEN
           BY REFERENCE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-PTR LS-ARR-VAL-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-NDJ-PARSE.

      * @subprogram CSRD-NDJ-SER Serialize JSONArray value handle into
      * NDJSON text.
      * @param [in] LS-ARR-VAL-HDL Input JSONArray value handle.
      * @param [out] LS-OUT-BUF Destination NDJSON buffer.
      * @param [in] LS-BUF-CAP Capacity of LS-OUT-BUF in bytes.
      * @param [out] LS-OUT-LEN Unpadded NDJSON length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes newline-delimited JSON lines to LS-OUT-BUF.
      * @errors CSRD-ERR-TYPE-MISMATCH or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-NDJ-SER.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-FRC Array view free return status.
       01 WS-FRC                               PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated C value pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-APTR Borrowed C array view pointer.
       01 WS-APTR                              USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-NDJ-SER".
       LINKAGE SECTION.
      * @record LS-ARR-VAL-HDL Input JSONArray value handle.
       01 LS-ARR-VAL-HDL                       PIC X(24).
      * @record LS-OUT-BUF Output NDJSON buffer.
       01 LS-OUT-BUF                           PIC X(65536).
      * @record LS-BUF-CAP Buffer capacity.
       01 LS-BUF-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ARR-VAL-HDL LS-OUT-BUF LS-BUF-CAP
               LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Serialize JSONArray to NDJSON.
       MAIN-PARA.
           SET WS-APTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-ARR-VAL-HDL WS-TAG WS-PTR
               END-CALL
           CALL "cobol_serde_val_as_array"
           USING BY VALUE WS-PTR
           BY REFERENCE WS-APTR
           RETURNING WS-RC
           END-CALL
           IF WS-RC = 0
           CALL "cobol_serde_ndjson_serialize"
           USING BY VALUE WS-APTR
           BY REFERENCE LS-OUT-BUF
           BY VALUE LS-BUF-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "cobol_serde_arr_free"
           USING BY VALUE WS-APTR
           RETURNING WS-FRC
           END-CALL
           END-IF
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-NDJ-SER.

      * @subprogram CSRD-VAL-TYPE Inspect JSON DOM value kind
      * discriminant.
      * @param [in] LS-VAL-HDL Input JSON value handle.
      * @param [out] LS-OUT-KIND Receives cobol_serde_json_type_t
      * (1..6).
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-KIND on CSRD-OK.
      * @errors CSRD-ERR-INVALID-HANDLE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-VAL-TYPE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-VAL-TYPE".
       LINKAGE SECTION.
      * @record LS-VAL-HDL Input value handle.
       01 LS-VAL-HDL                           PIC X(24).
      * @record LS-OUT-KIND Output JSON type enum.
       01 LS-OUT-KIND                          PIC S9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-VAL-HDL LS-OUT-KIND LS-ERR.
      * @paragraph MAIN-PARA Query JSON node kind.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-VAL-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_val_get_type"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-OUT-KIND
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-VAL-TYPE.

      * @subprogram CSRD-VAL-NEW-OBJ Construct a new empty JSONObject
      * value handle.
      * @param [out] LS-VAL-HDL Output JSON value handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-VAL-HDL on CSRD-OK.
      * @errors CSRD-ERR-MEMORY.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-VAL-NEW-OBJ.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR New value pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-VAL-NEW-OBJ".
       LINKAGE SECTION.
      * @record LS-VAL-HDL Output value handle.
       01 LS-VAL-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-VAL-HDL LS-ERR.
      * @paragraph MAIN-PARA Allocate empty JSONObject value.
       MAIN-PARA.
           SET WS-PTR TO NULL
           CALL "cobol_serde_val_new_object"
           USING BY REFERENCE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-PTR LS-VAL-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-VAL-NEW-OBJ.

      * @subprogram CSRD-VAL-NEW-STR Construct a JSONString value handle
      * from PIC X.
      * @param [in] LS-STR Source string buffer.
      * @param [in] LS-LEN Byte length of LS-STR.
      * @param [in] LS-TRIM Trim trailing spaces flag.
      * @param [out] LS-VAL-HDL Output JSON value handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-VAL-HDL on CSRD-OK.
      * @errors CSRD-ERR-MEMORY.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-VAL-NEW-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR New value pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-VAL-NEW-STR".
       LINKAGE SECTION.
      * @record LS-STR Source string buffer.
       01 LS-STR                               PIC X(65536).
      * @record LS-LEN Byte length of LS-STR.
       01 LS-LEN                               PIC 9(9) COMP-5.
      * @record LS-TRIM Trim flag.
       01 LS-TRIM                              PIC S9(9) COMP-5.
      * @record LS-VAL-HDL Output value handle.
       01 LS-VAL-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-STR LS-LEN LS-TRIM LS-VAL-HDL LS-ERR.
      * @paragraph MAIN-PARA Allocate JSONString value.
       MAIN-PARA.
           SET WS-PTR TO NULL
           CALL "cobol_serde_val_new_str"
           USING BY REFERENCE LS-STR
           BY VALUE LS-LEN
           BY VALUE LS-TRIM
           BY REFERENCE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-PTR LS-VAL-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-VAL-NEW-STR.

      * @subprogram CSRD-VAL-GET-STR Extract UTF-8 string from
      * CSRD-VAL-HDL.
      * @param [in] LS-VAL-HDL Input JSON value handle.
      * @param [out] LS-OUT-BUF Destination space-padded buffer.
      * @param [in] LS-BUF-CAP Capacity of LS-OUT-BUF in bytes.
      * @param [out] LS-OUT-LEN Unpadded string byte length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Copies JSONString content into LS-OUT-BUF.
      * @errors CSRD-ERR-TYPE-MISMATCH or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-VAL-GET-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-VAL-GET-STR".
       LINKAGE SECTION.
      * @record LS-VAL-HDL Input value handle.
       01 LS-VAL-HDL                           PIC X(24).
      * @record LS-OUT-BUF Output string buffer.
       01 LS-OUT-BUF                           PIC X(65536).
      * @record LS-BUF-CAP Buffer capacity.
       01 LS-BUF-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output string length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-VAL-HDL LS-OUT-BUF LS-BUF-CAP
               LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Read string scalar from JSON value.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-VAL-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_val_get_str"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-OUT-BUF
           BY VALUE LS-BUF-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-VAL-GET-STR.

      * @subprogram CSRD-VAL-GET-I64 Extract signed 64-bit integer from
      * CSRD-VAL-HDL.
      * @param [in] LS-VAL-HDL Input JSON value handle.
      * @param [out] LS-OUT-I64 Output signed 64-bit integer.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-I64 on CSRD-OK.
      * @errors CSRD-ERR-TYPE-MISMATCH or CSRD-ERR-NUMERIC-OVERFLOW.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-VAL-GET-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-VAL-GET-I64".
       LINKAGE SECTION.
      * @record LS-VAL-HDL Input value handle.
       01 LS-VAL-HDL                           PIC X(24).
      * @record LS-OUT-I64 Output 64-bit integer.
       01 LS-OUT-I64                           PIC S9(18) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-VAL-HDL LS-OUT-I64 LS-ERR.
      * @paragraph MAIN-PARA Read i64 scalar from JSON value.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-VAL-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_val_get_i64"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-OUT-I64
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-VAL-GET-I64.

      * @subprogram CSRD-VAL-AS-OBJ Borrow CSRD-OBJ-HDL view from
      * CSRD-VAL-HDL.
      * @param [in] LS-VAL-HDL Input JSONObject value handle.
      * @param [out] LS-OBJ-HDL Output JSON object view handle
      * ("CSRDOB01").
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OBJ-HDL on CSRD-OK.
      * @errors CSRD-ERR-TYPE-MISMATCH if value is not JSONObject.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-VAL-AS-OBJ.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-VPTR Validated value pointer.
       01 WS-VPTR                              USAGE POINTER VALUE NULL.
      * @record WS-OPTR New object view pointer.
       01 WS-OPTR                              USAGE POINTER VALUE NULL.
      * @record WS-VTAG Expected value tag.
       01 WS-VTAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OTAG Output object tag.
       01 WS-OTAG PIC X(8) VALUE "CSRDOB01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-VAL-AS-OBJ".
       LINKAGE SECTION.
      * @record LS-VAL-HDL Input value handle.
       01 LS-VAL-HDL                           PIC X(24).
      * @record LS-OBJ-HDL Output object handle.
       01 LS-OBJ-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-VAL-HDL LS-OBJ-HDL LS-ERR.
      * @paragraph MAIN-PARA Borrow object view from value.
       MAIN-PARA.
           SET WS-OPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-VAL-HDL WS-VTAG WS-VPTR
               END-CALL
           CALL "cobol_serde_val_as_object"
           USING BY VALUE WS-VPTR
           BY REFERENCE WS-OPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-OTAG WS-OPTR LS-OBJ-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-VAL-AS-OBJ.

      * @subprogram CSRD-VAL-AS-ARR Borrow CSRD-ARR-HDL view from
      * CSRD-VAL-HDL.
      * @param [in] LS-VAL-HDL Input JSONArray value handle.
      * @param [out] LS-ARR-HDL Output JSON array view handle
      * ("CSRDAR01").
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-ARR-HDL on CSRD-OK.
      * @errors CSRD-ERR-TYPE-MISMATCH if value is not JSONArray.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-VAL-AS-ARR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-VPTR Validated value pointer.
       01 WS-VPTR                              USAGE POINTER VALUE NULL.
      * @record WS-APTR New array view pointer.
       01 WS-APTR                              USAGE POINTER VALUE NULL.
      * @record WS-VTAG Expected value tag.
       01 WS-VTAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-ATAG Output array tag.
       01 WS-ATAG PIC X(8) VALUE "CSRDAR01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-VAL-AS-ARR".
       LINKAGE SECTION.
      * @record LS-VAL-HDL Input value handle.
       01 LS-VAL-HDL                           PIC X(24).
      * @record LS-ARR-HDL Output array handle.
       01 LS-ARR-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-VAL-HDL LS-ARR-HDL LS-ERR.
      * @paragraph MAIN-PARA Borrow array view from value.
       MAIN-PARA.
           SET WS-APTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-VAL-HDL WS-VTAG WS-VPTR
               END-CALL
           CALL "cobol_serde_val_as_array"
           USING BY VALUE WS-VPTR
           BY REFERENCE WS-APTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-ATAG WS-APTR LS-ARR-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-VAL-AS-ARR.

      * @subprogram CSRD-VAL-FREE Destroy CSRD-VAL-HDL and scrub handle
      * envelope.
      * @param [inout] LS-VAL-HDL JSON value handle to destroy.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Scrubs LS-VAL-HDL to "CSRDFREE" on CSRD-OK.
      * @errors CSRD-ERR-INVALID-HANDLE or CSRD-ERR-STALE-HANDLE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-VAL-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-VAL-FREE".
       LINKAGE SECTION.
      * @record LS-VAL-HDL Value handle to destroy.
       01 LS-VAL-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-VAL-HDL LS-ERR.
      * @paragraph MAIN-PARA Free JSON value handle.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-VAL-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_val_free"
           USING BY VALUE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-SCRUB-HDL" USING WS-RC LS-VAL-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-VAL-FREE.

      * @subprogram CSRD-OBJ-GET-STR Read string member by key from
      * CSRD-OBJ-HDL.
      * @param [in] LS-OBJ-HDL Input JSON object handle.
      * @param [in] LS-KEY Key buffer.
      * @param [in] LS-KEY-LEN Key length in bytes.
      * @param [out] LS-OUT-BUF Destination space-padded buffer.
      * @param [in] LS-BUF-CAP Capacity of LS-OUT-BUF.
      * @param [out] LS-OUT-LEN Unpadded value byte length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Copies member string into LS-OUT-BUF.
      * @errors CSRD-ERR-NOT-FOUND, CSRD-ERR-TYPE-MISMATCH, or
      * CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-OBJ-GET-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated object pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDOB01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-OBJ-GET-STR".
       LINKAGE SECTION.
      * @record LS-OBJ-HDL Input object handle.
       01 LS-OBJ-HDL                           PIC X(24).
      * @record LS-KEY Key buffer.
       01 LS-KEY                               PIC X(1024).
      * @record LS-KEY-LEN Key length.
       01 LS-KEY-LEN                           PIC 9(9) COMP-5.
      * @record LS-OUT-BUF Output string buffer.
       01 LS-OUT-BUF                           PIC X(65536).
      * @record LS-BUF-CAP Buffer capacity.
       01 LS-BUF-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-OBJ-HDL LS-KEY LS-KEY-LEN LS-OUT-BUF
               LS-BUF-CAP
           LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Read object member string.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-OBJ-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_obj_get_str"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-KEY
           BY VALUE LS-KEY-LEN
           BY REFERENCE LS-OUT-BUF
           BY VALUE LS-BUF-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-OBJ-GET-STR.

      * @subprogram CSRD-OBJ-SET-STR Set string member on CSRD-OBJ-HDL.
      * @param [inout] LS-OBJ-HDL Target JSON object handle.
      * @param [in] LS-KEY Key buffer.
      * @param [in] LS-KEY-LEN Key byte length.
      * @param [in] LS-VAL Value string buffer.
      * @param [in] LS-VAL-LEN Value byte length.
      * @param [in] LS-TRIM Trim trailing spaces flag.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Inserts or updates member key in LS-OBJ-HDL.
      * @errors CSRD-ERR-INVALID-HANDLE or CSRD-ERR-MEMORY.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-OBJ-SET-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated object pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDOB01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-OBJ-SET-STR".
       LINKAGE SECTION.
      * @record LS-OBJ-HDL Target object handle.
       01 LS-OBJ-HDL                           PIC X(24).
      * @record LS-KEY Key buffer.
       01 LS-KEY                               PIC X(1024).
      * @record LS-KEY-LEN Key length.
       01 LS-KEY-LEN                           PIC 9(9) COMP-5.
      * @record LS-VAL Value buffer.
       01 LS-VAL                               PIC X(65536).
      * @record LS-VAL-LEN Value length.
       01 LS-VAL-LEN                           PIC 9(9) COMP-5.
      * @record LS-TRIM Trim flag.
       01 LS-TRIM                              PIC S9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-OBJ-HDL LS-KEY LS-KEY-LEN LS-VAL
               LS-VAL-LEN
           LS-TRIM LS-ERR.
      * @paragraph MAIN-PARA Set object member string.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-OBJ-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_obj_set_str"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-KEY
           BY VALUE LS-KEY-LEN
           BY REFERENCE LS-VAL
           BY VALUE LS-VAL-LEN
           BY VALUE LS-TRIM
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-OBJ-SET-STR.

      * @subprogram CSRD-OBJ-FREE Destroy CSRD-OBJ-HDL view handle.
      * @param [inout] LS-OBJ-HDL JSON object view handle to destroy.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Scrubs LS-OBJ-HDL to "CSRDFREE" on CSRD-OK.
      * @errors CSRD-ERR-INVALID-HANDLE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-OBJ-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDOB01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-OBJ-FREE".
       LINKAGE SECTION.
      * @record LS-OBJ-HDL Object handle to free.
       01 LS-OBJ-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-OBJ-HDL LS-ERR.
      * @paragraph MAIN-PARA Free object view handle.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-OBJ-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_obj_free"
           USING BY VALUE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-SCRUB-HDL" USING WS-RC LS-OBJ-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-OBJ-FREE.

      * @subprogram CSRD-ARR-COUNT Query element count of CSRD-ARR-HDL.
      * @param [in] LS-ARR-HDL Input JSON array handle.
      * @param [out] LS-OUT-CNT Receives element count.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-CNT on CSRD-OK.
      * @errors CSRD-ERR-INVALID-HANDLE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ARR-COUNT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDAR01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-ARR-COUNT".
       LINKAGE SECTION.
      * @record LS-ARR-HDL Input array handle.
       01 LS-ARR-HDL                           PIC X(24).
      * @record LS-OUT-CNT Output count.
       01 LS-OUT-CNT                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ARR-HDL LS-OUT-CNT LS-ERR.
      * @paragraph MAIN-PARA Query array element count.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-ARR-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_arr_count"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-OUT-CNT
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-ARR-COUNT.

      * @subprogram CSRD-ARR-FREE Destroy CSRD-ARR-HDL view handle.
      * @param [inout] LS-ARR-HDL JSON array view handle to destroy.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Scrubs LS-ARR-HDL to "CSRDFREE" on CSRD-OK.
      * @errors CSRD-ERR-INVALID-HANDLE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ARR-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDAR01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-ARR-FREE".
       LINKAGE SECTION.
      * @record LS-ARR-HDL Array handle to free.
       01 LS-ARR-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ARR-HDL LS-ERR.
      * @paragraph MAIN-PARA Free array view handle.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-ARR-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_arr_free"
           USING BY VALUE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-SCRUB-HDL" USING WS-RC LS-ARR-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-ARR-FREE.

      * @subprogram CSRD-PTR-GET Evaluate RFC 6901 JSON Pointer on
      * CSRD-VAL-HDL.
      * @param [in] LS-ROOT-HDL Root JSON value handle.
      * @param [in] LS-PTR-STR RFC 6901 JSON Pointer string (e.g.
      * "/a/0/b").
      * @param [in] LS-PTR-LEN Byte length of LS-PTR-STR.
      * @param [out] LS-OUT-VAL-HDL Borrowed target JSON value handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-VAL-HDL on CSRD-OK.
      * @errors CSRD-ERR-POINTER-SYNTAX or CSRD-ERR-NOT-FOUND.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-PTR-GET.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-RPTR Validated root pointer.
       01 WS-RPTR                              USAGE POINTER VALUE NULL.
      * @record WS-OPTR Output child pointer.
       01 WS-OPTR                              USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-PTR-GET".
       LINKAGE SECTION.
      * @record LS-ROOT-HDL Root JSON value handle.
       01 LS-ROOT-HDL                          PIC X(24).
      * @record LS-PTR-STR JSON Pointer expression.
       01 LS-PTR-STR                           PIC X(1024).
      * @record LS-PTR-LEN Byte length of LS-PTR-STR.
       01 LS-PTR-LEN                           PIC 9(9) COMP-5.
      * @record LS-OUT-VAL-HDL Output child value handle.
       01 LS-OUT-VAL-HDL                       PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ROOT-HDL LS-PTR-STR LS-PTR-LEN
               LS-OUT-VAL-HDL
       LS-ERR.
      * @paragraph MAIN-PARA Resolve RFC 6901 JSON Pointer.
       MAIN-PARA.
           SET WS-OPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-ROOT-HDL WS-TAG WS-RPTR
               END-CALL
           CALL "cobol_serde_ptr_get"
           USING BY VALUE WS-RPTR
           BY REFERENCE LS-PTR-STR
           BY VALUE LS-PTR-LEN
           BY REFERENCE WS-OPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-OPTR
               LS-OUT-VAL-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-PTR-GET.

      * @subprogram CSRD-PATH-GET Evaluate RFC 9535 JSONPath
      * single-match query.
      * @param [in] LS-ROOT-HDL Root JSON value handle.
      * @param [in] LS-EXPR RFC 9535 JSONPath expression.
      * @param [in] LS-EXPR-LEN Byte length of LS-EXPR.
      * @param [out] LS-OUT-VAL-HDL Output matched JSON value handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-VAL-HDL on CSRD-OK.
      * @errors CSRD-ERR-JSONPATH-SYNTAX or CSRD-ERR-NOT-FOUND.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-PATH-GET.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-RPTR Validated root pointer.
       01 WS-RPTR                              USAGE POINTER VALUE NULL.
      * @record WS-OPTR Output child pointer.
       01 WS-OPTR                              USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-PATH-GET".
       LINKAGE SECTION.
      * @record LS-ROOT-HDL Root JSON value handle.
       01 LS-ROOT-HDL                          PIC X(24).
      * @record LS-EXPR JSONPath expression.
       01 LS-EXPR                              PIC X(1024).
      * @record LS-EXPR-LEN Expression length.
       01 LS-EXPR-LEN                          PIC 9(9) COMP-5.
      * @record LS-OUT-VAL-HDL Output value handle.
       01 LS-OUT-VAL-HDL                       PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ROOT-HDL LS-EXPR LS-EXPR-LEN
               LS-OUT-VAL-HDL LS-ERR.
      * @paragraph MAIN-PARA Evaluate RFC 9535 JSONPath get.
       MAIN-PARA.
           SET WS-OPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-ROOT-HDL WS-TAG WS-RPTR
               END-CALL
           CALL "cobol_serde_path_get"
           USING BY VALUE WS-RPTR
           BY REFERENCE LS-EXPR
           BY VALUE LS-EXPR-LEN
           BY REFERENCE WS-OPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-OPTR
               LS-OUT-VAL-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-PATH-GET.

      * @subprogram CSRD-PATH-QUERY Evaluate RFC 9535 JSONPath nodelist
      * query.
      * @param [in] LS-ROOT-HDL Root JSON value handle.
      * @param [in] LS-EXPR RFC 9535 JSONPath expression.
      * @param [in] LS-EXPR-LEN Byte length of LS-EXPR.
      * @param [out] LS-OUT-ARR-VAL Output JSONArray value handle of
      * matches.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-ARR-VAL on CSRD-OK.
      * @errors CSRD-ERR-JSONPATH-SYNTAX.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-PATH-QUERY.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-RPTR Validated root pointer.
       01 WS-RPTR                              USAGE POINTER VALUE NULL.
      * @record WS-OPTR Output array value pointer.
       01 WS-OPTR                              USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-PATH-QUERY".
       LINKAGE SECTION.
      * @record LS-ROOT-HDL Root JSON value handle.
       01 LS-ROOT-HDL                          PIC X(24).
      * @record LS-EXPR JSONPath expression.
       01 LS-EXPR                              PIC X(1024).
      * @record LS-EXPR-LEN Expression length.
       01 LS-EXPR-LEN                          PIC 9(9) COMP-5.
      * @record LS-OUT-ARR-VAL Output JSONArray value handle.
       01 LS-OUT-ARR-VAL                       PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ROOT-HDL LS-EXPR LS-EXPR-LEN
               LS-OUT-ARR-VAL LS-ERR.
      * @paragraph MAIN-PARA Evaluate RFC 9535 JSONPath nodelist query.
       MAIN-PARA.
           SET WS-OPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-ROOT-HDL WS-TAG WS-RPTR
               END-CALL
           CALL "cobol_serde_path_query"
           USING BY VALUE WS-RPTR
           BY REFERENCE LS-EXPR
           BY VALUE LS-EXPR-LEN
           BY REFERENCE WS-OPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-OPTR
               LS-OUT-ARR-VAL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-PATH-QUERY.

      * @subprogram CSRD-MERGE-PATCH Apply RFC 7396 JSON Merge Patch.
      * @param [in] LS-TARGET-HDL Source JSON value handle.
      * @param [in] LS-PATCH-HDL RFC 7396 Merge Patch JSON value handle.
      * @param [out] LS-OUT-VAL-HDL Output patched JSON value handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Produces newly allocated patched JSON value handle.
      * @errors CSRD-ERR-INVALID-HANDLE or CSRD-ERR-MEMORY.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-MERGE-PATCH.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-TPTR Validated target pointer.
       01 WS-TPTR                              USAGE POINTER VALUE NULL.
      * @record WS-PPTR Validated patch pointer.
       01 WS-PPTR                              USAGE POINTER VALUE NULL.
      * @record WS-OPTR Output value pointer.
       01 WS-OPTR                              USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-MERGE-PATCH".
       LINKAGE SECTION.
      * @record LS-TARGET-HDL Source document handle.
       01 LS-TARGET-HDL                        PIC X(24).
      * @record LS-PATCH-HDL Patch document handle.
       01 LS-PATCH-HDL                         PIC X(24).
      * @record LS-OUT-VAL-HDL Output patched value handle.
       01 LS-OUT-VAL-HDL                       PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TARGET-HDL LS-PATCH-HDL
               LS-OUT-VAL-HDL LS-ERR.
      * @paragraph MAIN-PARA Apply RFC 7396 Merge Patch.
       MAIN-PARA.
           SET WS-OPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-TARGET-HDL WS-TAG WS-TPTR
               END-CALL
           CALL "CSRD-SYNC-PTR" USING LS-PATCH-HDL WS-TAG WS-PPTR
               END-CALL
           CALL "cobol_serde_merge_patch"
           USING BY VALUE WS-TPTR
           BY VALUE WS-PPTR
           BY REFERENCE WS-OPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-OPTR
               LS-OUT-VAL-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-MERGE-PATCH.

      * @subprogram CSRD-APPLY-PATCH Apply RFC 6902 JSON Patch array.
      * @param [in] LS-TARGET-HDL Source JSON value handle.
      * @param [in] LS-PATCH-HDL RFC 6902 JSONArray patch handle.
      * @param [out] LS-OUT-VAL-HDL Output patched JSON value handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Produces newly allocated patched JSON value handle.
      * @errors CSRD-ERR-PATCH-FAILED or CSRD-ERR-TYPE-MISMATCH.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-APPLY-PATCH.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-TPTR Validated target pointer.
       01 WS-TPTR                              USAGE POINTER VALUE NULL.
      * @record WS-PPTR Validated patch pointer.
       01 WS-PPTR                              USAGE POINTER VALUE NULL.
      * @record WS-OPTR Output value pointer.
       01 WS-OPTR                              USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-APPLY-PATCH".
       LINKAGE SECTION.
      * @record LS-TARGET-HDL Source document handle.
       01 LS-TARGET-HDL                        PIC X(24).
      * @record LS-PATCH-HDL Patch array handle.
       01 LS-PATCH-HDL                         PIC X(24).
      * @record LS-OUT-VAL-HDL Output patched value handle.
       01 LS-OUT-VAL-HDL                       PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TARGET-HDL LS-PATCH-HDL
               LS-OUT-VAL-HDL LS-ERR.
      * @paragraph MAIN-PARA Apply RFC 6902 JSON Patch.
       MAIN-PARA.
           SET WS-OPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-TARGET-HDL WS-TAG WS-TPTR
               END-CALL
           CALL "CSRD-SYNC-PTR" USING LS-PATCH-HDL WS-TAG WS-PPTR
               END-CALL
           CALL "cobol_serde_apply_patch"
           USING BY VALUE WS-TPTR
           BY VALUE WS-PPTR
           BY REFERENCE WS-OPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-OPTR
               LS-OUT-VAL-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-APPLY-PATCH.

      * @subprogram CSRD-DIFF-PATCH Compute RFC 6902 JSON Patch diff
      * between values.
      * @param [in] LS-SRC-HDL Original JSON value handle.
      * @param [in] LS-DST-HDL Updated JSON value handle.
      * @param [out] LS-OUT-PATCH-HDL Output JSONArray patch value
      * handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Produces RFC 6902 JSON Patch array handle.
      * @errors CSRD-ERR-INVALID-HANDLE or CSRD-ERR-MEMORY.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-DIFF-PATCH.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-SPTR Source pointer.
       01 WS-SPTR                              USAGE POINTER VALUE NULL.
      * @record WS-DPTR Destination pointer.
       01 WS-DPTR                              USAGE POINTER VALUE NULL.
      * @record WS-OPTR Output patch pointer.
       01 WS-OPTR                              USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-DIFF-PATCH".
       LINKAGE SECTION.
      * @record LS-SRC-HDL Original JSON value handle.
       01 LS-SRC-HDL                           PIC X(24).
      * @record LS-DST-HDL Target JSON value handle.
       01 LS-DST-HDL                           PIC X(24).
      * @record LS-OUT-PATCH-HDL Output patch handle.
       01 LS-OUT-PATCH-HDL                     PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-SRC-HDL LS-DST-HDL LS-OUT-PATCH-HDL
               LS-ERR.
      * @paragraph MAIN-PARA Compute RFC 6902 diff patch.
       MAIN-PARA.
           SET WS-OPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-SRC-HDL WS-TAG WS-SPTR END-CALL
           CALL "CSRD-SYNC-PTR" USING LS-DST-HDL WS-TAG WS-DPTR END-CALL
           CALL "cobol_serde_diff_patch"
           USING BY VALUE WS-SPTR
           BY VALUE WS-DPTR
           BY REFERENCE WS-OPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-OPTR
               LS-OUT-PATCH-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-DIFF-PATCH.

      * @subprogram CSRD-SCHEMA-VAL Validate JSON value against Draft
      * 2020-12 Schema.
      * @param [in] LS-SCHEMA-HDL JSON Schema value handle.
      * @param [in] LS-INST-HDL Instance JSON value handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return CSRD-OK if valid against schema.
      * @errors CSRD-ERR-SCHEMA-INVALID when validation fails.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SCHEMA-VAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-SPTR Schema pointer.
       01 WS-SPTR                              USAGE POINTER VALUE NULL.
      * @record WS-IPTR Instance pointer.
       01 WS-IPTR                              USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SCHEMA-VAL".
       LINKAGE SECTION.
      * @record LS-SCHEMA-HDL Schema value handle.
       01 LS-SCHEMA-HDL                        PIC X(24).
      * @record LS-INST-HDL Instance value handle.
       01 LS-INST-HDL                          PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-SCHEMA-HDL LS-INST-HDL LS-ERR.
      * @paragraph MAIN-PARA Validate instance against JSON Schema.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-SCHEMA-HDL WS-TAG WS-SPTR
               END-CALL
           CALL "CSRD-SYNC-PTR" USING LS-INST-HDL WS-TAG WS-IPTR
               END-CALL
           CALL "cobol_serde_schema_validate"
           USING BY VALUE WS-SPTR
           BY VALUE WS-IPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SCHEMA-VAL.

      * @subprogram CSRD-PUSH-NEW Create non-blocking incremental JSON
      * push parser.
      * @param [out] LS-PUSH-HDL Output push parser handle ("CSRDPS01").
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-PUSH-HDL on CSRD-OK.
      * @errors CSRD-ERR-MEMORY.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-PUSH-NEW.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR New push pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDPS01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-PUSH-NEW".
       LINKAGE SECTION.
      * @record LS-PUSH-HDL Output push parser handle.
       01 LS-PUSH-HDL                         PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-PUSH-HDL LS-ERR.
      * @paragraph MAIN-PARA Allocate push parser handle.
       MAIN-PARA.
           SET WS-PTR TO NULL
           CALL "cobol_serde_push_new"
           USING BY REFERENCE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-PTR LS-PUSH-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-PUSH-NEW.

      * @subprogram CSRD-PUSH-FEED Feed arbitrary JSON byte chunk into
      * push parser.
      * @param [inout] LS-PUSH-HDL Push parser handle.
      * @param [in] LS-CHUNK Chunk byte buffer.
      * @param [in] LS-CHUNK-LEN Byte length of LS-CHUNK.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return CSRD-OK when chunk is accepted.
      * @errors CSRD-ERR-PARSE on syntax error.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-PUSH-FEED.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated push pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDPS01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-PUSH-FEED".
       LINKAGE SECTION.
      * @record LS-PUSH-HDL Push parser handle.
       01 LS-PUSH-HDL                          PIC X(24).
      * @record LS-CHUNK Input chunk buffer.
       01 LS-CHUNK                             PIC X(65536).
      * @record LS-CHUNK-LEN Chunk byte length.
       01 LS-CHUNK-LEN                         PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-PUSH-HDL LS-CHUNK LS-CHUNK-LEN
               LS-ERR.
      * @paragraph MAIN-PARA Feed chunk to push parser.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-PUSH-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_push_feed"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-CHUNK
           BY VALUE LS-CHUNK-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-PUSH-FEED.

      * @subprogram CSRD-PUSH-FINISH Finalize push stream and extract
      * CSRD-VAL-HDL.
      * @param [inout] LS-PUSH-HDL Push parser handle.
      * @param [out] LS-OUT-VAL-HDL Output completed JSON value handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-VAL-HDL on CSRD-OK.
      * @errors CSRD-ERR-PUSH-INCOMPLETE if document truncated.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-PUSH-FINISH.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PPTR Validated push pointer.
       01 WS-PPTR                              USAGE POINTER VALUE NULL.
      * @record WS-VPTR Output value pointer.
       01 WS-VPTR                              USAGE POINTER VALUE NULL.
      * @record WS-PTAG Expected push tag.
       01 WS-PTAG PIC X(8) VALUE "CSRDPS01".
      * @record WS-VTAG Output value tag.
       01 WS-VTAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-PUSH-FINISH".
       LINKAGE SECTION.
      * @record LS-PUSH-HDL Push parser handle.
       01 LS-PUSH-HDL                          PIC X(24).
      * @record LS-OUT-VAL-HDL Output value handle.
       01 LS-OUT-VAL-HDL                       PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-PUSH-HDL LS-OUT-VAL-HDL LS-ERR.
      * @paragraph MAIN-PARA Finalize push parser into JSON value.
       MAIN-PARA.
           SET WS-VPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-PUSH-HDL WS-PTAG WS-PPTR
               END-CALL
           CALL "cobol_serde_push_finish"
           USING BY VALUE WS-PPTR
           BY REFERENCE WS-VPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-VTAG WS-VPTR
               LS-OUT-VAL-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-PUSH-FINISH.

      * @subprogram CSRD-PUSH-FREE Destroy CSRD-PUSH-HDL push parser
      * handle.
      * @param [inout] LS-PUSH-HDL Push parser handle to destroy.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Scrubs LS-PUSH-HDL to "CSRDFREE" on CSRD-OK.
      * @errors CSRD-ERR-INVALID-HANDLE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-PUSH-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDPS01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-PUSH-FREE".
       LINKAGE SECTION.
      * @record LS-PUSH-HDL Push parser handle.
       01 LS-PUSH-HDL                          PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-PUSH-HDL LS-ERR.
      * @paragraph MAIN-PARA Free push parser handle.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-PUSH-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_push_free"
           USING BY VALUE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-SCRUB-HDL" USING WS-RC LS-PUSH-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-PUSH-FREE.

      * ================================================================
      * Family 2: Enum & Level-88 Condition <-> String / Integer & Enum
      * Arrays
      * ================================================================

      * @subprogram CSRD-ENUM-NEW Create imperative Enum / Level-88
      * descriptor.
      * @param [in] LS-NAME Enum identifier buffer.
      * @param [in] LS-NLEN Byte length of LS-NAME.
      * @param [in] LS-CASE-SENS Non-zero for case-sensitive wire
      * matching.
      * @param [out] LS-ENUM-HDL Output enum descriptor handle
      * ("CSRDEN01").
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-ENUM-HDL on CSRD-OK.
      * @errors CSRD-ERR-MEMORY or CSRD-ERR-INVALID-ARG.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ENUM-NEW.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR New enum pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDEN01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-ENUM-NEW".
       LINKAGE SECTION.
      * @record LS-NAME Enum name buffer.
       01 LS-NAME                              PIC X(256).
      * @record LS-NLEN Name length.
       01 LS-NLEN                              PIC 9(9) COMP-5.
      * @record LS-CASE-SENS Case sensitivity flag.
       01 LS-CASE-SENS                         PIC S9(9) COMP-5.
      * @record LS-ENUM-HDL Output enum handle.
       01 LS-ENUM-HDL                          PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-NAME LS-NLEN LS-CASE-SENS LS-ENUM-HDL
               LS-ERR.
      * @paragraph MAIN-PARA Allocate imperative enum descriptor.
       MAIN-PARA.
           SET WS-PTR TO NULL
           CALL "cobol_serde_enum_new"
           USING BY REFERENCE LS-NAME
           BY VALUE LS-NLEN
           BY VALUE LS-CASE-SENS
           BY REFERENCE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-PTR LS-ENUM-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-ENUM-NEW.

      * @subprogram CSRD-ENUM-ADD Add variant to CSRD-ENUM-HDL
      * descriptor.
      * @param [inout] LS-ENUM-HDL Target enum descriptor handle.
      * @param [in] LS-CNAME COBOL variant identifier.
      * @param [in] LS-CLEN Byte length of LS-CNAME.
      * @param [in] LS-WSTR Canonical wire string.
      * @param [in] LS-WLEN Byte length of LS-WSTR.
      * @param [in] LS-IVAL Integer discriminant value.
      * @param [in] LS-OTHER Non-zero for @cdd(other) fallback variant.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Registers variant on CSRD-OK.
      * @errors CSRD-ERR-DUP-KEY or CSRD-ERR-INVALID-HANDLE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ENUM-ADD.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated enum pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDEN01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-ENUM-ADD".
       LINKAGE SECTION.
      * @record LS-ENUM-HDL Enum descriptor handle.
       01 LS-ENUM-HDL                          PIC X(24).
      * @record LS-CNAME COBOL variant name.
       01 LS-CNAME                             PIC X(256).
      * @record LS-CLEN Name length.
       01 LS-CLEN                              PIC 9(9) COMP-5.
      * @record LS-WSTR Wire string.
       01 LS-WSTR                              PIC X(256).
      * @record LS-WLEN Wire length.
       01 LS-WLEN                              PIC 9(9) COMP-5.
      * @record LS-IVAL Discriminant integer.
       01 LS-IVAL                              PIC S9(9) COMP-5.
      * @record LS-OTHER Fallback flag.
       01 LS-OTHER                             PIC S9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ENUM-HDL LS-CNAME LS-CLEN LS-WSTR
               LS-WLEN
           LS-IVAL LS-OTHER LS-ERR.
      * @paragraph MAIN-PARA Register enum variant.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-ENUM-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_enum_add_variant"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-CNAME
           BY VALUE LS-CLEN
           BY REFERENCE LS-WSTR
           BY VALUE LS-WLEN
           BY VALUE LS-IVAL
           BY VALUE LS-OTHER
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-ENUM-ADD.

      * @subprogram CSRD-ENUM-ALIAS Add deserialization alias to enum
      * variant.
      * @param [inout] LS-ENUM-HDL Enum descriptor handle.
      * @param [in] LS-VIDX 0-based variant index.
      * @param [in] LS-ALIAS Alias string buffer.
      * @param [in] LS-ALEN Alias byte length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Appends accepted alias string.
      * @errors CSRD-ERR-OUT-OF-BOUNDS or CSRD-ERR-INVALID-HANDLE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ENUM-ALIAS.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated enum pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDEN01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-ENUM-ALIAS".
       LINKAGE SECTION.
      * @record LS-ENUM-HDL Enum descriptor handle.
       01 LS-ENUM-HDL                          PIC X(24).
      * @record LS-VIDX 0-based variant index.
       01 LS-VIDX                              PIC 9(9) COMP-5.
      * @record LS-ALIAS Alias string buffer.
       01 LS-ALIAS                             PIC X(256).
      * @record LS-ALEN Alias byte length.
       01 LS-ALEN                              PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ENUM-HDL LS-VIDX LS-ALIAS LS-ALEN
               LS-ERR.
      * @paragraph MAIN-PARA Register deserialization alias.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-ENUM-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_enum_add_alias"
           USING BY VALUE WS-PTR
           BY VALUE LS-VIDX
           BY REFERENCE LS-ALIAS
           BY VALUE LS-ALEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-ENUM-ALIAS.

      * @subprogram CSRD-ENUM-FR-CPY Extract level-88 enum from COBOL
      * Copybook text.
      * @param [in] LS-CPY Copybook source text.
      * @param [in] LS-CPY-LEN Byte length of LS-CPY.
      * @param [in] LS-FNAME Target parent field name.
      * @param [in] LS-FLEN Byte length of LS-FNAME.
      * @param [in] LS-FMT Copybook format (0=auto, 1=fixed, 2=free).
      * @param [in] LS-WCASE Wire naming case transform.
      * @param [out] LS-ENUM-HDL Output enum descriptor handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-ENUM-HDL from level-88 conditions.
      * @errors CSRD-ERR-NOT-FOUND or CSRD-ERR-TYPE-DEF-SYNTAX.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ENUM-FR-CPY.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR New enum pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDEN01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-ENUM-FR-CPY".
       LINKAGE SECTION.
      * @record LS-CPY Copybook source buffer.
       01 LS-CPY                               PIC X(65536).
      * @record LS-CPY-LEN Copybook byte length.
       01 LS-CPY-LEN                           PIC 9(9) COMP-5.
      * @record LS-FNAME Target field name.
       01 LS-FNAME                             PIC X(256).
      * @record LS-FLEN Field name length.
       01 LS-FLEN                              PIC 9(9) COMP-5.
      * @record LS-FMT Copybook format enum.
       01 LS-FMT                               PIC S9(9) COMP-5.
      * @record LS-WCASE Wire case style enum.
       01 LS-WCASE                             PIC S9(9) COMP-5.
      * @record LS-ENUM-HDL Output enum handle.
       01 LS-ENUM-HDL                          PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-CPY LS-CPY-LEN LS-FNAME LS-FLEN
               LS-FMT
           LS-WCASE LS-ENUM-HDL LS-ERR.
      * @paragraph MAIN-PARA Extract level-88 enum from Copybook.
       MAIN-PARA.
           SET WS-PTR TO NULL
           CALL "cobol_serde_enum_from_copybook"
           USING BY REFERENCE LS-CPY
           BY VALUE LS-CPY-LEN
           BY REFERENCE LS-FNAME
           BY VALUE LS-FLEN
           BY VALUE LS-FMT
           BY VALUE LS-WCASE
           BY REFERENCE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-PTR LS-ENUM-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-ENUM-FR-CPY.

      * @subprogram CSRD-ENUM-TO-STR Convert enum integer discriminant
      * to wire str.
      * @param [in] LS-ENUM-HDL Enum descriptor handle.
      * @param [in] LS-IVAL Integer discriminant value.
      * @param [out] LS-OUT-BUF Destination space-padded wire string
      * buffer.
      * @param [in] LS-BUF-CAP Capacity of LS-OUT-BUF.
      * @param [out] LS-OUT-LEN Unpadded wire string length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes canonical wire string to LS-OUT-BUF.
      * @errors CSRD-ERR-ENUM-UNKNOWN or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ENUM-TO-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated enum pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDEN01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-ENUM-TO-STR".
       LINKAGE SECTION.
      * @record LS-ENUM-HDL Enum descriptor handle.
       01 LS-ENUM-HDL                          PIC X(24).
      * @record LS-IVAL Discriminant value.
       01 LS-IVAL                              PIC S9(9) COMP-5.
      * @record LS-OUT-BUF Output wire string buffer.
       01 LS-OUT-BUF                           PIC X(1024).
      * @record LS-BUF-CAP Buffer capacity.
       01 LS-BUF-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output string length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ENUM-HDL LS-IVAL LS-OUT-BUF
               LS-BUF-CAP
           LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Format enum integer to wire string.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-ENUM-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_enum_to_str"
           USING BY VALUE WS-PTR
           BY VALUE LS-IVAL
           BY REFERENCE LS-OUT-BUF
           BY VALUE LS-BUF-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-ENUM-TO-STR.

      * @subprogram CSRD-ENUM-FR-STR Parse wire string or alias into
      * enum integer.
      * @param [in] LS-ENUM-HDL Enum descriptor handle.
      * @param [in] LS-STR Wire string buffer.
      * @param [in] LS-LEN Byte length of LS-STR.
      * @param [in] LS-TRIM Trim trailing spaces flag.
      * @param [out] LS-OUT-IVAL Output integer discriminant.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-IVAL on CSRD-OK.
      * @errors CSRD-ERR-ENUM-UNKNOWN.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ENUM-FR-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated enum pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDEN01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-ENUM-FR-STR".
       LINKAGE SECTION.
      * @record LS-ENUM-HDL Enum descriptor handle.
       01 LS-ENUM-HDL                          PIC X(24).
      * @record LS-STR Wire string buffer.
       01 LS-STR                               PIC X(1024).
      * @record LS-LEN Byte length of LS-STR.
       01 LS-LEN                               PIC 9(9) COMP-5.
      * @record LS-TRIM Trim flag.
       01 LS-TRIM                              PIC S9(9) COMP-5.
      * @record LS-OUT-IVAL Output integer discriminant.
       01 LS-OUT-IVAL                          PIC S9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ENUM-HDL LS-STR LS-LEN LS-TRIM
               LS-OUT-IVAL LS-ERR.
      * @paragraph MAIN-PARA Parse wire string into enum integer.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-ENUM-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_enum_from_str"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-STR
           BY VALUE LS-LEN
           BY VALUE LS-TRIM
           BY REFERENCE LS-OUT-IVAL
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-ENUM-FR-STR.

      * @subprogram CSRD-ENUM-FLD-STR Convert raw COBOL level-88 field
      * bytes to str.
      * @param [in] LS-ENUM-HDL Copybook-extracted enum descriptor
      * handle.
      * @param [in] LS-FLD Raw COBOL field bytes.
      * @param [in] LS-FLEN Byte length of LS-FLD.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-BUF Destination canonical wire string
      * buffer.
      * @param [in] LS-BUF-CAP Capacity of LS-OUT-BUF.
      * @param [out] LS-OUT-LEN Unpadded wire string length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Emits matched level-88 canonical wire string.
      * @errors CSRD-ERR-ENUM-UNKNOWN.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ENUM-FLD-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated enum pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDEN01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-ENUM-FLD-STR".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-ENUM-HDL Enum descriptor handle.
       01 LS-ENUM-HDL                          PIC X(24).
      * @record LS-FLD Raw field bytes.
       01 LS-FLD                               PIC X(256).
      * @record LS-FLEN Field byte length.
       01 LS-FLEN                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-BUF Output wire string buffer.
       01 LS-OUT-BUF                           PIC X(1024).
      * @record LS-BUF-CAP Buffer capacity.
       01 LS-BUF-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ENUM-HDL LS-FLD LS-FLEN LS-WOPTS
               LS-OUT-BUF
           LS-BUF-CAP LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Match raw field against level-88
      * conditions.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-ENUM-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_enum_field_to_str"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-FLD
           BY VALUE LS-FLEN
           BY REFERENCE WS-WO-REC
           BY REFERENCE LS-OUT-BUF
           BY VALUE LS-BUF-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-ENUM-FLD-STR.

      * @subprogram CSRD-ENUM-STR-FLD Hydrate raw COBOL level-88 field
      * from wire str.
      * @param [in] LS-ENUM-HDL Copybook-extracted enum descriptor
      * handle.
      * @param [in] LS-STR Wire string or alias buffer.
      * @param [in] LS-SLEN Byte length of LS-STR.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-FLD Destination COBOL wire field buffer.
      * @param [in] LS-FCAP Capacity of LS-OUT-FLD.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Packs matched level-88 literal into LS-OUT-FLD.
      * @errors CSRD-ERR-ENUM-UNKNOWN or CSRD-ERR-BUFFER-TOO-SMALL.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ENUM-STR-FLD.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated enum pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDEN01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-ENUM-STR-FLD".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-ENUM-HDL Enum descriptor handle.
       01 LS-ENUM-HDL                          PIC X(24).
      * @record LS-STR Wire string buffer.
       01 LS-STR                               PIC X(1024).
      * @record LS-SLEN String byte length.
       01 LS-SLEN                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-FLD Output COBOL field bytes.
       01 LS-OUT-FLD                           PIC X(256).
      * @record LS-FCAP Field byte capacity.
       01 LS-FCAP                              PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ENUM-HDL LS-STR LS-SLEN LS-WOPTS
               LS-OUT-FLD
           LS-FCAP LS-ERR.
      * @paragraph MAIN-PARA Write wire string value into COBOL field.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-ENUM-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_enum_field_from_str"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-STR
           BY VALUE LS-SLEN
           BY REFERENCE WS-WO-REC
           BY REFERENCE LS-OUT-FLD
           BY VALUE LS-FCAP
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-ENUM-STR-FLD.

      * @subprogram CSRD-ENUM-VAL-FLD Validate COBOL field against
      * level-88 domain.
      * @param [in] LS-ENUM-HDL Copybook-extracted enum descriptor
      * handle.
      * @param [in] LS-FLD Raw COBOL field bytes.
      * @param [in] LS-FLEN Byte length of LS-FLD.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return CSRD-OK when field satisfies single VALUE or THRU range.
      * @errors CSRD-ERR-ENUM-UNKNOWN when outside level-88 domain.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ENUM-VAL-FLD.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated enum pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDEN01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-ENUM-VAL-FLD".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-ENUM-HDL Enum descriptor handle.
       01 LS-ENUM-HDL                          PIC X(24).
      * @record LS-FLD Raw field bytes.
       01 LS-FLD                               PIC X(256).
      * @record LS-FLEN Field byte length.
       01 LS-FLEN                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ENUM-HDL LS-FLD LS-FLEN LS-WOPTS
               LS-ERR.
      * @paragraph MAIN-PARA Validate raw field against level-88 rules.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-ENUM-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_enum_validate_field"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-FLD
           BY VALUE LS-FLEN
           BY REFERENCE WS-WO-REC
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-ENUM-VAL-FLD.

      * @subprogram CSRD-ENUM-ARR-JSN Serialize OCCURS enum integer
      * array to JSON.
      * @param [in] LS-ENUM-HDL Enum descriptor handle.
      * @param [in] LS-IARR Contiguous PIC S9(9) COMP-5 array.
      * @param [in] LS-CNT Element count.
      * @param [out] LS-OUT-ARR-VAL Output JSONArray value handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-ARR-VAL with canonical wire strings.
      * @errors CSRD-ERR-ENUM-UNKNOWN.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ENUM-ARR-JSN.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-EPTR Validated enum pointer.
       01 WS-EPTR                              USAGE POINTER VALUE NULL.
      * @record WS-VPTR Output value pointer.
       01 WS-VPTR                              USAGE POINTER VALUE NULL.
      * @record WS-ETAG Expected enum tag.
       01 WS-ETAG PIC X(8) VALUE "CSRDEN01".
      * @record WS-VTAG Output value tag.
       01 WS-VTAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-ENUM-ARR-JSN".
       LINKAGE SECTION.
      * @record LS-ENUM-HDL Enum descriptor handle.
       01 LS-ENUM-HDL                          PIC X(24).
      * @record LS-IARR Contiguous integer array buffer.
       01 LS-IARR                              PIC X(16384).
      * @record LS-CNT Element count.
       01 LS-CNT                               PIC 9(9) COMP-5.
      * @record LS-OUT-ARR-VAL Output JSONArray value handle.
       01 LS-OUT-ARR-VAL                       PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ENUM-HDL LS-IARR LS-CNT
               LS-OUT-ARR-VAL LS-ERR.
      * @paragraph MAIN-PARA Convert enum integer array to JSONArray.
       MAIN-PARA.
           SET WS-VPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-ENUM-HDL WS-ETAG WS-EPTR
               END-CALL
           CALL "cobol_serde_enum_arr_to_json"
           USING BY VALUE WS-EPTR
           BY REFERENCE LS-IARR
           BY VALUE LS-CNT
           BY REFERENCE WS-VPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-VTAG WS-VPTR
               LS-OUT-ARR-VAL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-ENUM-ARR-JSN.

      * @subprogram CSRD-ENUM-JSN-ARR Parse JSONArray of strings into
      * enum int array.
      * @param [in] LS-ENUM-HDL Enum descriptor handle.
      * @param [in] LS-ARR-VAL-HDL Source JSONArray value handle.
      * @param [out] LS-OUT-IARR Destination PIC S9(9) COMP-5 array.
      * @param [in] LS-MAX Maximum elements in LS-OUT-IARR.
      * @param [out] LS-OUT-CNT Parsed element count.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-IARR and LS-OUT-CNT.
      * @errors CSRD-ERR-ENUM-UNKNOWN or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ENUM-JSN-ARR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-EPTR Validated enum pointer.
       01 WS-EPTR                              USAGE POINTER VALUE NULL.
      * @record WS-VPTR Validated value pointer.
       01 WS-VPTR                              USAGE POINTER VALUE NULL.
      * @record WS-ETAG Expected enum tag.
       01 WS-ETAG PIC X(8) VALUE "CSRDEN01".
      * @record WS-VTAG Expected value tag.
       01 WS-VTAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-ENUM-JSN-ARR".
       LINKAGE SECTION.
      * @record LS-ENUM-HDL Enum descriptor handle.
       01 LS-ENUM-HDL                          PIC X(24).
      * @record LS-ARR-VAL-HDL JSONArray value handle.
       01 LS-ARR-VAL-HDL                       PIC X(24).
      * @record LS-OUT-IARR Output integer array.
       01 LS-OUT-IARR                          PIC X(16384).
      * @record LS-MAX Max elements.
       01 LS-MAX                               PIC 9(9) COMP-5.
      * @record LS-OUT-CNT Output count.
       01 LS-OUT-CNT                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ENUM-HDL LS-ARR-VAL-HDL LS-OUT-IARR
               LS-MAX
           LS-OUT-CNT LS-ERR.
      * @paragraph MAIN-PARA Parse JSONArray into enum integer array.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-ENUM-HDL WS-ETAG WS-EPTR
               END-CALL
           CALL "CSRD-SYNC-PTR" USING LS-ARR-VAL-HDL WS-VTAG WS-VPTR
               END-CALL
           CALL "cobol_serde_enum_arr_from_json"
           USING BY VALUE WS-EPTR
           BY VALUE WS-VPTR
           BY REFERENCE LS-OUT-IARR
           BY VALUE LS-MAX
           BY REFERENCE LS-OUT-CNT
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-ENUM-JSN-ARR.

      * @subprogram CSRD-ENUM-FREE Destroy CSRD-ENUM-HDL enum descriptor
      * handle.
      * @param [inout] LS-ENUM-HDL Enum descriptor handle to destroy.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Scrubs LS-ENUM-HDL to "CSRDFREE" on CSRD-OK.
      * @errors CSRD-ERR-INVALID-HANDLE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ENUM-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDEN01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-ENUM-FREE".
       LINKAGE SECTION.
      * @record LS-ENUM-HDL Enum handle to free.
       01 LS-ENUM-HDL                          PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ENUM-HDL LS-ERR.
      * @paragraph MAIN-PARA Free enum handle.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-ENUM-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_enum_free"
           USING BY VALUE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-SCRUB-HDL" USING WS-RC LS-ENUM-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-ENUM-FREE.

      * ================================================================
      * Family 3: Struct / Class / 01 Record / OCCURS / Scalar <-> JSON
      * & Form
      * ================================================================

      * @subprogram CSRD-TYPE-PARSE Parse COBOL Copybook/Record/Class
      * into CSRD-TYPE.
      * @param [in] LS-CPY Copybook / 01 record / TYPEDEF / CLASS-ID
      * source buffer.
      * @param [in] LS-LEN Byte length of LS-CPY.
      * @param [in] LS-FMT Layout format (0=auto, 1=fixed, 2=free).
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS default wire options
      * envelope.
      * @param [out] LS-TYPE-HDL Output type handle ("CSRDTY01").
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-TYPE-HDL on CSRD-OK.
      * @errors CSRD-ERR-TYPE-DEF-SYNTAX.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-TYPE-PARSE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR New type pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-TYPE-PARSE".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-CPY Copybook source buffer.
       01 LS-CPY                               PIC X(65536).
      * @record LS-LEN Byte length of LS-CPY.
       01 LS-LEN                               PIC 9(9) COMP-5.
      * @record LS-FMT Copybook format enum.
       01 LS-FMT                               PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-TYPE-HDL Output type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-CPY LS-LEN LS-FMT LS-WOPTS
               LS-TYPE-HDL LS-ERR.
      * @paragraph MAIN-PARA Parse Copybook into type descriptor.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           SET WS-PTR TO NULL
           CALL "cobol_serde_type_parse_cpy"
           USING BY REFERENCE LS-CPY
           BY VALUE LS-LEN
           BY VALUE LS-FMT
           BY REFERENCE WS-WO-REC
           BY REFERENCE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-PTR LS-TYPE-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-TYPE-PARSE.

      * @subprogram CSRD-TYPE-VAL88 Validate all level-88 rules on a 01
      * wire record.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-REC Wire record buffer.
      * @param [in] LS-RLEN Wire record byte length.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return CSRD-OK if all level-88 fields pass.
      * @errors CSRD-ERR-ENUM-UNKNOWN on violated condition.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-TYPE-VAL88.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated type pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-TYPE-VAL88".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-REC Wire record buffer.
       01 LS-REC                               PIC X(65536).
      * @record LS-RLEN Record byte length.
       01 LS-RLEN                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-REC LS-RLEN LS-WOPTS
               LS-ERR.
      * @paragraph MAIN-PARA Validate level-88 rules across record.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_type_validate_88"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-REC
           BY VALUE LS-RLEN
           BY REFERENCE WS-WO-REC
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-TYPE-VAL88.

      * @subprogram CSRD-REC-TO-JSON Serialize 01 wire record directly
      * to JSON text.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-REC Wire record buffer.
      * @param [in] LS-RLEN Wire record byte length.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-MODE Serialization mode (0=compact, 1=pretty,
      * 2=JCS).
      * @param [out] LS-OUT-BUF Destination JSON text buffer.
      * @param [in] LS-BUF-CAP Capacity of LS-OUT-BUF.
      * @param [out] LS-OUT-LEN Unpadded JSON byte length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes JSON object text to LS-OUT-BUF.
      * @errors CSRD-ERR-BUFFER-TOO-SMALL or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-REC-TO-JSON.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated type pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-NULL-PTR Null indicator pointer.
       01 WS-NULL-PTR                          USAGE POINTER VALUE NULL.
      * @record WS-ZERO-U Zero indicator count.
       01 WS-ZERO-U                            PIC 9(9) COMP-5 VALUE 0.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-REC-TO-JSON".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-REC Wire record buffer.
       01 LS-REC                               PIC X(65536).
      * @record LS-RLEN Record byte length.
       01 LS-RLEN                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-MODE Serialization mode.
       01 LS-MODE                              PIC S9(9) COMP-5.
      * @record LS-OUT-BUF Output JSON text buffer.
       01 LS-OUT-BUF                           PIC X(65536).
      * @record LS-BUF-CAP Buffer capacity.
       01 LS-BUF-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-REC LS-RLEN LS-WOPTS
               LS-MODE
           LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Serialize 01 record to JSON text.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_rec_to_json_str"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-REC
           BY VALUE LS-RLEN
           BY VALUE WS-NULL-PTR
           BY VALUE WS-ZERO-U
           BY REFERENCE WS-WO-REC
           BY VALUE LS-MODE
           BY REFERENCE LS-OUT-BUF
           BY VALUE LS-BUF-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-REC-TO-JSON.

      * @subprogram CSRD-REC-FR-JSON Hydrate 01 wire record from JSON
      * text.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-JSON Source JSON object text.
      * @param [in] LS-JLEN Byte length of LS-JSON.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-VAL88 Non-zero to enforce level-88 domain rules.
      * @param [out] LS-OUT-REC Destination 01 wire record buffer.
      * @param [in] LS-RCAP Byte capacity of LS-OUT-REC.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Hydrates LS-OUT-REC in exact COBOL wire layout.
      * @errors CSRD-ERR-PARSE, CSRD-ERR-TYPE-MISMATCH, or
      * CSRD-ERR-ENUM-UNKNOWN.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-REC-FR-JSON.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated type pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-NULL-PTR Null indicator pointer.
       01 WS-NULL-PTR                          USAGE POINTER VALUE NULL.
      * @record WS-ZERO-U Zero indicator count.
       01 WS-ZERO-U                            PIC 9(9) COMP-5 VALUE 0.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-REC-FR-JSON".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-JSON Source JSON text.
       01 LS-JSON                              PIC X(65536).
      * @record LS-JLEN JSON byte length.
       01 LS-JLEN                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-VAL88 Validate level-88 flag.
       01 LS-VAL88                             PIC S9(9) COMP-5.
      * @record LS-OUT-REC Destination wire record buffer.
       01 LS-OUT-REC                           PIC X(65536).
      * @record LS-RCAP Record buffer capacity.
       01 LS-RCAP                              PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-JSON LS-JLEN LS-WOPTS
               LS-VAL88
           LS-OUT-REC LS-RCAP LS-ERR.
      * @paragraph MAIN-PARA Hydrate 01 record from JSON text.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_rec_from_json_str"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-JSON
           BY VALUE LS-JLEN
           BY REFERENCE WS-WO-REC
           BY VALUE LS-VAL88
           BY REFERENCE LS-OUT-REC
           BY VALUE LS-RCAP
           BY VALUE WS-NULL-PTR
           BY VALUE WS-ZERO-U
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-REC-FR-JSON.

      * @subprogram CSRD-REC-TO-JVAL Serialize 01 wire record to
      * CSRD-VAL-HDL DOM.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-REC Wire record buffer.
      * @param [in] LS-RLEN Wire record byte length.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-VAL-HDL Output JSONObject value handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-VAL-HDL on CSRD-OK.
      * @errors CSRD-ERR-BUFFER-TOO-SMALL.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-REC-TO-JVAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-TPTR Validated type pointer.
       01 WS-TPTR                              USAGE POINTER VALUE NULL.
      * @record WS-VPTR Output value pointer.
       01 WS-VPTR                              USAGE POINTER VALUE NULL.
      * @record WS-NULL-PTR Null indicator pointer.
       01 WS-NULL-PTR                          USAGE POINTER VALUE NULL.
      * @record WS-ZERO-U Zero indicator count.
       01 WS-ZERO-U                            PIC 9(9) COMP-5 VALUE 0.
      * @record WS-TTAG Expected type tag.
       01 WS-TTAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-VTAG Output value tag.
       01 WS-VTAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-REC-TO-JVAL".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-REC Wire record buffer.
       01 LS-REC                               PIC X(65536).
      * @record LS-RLEN Record length.
       01 LS-RLEN                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-VAL-HDL Output value handle.
       01 LS-OUT-VAL-HDL                       PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-REC LS-RLEN LS-WOPTS
               LS-OUT-VAL-HDL
       LS-ERR.
      * @paragraph MAIN-PARA Convert 01 record to JSON_Value DOM handle.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           SET WS-VPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TTAG WS-TPTR
               END-CALL
           CALL "cobol_serde_rec_to_json_val"
           USING BY VALUE WS-TPTR
           BY REFERENCE LS-REC
           BY VALUE LS-RLEN
           BY VALUE WS-NULL-PTR
           BY VALUE WS-ZERO-U
           BY REFERENCE WS-WO-REC
           BY REFERENCE WS-VPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-VTAG WS-VPTR
               LS-OUT-VAL-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-REC-TO-JVAL.

      * @subprogram CSRD-REC-FR-JVAL Hydrate 01 wire record from
      * CSRD-VAL-HDL DOM.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-VAL-HDL Input JSONObject value handle.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-VAL88 Non-zero to enforce level-88 rules.
      * @param [out] LS-OUT-REC Destination wire record buffer.
      * @param [in] LS-RCAP Byte capacity of LS-OUT-REC.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Hydrates LS-OUT-REC from DOM tree.
      * @errors CSRD-ERR-TYPE-MISMATCH or CSRD-ERR-ENUM-UNKNOWN.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-REC-FR-JVAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-TPTR Validated type pointer.
       01 WS-TPTR                              USAGE POINTER VALUE NULL.
      * @record WS-VPTR Validated value pointer.
       01 WS-VPTR                              USAGE POINTER VALUE NULL.
      * @record WS-NULL-PTR Null indicator pointer.
       01 WS-NULL-PTR                          USAGE POINTER VALUE NULL.
      * @record WS-ZERO-U Zero indicator count.
       01 WS-ZERO-U                            PIC 9(9) COMP-5 VALUE 0.
      * @record WS-TTAG Expected type tag.
       01 WS-TTAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-VTAG Expected value tag.
       01 WS-VTAG PIC X(8) VALUE "CSRDVL01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-REC-FR-JVAL".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-VAL-HDL JSON value handle.
       01 LS-VAL-HDL                           PIC X(24).
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-VAL88 Validate level-88 flag.
       01 LS-VAL88                             PIC S9(9) COMP-5.
      * @record LS-OUT-REC Destination wire record buffer.
       01 LS-OUT-REC                           PIC X(65536).
      * @record LS-RCAP Record capacity.
       01 LS-RCAP                              PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-VAL-HDL LS-WOPTS LS-VAL88
           LS-OUT-REC LS-RCAP LS-ERR.
      * @paragraph MAIN-PARA Hydrate 01 record from JSON_Value DOM
      * handle.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TTAG WS-TPTR
               END-CALL
           CALL "CSRD-SYNC-PTR" USING LS-VAL-HDL WS-VTAG WS-VPTR
               END-CALL
           CALL "cobol_serde_rec_from_json_val"
           USING BY VALUE WS-TPTR
           BY VALUE WS-VPTR
           BY REFERENCE WS-WO-REC
           BY VALUE LS-VAL88
           BY REFERENCE LS-OUT-REC
           BY VALUE LS-RCAP
           BY VALUE WS-NULL-PTR
           BY VALUE WS-ZERO-U
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-REC-FR-JVAL.

      * @subprogram CSRD-REC-PATCH Apply RFC 7396 Merge Patch onto 01
      * wire record.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [inout] LS-REC Mutable 01 wire record buffer.
      * @param [in] LS-RLEN Wire record byte length.
      * @param [in] LS-PATCH-JSON RFC 7396 Merge Patch JSON text.
      * @param [in] LS-PLEN Byte length of LS-PATCH-JSON.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-VAL88 Validate level-88 flag.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Mutates LS-REC in place with merged JSON fields.
      * @errors CSRD-ERR-PARSE or CSRD-ERR-ENUM-UNKNOWN.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-REC-PATCH.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated type pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-REC-PATCH".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-REC Mutable wire record buffer.
       01 LS-REC                               PIC X(65536).
      * @record LS-RLEN Record byte length.
       01 LS-RLEN                              PIC 9(9) COMP-5.
      * @record LS-PATCH-JSON Merge Patch JSON text.
       01 LS-PATCH-JSON                        PIC X(65536).
      * @record LS-PLEN Patch JSON byte length.
       01 LS-PLEN                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-VAL88 Validate level-88 flag.
       01 LS-VAL88                             PIC S9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-REC LS-RLEN LS-PATCH-JSON
               LS-PLEN
           LS-WOPTS LS-VAL88 LS-ERR.
      * @paragraph MAIN-PARA Patch mutable 01 record in place.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_rec_apply_merge_patch"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-REC
           BY VALUE LS-RLEN
           BY REFERENCE LS-PATCH-JSON
           BY VALUE LS-PLEN
           BY REFERENCE WS-WO-REC
           BY VALUE LS-VAL88
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-REC-PATCH.

      * @subprogram CSRD-RARR-TO-JSON Serialize OCCURS record array to
      * JSON text.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-RARR Contiguous OCCURS record table.
      * @param [in] LS-ROWS Number of active rows.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-MODE Serialization mode (0=compact, 1=pretty,
      * 2=JCS).
      * @param [out] LS-OUT-BUF Destination JSON array text buffer.
      * @param [in] LS-BUF-CAP Capacity of LS-OUT-BUF.
      * @param [out] LS-OUT-LEN Unpadded JSON length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes JSON array of record objects to LS-OUT-BUF.
      * @errors CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-RARR-TO-JSON.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated type pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-RARR-TO-JSON".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-RARR Contiguous record array.
       01 LS-RARR                              PIC X(65536).
      * @record LS-ROWS Row count.
       01 LS-ROWS                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-MODE Serialization mode.
       01 LS-MODE                              PIC S9(9) COMP-5.
      * @record LS-OUT-BUF Output JSON text buffer.
       01 LS-OUT-BUF                           PIC X(65536).
      * @record LS-BUF-CAP Buffer capacity.
       01 LS-BUF-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-RARR LS-ROWS LS-WOPTS
               LS-MODE
           LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Serialize OCCURS record array to JSON text.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_rec_arr_to_json_str"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-RARR
           BY VALUE LS-ROWS
           BY REFERENCE WS-WO-REC
           BY VALUE LS-MODE
           BY REFERENCE LS-OUT-BUF
           BY VALUE LS-BUF-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-RARR-TO-JSON.

      * @subprogram CSRD-RARR-FR-JSON Hydrate OCCURS record array from
      * JSON text.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-JSON Source JSON array text.
      * @param [in] LS-JLEN Byte length of LS-JSON.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-VAL88 Validate level-88 flag.
      * @param [out] LS-OUT-RARR Destination OCCURS record table.
      * @param [in] LS-MAX-ROWS Maximum row capacity of LS-OUT-RARR.
      * @param [out] LS-OUT-ROWS Hydrated row count.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-RARR and LS-OUT-ROWS.
      * @errors CSRD-ERR-PARSE or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-RARR-FR-JSON.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated type pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-RARR-FR-JSON".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-JSON Source JSON array text.
       01 LS-JSON                              PIC X(65536).
      * @record LS-JLEN JSON byte length.
       01 LS-JLEN                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-VAL88 Validate level-88 flag.
       01 LS-VAL88                             PIC S9(9) COMP-5.
      * @record LS-OUT-RARR Destination record array.
       01 LS-OUT-RARR                          PIC X(65536).
      * @record LS-MAX-ROWS Max row capacity.
       01 LS-MAX-ROWS                          PIC 9(9) COMP-5.
      * @record LS-OUT-ROWS Hydrated row count.
       01 LS-OUT-ROWS                          PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-JSON LS-JLEN LS-WOPTS
               LS-VAL88
           LS-OUT-RARR LS-MAX-ROWS LS-OUT-ROWS LS-ERR.
      * @paragraph MAIN-PARA Hydrate OCCURS record array from JSON text.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_rec_arr_from_json_str"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-JSON
           BY VALUE LS-JLEN
           BY REFERENCE WS-WO-REC
           BY VALUE LS-VAL88
           BY REFERENCE LS-OUT-RARR
           BY VALUE LS-MAX-ROWS
           BY REFERENCE LS-OUT-ROWS
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-RARR-FR-JSON.

      * @subprogram CSRD-RARR-TO-NDJ Serialize OCCURS record array to
      * NDJSON text.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-RARR Contiguous OCCURS record table.
      * @param [in] LS-ROWS Number of active rows.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-BUF Destination NDJSON text buffer.
      * @param [in] LS-BUF-CAP Capacity of LS-OUT-BUF.
      * @param [out] LS-OUT-LEN Unpadded NDJSON length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes one JSON object line per record.
      * @errors CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-RARR-TO-NDJ.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated type pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-RARR-TO-NDJ".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-RARR Contiguous record array.
       01 LS-RARR                              PIC X(65536).
      * @record LS-ROWS Row count.
       01 LS-ROWS                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-BUF Output NDJSON buffer.
       01 LS-OUT-BUF                           PIC X(65536).
      * @record LS-BUF-CAP Buffer capacity.
       01 LS-BUF-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-RARR LS-ROWS LS-WOPTS
               LS-OUT-BUF
           LS-BUF-CAP LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Serialize OCCURS record array to NDJSON.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_rec_arr_to_ndjson"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-RARR
           BY VALUE LS-ROWS
           BY REFERENCE WS-WO-REC
           BY REFERENCE LS-OUT-BUF
           BY VALUE LS-BUF-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-RARR-TO-NDJ.

      * @subprogram CSRD-RARR-FR-NDJ Hydrate OCCURS record array from
      * NDJSON text.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-NDJ Source NDJSON buffer.
      * @param [in] LS-NLEN Byte length of LS-NDJ.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-VAL88 Validate level-88 flag.
      * @param [out] LS-OUT-RARR Destination OCCURS record table.
      * @param [in] LS-MAX-ROWS Max row capacity.
      * @param [out] LS-OUT-ROWS Hydrated row count.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-RARR and LS-OUT-ROWS.
      * @errors CSRD-ERR-PARSE or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-RARR-FR-NDJ.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated type pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-RARR-FR-NDJ".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-NDJ Source NDJSON text.
       01 LS-NDJ                               PIC X(65536).
      * @record LS-NLEN NDJSON byte length.
       01 LS-NLEN                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-VAL88 Validate level-88 flag.
       01 LS-VAL88                             PIC S9(9) COMP-5.
      * @record LS-OUT-RARR Destination record array.
       01 LS-OUT-RARR                          PIC X(65536).
      * @record LS-MAX-ROWS Max rows.
       01 LS-MAX-ROWS                          PIC 9(9) COMP-5.
      * @record LS-OUT-ROWS Output rows.
       01 LS-OUT-ROWS                          PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-NDJ LS-NLEN LS-WOPTS
               LS-VAL88
           LS-OUT-RARR LS-MAX-ROWS LS-OUT-ROWS LS-ERR.
      * @paragraph MAIN-PARA Hydrate OCCURS record array from NDJSON.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_rec_arr_from_ndjson"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-NDJ
           BY VALUE LS-NLEN
           BY REFERENCE WS-WO-REC
           BY VALUE LS-VAL88
           BY REFERENCE LS-OUT-RARR
           BY VALUE LS-MAX-ROWS
           BY REFERENCE LS-OUT-ROWS
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-RARR-FR-NDJ.

      * @subprogram CSRD-SCAL-TO-JSON Serialize standalone COBOL scalar
      * to JSON.
      * @param [in] LS-KIND Scalar kind enum.
      * @param [in] LS-BYTES Raw scalar wire bytes.
      * @param [in] LS-BLEN Byte length of LS-BYTES.
      * @param [in] LS-DIG Total precision digits (0..38).
      * @param [in] LS-SCL Fractional scale digits (0..38).
      * @param [in] LS-SGN Non-zero if signed numeric.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-BUF Destination JSON literal buffer.
      * @param [in] LS-BUF-CAP Capacity of LS-OUT-BUF.
      * @param [out] LS-OUT-LEN Unpadded JSON length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes JSON scalar literal to LS-OUT-BUF.
      * @errors CSRD-ERR-DECIMAL-SYNTAX or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SCAL-TO-JSON.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SCAL-TO-JSON".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-KIND Scalar kind.
       01 LS-KIND                              PIC S9(9) COMP-5.
      * @record LS-BYTES Raw scalar bytes.
       01 LS-BYTES                             PIC X(4096).
      * @record LS-BLEN Byte length.
       01 LS-BLEN                              PIC 9(9) COMP-5.
      * @record LS-DIG Precision digits.
       01 LS-DIG                               PIC 9(9) COMP-5.
      * @record LS-SCL Scale digits.
       01 LS-SCL                               PIC 9(9) COMP-5.
      * @record LS-SGN Signed flag.
       01 LS-SGN                               PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-BUF Output JSON buffer.
       01 LS-OUT-BUF                           PIC X(4096).
      * @record LS-BUF-CAP Buffer capacity.
       01 LS-BUF-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-KIND LS-BYTES LS-BLEN LS-DIG LS-SCL
               LS-SGN
           LS-WOPTS LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Serialize standalone COBOL scalar to JSON.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "cobol_serde_scalar_to_json_str"
           USING BY VALUE LS-KIND
           BY REFERENCE LS-BYTES
           BY VALUE LS-BLEN
           BY VALUE LS-DIG
           BY VALUE LS-SCL
           BY VALUE LS-SGN
           BY REFERENCE WS-WO-REC
           BY REFERENCE LS-OUT-BUF
           BY VALUE LS-BUF-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SCAL-TO-JSON.

      * @subprogram CSRD-SCAL-FR-JSON Hydrate standalone COBOL scalar
      * from JSON.
      * @param [in] LS-JSON Source JSON scalar literal.
      * @param [in] LS-JLEN Byte length of LS-JSON.
      * @param [in] LS-KIND Target scalar kind.
      * @param [in] LS-DIG Precision digits.
      * @param [in] LS-SCL Scale digits.
      * @param [in] LS-SGN Signed flag.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-BYTES Destination COBOL wire buffer.
      * @param [in] LS-BCAP Capacity of LS-OUT-BYTES.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Packs JSON value into LS-OUT-BYTES.
      * @errors CSRD-ERR-PARSE or CSRD-ERR-TYPE-MISMATCH.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SCAL-FR-JSON.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SCAL-FR-JSON".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-JSON Source JSON text.
       01 LS-JSON                              PIC X(4096).
      * @record LS-JLEN JSON byte length.
       01 LS-JLEN                              PIC 9(9) COMP-5.
      * @record LS-KIND Scalar kind.
       01 LS-KIND                              PIC S9(9) COMP-5.
      * @record LS-DIG Precision digits.
       01 LS-DIG                               PIC 9(9) COMP-5.
      * @record LS-SCL Scale digits.
       01 LS-SCL                               PIC 9(9) COMP-5.
      * @record LS-SGN Signed flag.
       01 LS-SGN                               PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-BYTES Output scalar wire bytes.
       01 LS-OUT-BYTES                         PIC X(4096).
      * @record LS-BCAP Output byte capacity.
       01 LS-BCAP                              PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-JSON LS-JLEN LS-KIND LS-DIG LS-SCL
               LS-SGN
           LS-WOPTS LS-OUT-BYTES LS-BCAP LS-ERR.
      * @paragraph MAIN-PARA Hydrate standalone COBOL scalar from JSON.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "cobol_serde_scalar_from_json_str"
           USING BY REFERENCE LS-JSON
           BY VALUE LS-JLEN
           BY VALUE LS-KIND
           BY VALUE LS-DIG
           BY VALUE LS-SCL
           BY VALUE LS-SGN
           BY REFERENCE WS-WO-REC
           BY REFERENCE LS-OUT-BYTES
           BY VALUE LS-BCAP
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SCAL-FR-JSON.

      * @subprogram CSRD-SARR-TO-JSON Serialize OCCURS scalar array to
      * JSON array.
      * @param [in] LS-KIND Scalar kind.
      * @param [in] LS-EARR Contiguous OCCURS scalar buffer.
      * @param [in] LS-STRIDE Byte stride per element.
      * @param [in] LS-CNT Element count.
      * @param [in] LS-DIG Precision digits.
      * @param [in] LS-SCL Scale digits.
      * @param [in] LS-SGN Signed flag.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-BUF Destination JSON array text.
      * @param [in] LS-BUF-CAP Capacity of LS-OUT-BUF.
      * @param [out] LS-OUT-LEN Unpadded JSON length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes JSON array text to LS-OUT-BUF.
      * @errors CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SARR-TO-JSON.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SARR-TO-JSON".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-KIND Scalar kind.
       01 LS-KIND                              PIC S9(9) COMP-5.
      * @record LS-EARR Contiguous scalar array.
       01 LS-EARR                              PIC X(65536).
      * @record LS-STRIDE Element byte stride.
       01 LS-STRIDE                            PIC 9(9) COMP-5.
      * @record LS-CNT Element count.
       01 LS-CNT                               PIC 9(9) COMP-5.
      * @record LS-DIG Precision digits.
       01 LS-DIG                               PIC 9(9) COMP-5.
      * @record LS-SCL Scale digits.
       01 LS-SCL                               PIC 9(9) COMP-5.
      * @record LS-SGN Signed flag.
       01 LS-SGN                               PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-BUF Output JSON buffer.
       01 LS-OUT-BUF                           PIC X(65536).
      * @record LS-BUF-CAP Buffer capacity.
       01 LS-BUF-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-KIND LS-EARR LS-STRIDE LS-CNT LS-DIG
               LS-SCL
           LS-SGN LS-WOPTS LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN
       LS-ERR.
      * @paragraph MAIN-PARA Serialize OCCURS scalar array to JSON.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "cobol_serde_scalar_arr_to_json_str"
           USING BY VALUE LS-KIND
           BY REFERENCE LS-EARR
           BY VALUE LS-STRIDE
           BY VALUE LS-CNT
           BY VALUE LS-DIG
           BY VALUE LS-SCL
           BY VALUE LS-SGN
           BY REFERENCE WS-WO-REC
           BY REFERENCE LS-OUT-BUF
           BY VALUE LS-BUF-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SARR-TO-JSON.

      * @subprogram CSRD-SARR-FR-JSON Hydrate OCCURS scalar array from
      * JSON array.
      * @param [in] LS-JSON Source JSON array text.
      * @param [in] LS-JLEN Byte length of LS-JSON.
      * @param [in] LS-KIND Scalar kind.
      * @param [in] LS-STRIDE Element byte stride.
      * @param [in] LS-DIG Precision digits.
      * @param [in] LS-SCL Scale digits.
      * @param [in] LS-SGN Signed flag.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-EARR Destination OCCURS scalar buffer.
      * @param [in] LS-MAX-ELEMS Max element capacity.
      * @param [out] LS-OUT-CNT Hydrated element count.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-EARR and LS-OUT-CNT.
      * @errors CSRD-ERR-PARSE or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SARR-FR-JSON.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SARR-FR-JSON".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-JSON Source JSON array text.
       01 LS-JSON                              PIC X(65536).
      * @record LS-JLEN JSON byte length.
       01 LS-JLEN                              PIC 9(9) COMP-5.
      * @record LS-KIND Scalar kind.
       01 LS-KIND                              PIC S9(9) COMP-5.
      * @record LS-STRIDE Element byte stride.
       01 LS-STRIDE                            PIC 9(9) COMP-5.
      * @record LS-DIG Precision digits.
       01 LS-DIG                               PIC 9(9) COMP-5.
      * @record LS-SCL Scale digits.
       01 LS-SCL                               PIC 9(9) COMP-5.
      * @record LS-SGN Signed flag.
       01 LS-SGN                               PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-EARR Output scalar array.
       01 LS-OUT-EARR                         PIC X(65536).
      * @record LS-MAX-ELEMS Max elements.
       01 LS-MAX-ELEMS                         PIC 9(9) COMP-5.
      * @record LS-OUT-CNT Hydrated element count.
       01 LS-OUT-CNT                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-JSON LS-JLEN LS-KIND LS-STRIDE LS-DIG
               LS-SCL
           LS-SGN LS-WOPTS LS-OUT-EARR LS-MAX-ELEMS LS-OUT-CNT
       LS-ERR.
      * @paragraph MAIN-PARA Hydrate OCCURS scalar array from JSON.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "cobol_serde_scalar_arr_from_json_str"
           USING BY REFERENCE LS-JSON
           BY VALUE LS-JLEN
           BY VALUE LS-KIND
           BY VALUE LS-STRIDE
           BY VALUE LS-DIG
           BY VALUE LS-SCL
           BY VALUE LS-SGN
           BY REFERENCE WS-WO-REC
           BY REFERENCE LS-OUT-EARR
           BY VALUE LS-MAX-ELEMS
           BY REFERENCE LS-OUT-CNT
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SARR-FR-JSON.

      * @subprogram CSRD-REC-TO-FORM Serialize 01 record to
      * x-www-form-urlencoded.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-REC Wire record buffer.
      * @param [in] LS-RLEN Wire record byte length.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-BUF Destination form-urlencoded buffer.
      * @param [in] LS-BUF-CAP Capacity of LS-OUT-BUF.
      * @param [out] LS-OUT-LEN Unpadded query string length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes key=value&... text to LS-OUT-BUF.
      * @errors CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-REC-TO-FORM.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated type pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-REC-TO-FORM".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-REC Wire record buffer.
       01 LS-REC                               PIC X(65536).
      * @record LS-RLEN Record byte length.
       01 LS-RLEN                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-BUF Output form buffer.
       01 LS-OUT-BUF                           PIC X(65536).
      * @record LS-BUF-CAP Buffer capacity.
       01 LS-BUF-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-REC LS-RLEN LS-WOPTS
               LS-OUT-BUF
           LS-BUF-CAP LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Serialize 01 record to form-urlencoded
      * string.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_rec_to_form"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-REC
           BY VALUE LS-RLEN
           BY REFERENCE WS-WO-REC
           BY REFERENCE LS-OUT-BUF
           BY VALUE LS-BUF-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-REC-TO-FORM.

      * @subprogram CSRD-REC-FR-FORM Hydrate 01 record from
      * x-www-form-urlencoded.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-FORM Source form-urlencoded text.
      * @param [in] LS-FLEN Byte length of LS-FORM.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-VAL88 Validate level-88 flag.
      * @param [out] LS-OUT-REC Destination 01 wire record buffer.
      * @param [in] LS-RCAP Byte capacity of LS-OUT-REC.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Hydrates LS-OUT-REC from percent-encoded query pairs.
      * @errors CSRD-ERR-FORM-SYNTAX or CSRD-ERR-ENUM-UNKNOWN.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-REC-FR-FORM.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated type pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-REC-FR-FORM".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-FORM Source form string.
       01 LS-FORM                              PIC X(65536).
      * @record LS-FLEN Form byte length.
       01 LS-FLEN                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-VAL88 Validate level-88 flag.
       01 LS-VAL88                             PIC S9(9) COMP-5.
      * @record LS-OUT-REC Destination wire record buffer.
       01 LS-OUT-REC                           PIC X(65536).
      * @record LS-RCAP Record capacity.
       01 LS-RCAP                              PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-FORM LS-FLEN LS-WOPTS
               LS-VAL88
           LS-OUT-REC LS-RCAP LS-ERR.
      * @paragraph MAIN-PARA Hydrate 01 record from form-urlencoded
      * string.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_rec_from_form"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-FORM
           BY VALUE LS-FLEN
           BY REFERENCE WS-WO-REC
           BY VALUE LS-VAL88
           BY REFERENCE LS-OUT-REC
           BY VALUE LS-RCAP
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-REC-FR-FORM.

      * @subprogram CSRD-TYPE-FREE Destroy CSRD-TYPE-HDL descriptor
      * handle.
      * @param [inout] LS-TYPE-HDL Type handle to destroy.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Scrubs LS-TYPE-HDL to "CSRDFREE" on CSRD-OK.
      * @errors CSRD-ERR-INVALID-HANDLE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-TYPE-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-TYPE-FREE".
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle to free.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-ERR.
      * @paragraph MAIN-PARA Free type descriptor handle.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_type_free"
           USING BY VALUE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-SCRUB-HDL" USING WS-RC LS-TYPE-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-TYPE-FREE.

      * ================================================================
      * Family 4: Connectionless SQL <-> {Record, Record[], Scalar[],
      * Scalar}
      * ================================================================

      * @subprogram CSRD-SQL-SCAL-LIT Format COBOL scalar as
      * SQL-injection-safe lit.
      * @param [in] LS-KIND Scalar kind enum.
      * @param [in] LS-BYTES Raw scalar wire bytes.
      * @param [in] LS-BLEN Byte length of LS-BYTES.
      * @param [in] LS-DIG Precision digits.
      * @param [in] LS-SCL Scale digits.
      * @param [in] LS-SGN Signed flag.
      * @param [in] LS-NULL Non-zero to emit SQL NULL literal.
      * @param [in] LS-DIALECT SQL dialect enum (0..5).
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-SQL Destination SQL literal buffer.
      * @param [in] LS-SQL-CAP Capacity of LS-OUT-SQL.
      * @param [out] LS-OUT-LEN Unpadded SQL literal length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes escaped SQL literal to LS-OUT-SQL.
      * @errors CSRD-ERR-TRUNCATION or CSRD-ERR-DECIMAL-SYNTAX.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-SCAL-LIT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-SCAL-LIT".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-KIND Scalar kind.
       01 LS-KIND                              PIC S9(9) COMP-5.
      * @record LS-BYTES Raw scalar bytes.
       01 LS-BYTES                             PIC X(4096).
      * @record LS-BLEN Byte length.
       01 LS-BLEN                              PIC 9(9) COMP-5.
      * @record LS-DIG Precision digits.
       01 LS-DIG                               PIC 9(9) COMP-5.
      * @record LS-SCL Scale digits.
       01 LS-SCL                               PIC 9(9) COMP-5.
      * @record LS-SGN Signed flag.
       01 LS-SGN                               PIC S9(9) COMP-5.
      * @record LS-NULL Null flag.
       01 LS-NULL                              PIC S9(9) COMP-5.
      * @record LS-DIALECT SQL dialect.
       01 LS-DIALECT                           PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-SQL Output SQL buffer.
       01 LS-OUT-SQL                           PIC X(4096).
      * @record LS-SQL-CAP SQL buffer capacity.
       01 LS-SQL-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-KIND LS-BYTES LS-BLEN LS-DIG LS-SCL
               LS-SGN
           LS-NULL LS-DIALECT LS-WOPTS LS-OUT-SQL LS-SQL-CAP
           LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Format COBOL scalar to SQL literal.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "cobol_serde_sql_scalar_to_literal"
           USING BY VALUE LS-KIND
           BY REFERENCE LS-BYTES
           BY VALUE LS-BLEN
           BY VALUE LS-DIG
           BY VALUE LS-SCL
           BY VALUE LS-SGN
           BY VALUE LS-NULL
           BY VALUE LS-DIALECT
           BY REFERENCE WS-WO-REC
           BY REFERENCE LS-OUT-SQL
           BY VALUE LS-SQL-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-SCAL-LIT.

      * @subprogram CSRD-SQL-LIT-SCAL Parse SQL literal directly into
      * COBOL storage.
      * @param [in] LS-LIT SQL literal text.
      * @param [in] LS-LLEN Byte length of LS-LIT.
      * @param [in] LS-KIND Target scalar kind.
      * @param [in] LS-DIG Precision digits.
      * @param [in] LS-SCL Scale digits.
      * @param [in] LS-SGN Signed flag.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-BYTES Destination COBOL wire buffer.
      * @param [in] LS-BCAP Capacity of LS-OUT-BYTES.
      * @param [out] LS-OUT-NULL Receives 1 if literal was SQL NULL,
      * else 0.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Hydrates LS-OUT-BYTES or sets LS-OUT-NULL = 1.
      * @errors CSRD-ERR-SQL-SYNTAX or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-LIT-SCAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-LIT-SCAL".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-LIT SQL literal text.
       01 LS-LIT                               PIC X(4096).
      * @record LS-LLEN Literal length.
       01 LS-LLEN                              PIC 9(9) COMP-5.
      * @record LS-KIND Scalar kind.
       01 LS-KIND                              PIC S9(9) COMP-5.
      * @record LS-DIG Precision digits.
       01 LS-DIG                               PIC 9(9) COMP-5.
      * @record LS-SCL Scale digits.
       01 LS-SCL                               PIC 9(9) COMP-5.
      * @record LS-SGN Signed flag.
       01 LS-SGN                               PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-BYTES Output scalar wire bytes.
       01 LS-OUT-BYTES                         PIC X(4096).
      * @record LS-BCAP Output byte capacity.
       01 LS-BCAP                              PIC 9(9) COMP-5.
      * @record LS-OUT-NULL Output NULL indicator.
       01 LS-OUT-NULL                          PIC S9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-LIT LS-LLEN LS-KIND LS-DIG LS-SCL
               LS-SGN
           LS-WOPTS LS-OUT-BYTES LS-BCAP LS-OUT-NULL LS-ERR.
      * @paragraph MAIN-PARA Parse SQL literal into COBOL wire scalar.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "cobol_serde_sql_scalar_from_literal"
           USING BY REFERENCE LS-LIT
           BY VALUE LS-LLEN
           BY VALUE LS-KIND
           BY VALUE LS-DIG
           BY VALUE LS-SCL
           BY VALUE LS-SGN
           BY REFERENCE WS-WO-REC
           BY REFERENCE LS-OUT-BYTES
           BY VALUE LS-BCAP
           BY REFERENCE LS-OUT-NULL
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-LIT-SCAL.

      * @subprogram CSRD-SQL-ROW-SCAL Extract scalar column from
      * CSRD-ROW-HDL.
      * @param [in] LS-ROW-HDL SQL row handle ("CSRDRW01").
      * @param [in] LS-COL-IDX 0-based column index.
      * @param [in] LS-KIND Target scalar kind.
      * @param [in] LS-DIG Precision digits.
      * @param [in] LS-SCL Scale digits.
      * @param [in] LS-SGN Signed flag.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-BYTES Destination COBOL wire buffer.
      * @param [in] LS-BCAP Capacity of LS-OUT-BYTES.
      * @param [out] LS-OUT-NULL Receives 1 if SQL NULL, else 0.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Hydrates LS-OUT-BYTES from row cell.
      * @errors CSRD-ERR-OUT-OF-BOUNDS or CSRD-ERR-NULL-VALUE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-ROW-SCAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated row pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDRW01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-ROW-SCAL".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-ROW-HDL SQL row handle.
       01 LS-ROW-HDL                           PIC X(24).
      * @record LS-COL-IDX Column index.
       01 LS-COL-IDX                           PIC 9(9) COMP-5.
      * @record LS-KIND Scalar kind.
       01 LS-KIND                              PIC S9(9) COMP-5.
      * @record LS-DIG Precision digits.
       01 LS-DIG                               PIC 9(9) COMP-5.
      * @record LS-SCL Scale digits.
       01 LS-SCL                               PIC 9(9) COMP-5.
      * @record LS-SGN Signed flag.
       01 LS-SGN                               PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-BYTES Output scalar wire bytes.
       01 LS-OUT-BYTES                         PIC X(4096).
      * @record LS-BCAP Output capacity.
       01 LS-BCAP                              PIC 9(9) COMP-5.
      * @record LS-OUT-NULL Output NULL flag.
       01 LS-OUT-NULL                          PIC S9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ROW-HDL LS-COL-IDX LS-KIND LS-DIG
               LS-SCL
           LS-SGN LS-WOPTS LS-OUT-BYTES LS-BCAP LS-OUT-NULL
       LS-ERR.
      * @paragraph MAIN-PARA Extract scalar column from SQL row.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-ROW-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_sql_scalar_from_row"
           USING BY VALUE WS-PTR
           BY VALUE LS-COL-IDX
           BY VALUE LS-KIND
           BY VALUE LS-DIG
           BY VALUE LS-SCL
           BY VALUE LS-SGN
           BY REFERENCE WS-WO-REC
           BY REFERENCE LS-OUT-BYTES
           BY VALUE LS-BCAP
           BY REFERENCE LS-OUT-NULL
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-ROW-SCAL.

      * @subprogram CSRD-SQL-SARR-IN Format OCCURS scalar array as SQL
      * IN (...) list.
      * @param [in] LS-KIND Scalar kind.
      * @param [in] LS-EARR Contiguous OCCURS scalar array.
      * @param [in] LS-STRIDE Element byte stride.
      * @param [in] LS-CNT Element count.
      * @param [in] LS-DIG Precision digits.
      * @param [in] LS-SCL Scale digits.
      * @param [in] LS-SGN Signed flag.
      * @param [in] LS-DIALECT SQL dialect.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-PMODE Parameter mode (0=inline, 1=?, 2=$1, 3=:1).
      * @param [out] LS-OUT-SQL Destination SQL IN (...) text.
      * @param [in] LS-SQL-CAP Capacity of LS-OUT-SQL.
      * @param [out] LS-OUT-LEN Unpadded SQL length.
      * @param [out] LS-PRM-HDL Output bind-params handle ("CSRDPM01")
      * when PMODE!=0.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Emits (v1, v2, ...) or (?, ?, ...) + LS-PRM-HDL.
      * @errors CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-SARR-IN.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PPTR Output params pointer.
       01 WS-PPTR                              USAGE POINTER VALUE NULL.
      * @record WS-PTAG Output params tag.
       01 WS-PTAG PIC X(8) VALUE "CSRDPM01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-SARR-IN".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-KIND Scalar kind.
       01 LS-KIND                              PIC S9(9) COMP-5.
      * @record LS-EARR Contiguous scalar array.
       01 LS-EARR                              PIC X(65536).
      * @record LS-STRIDE Element byte stride.
       01 LS-STRIDE                            PIC 9(9) COMP-5.
      * @record LS-CNT Element count.
       01 LS-CNT                               PIC 9(9) COMP-5.
      * @record LS-DIG Precision digits.
       01 LS-DIG                               PIC 9(9) COMP-5.
      * @record LS-SCL Scale digits.
       01 LS-SCL                               PIC 9(9) COMP-5.
      * @record LS-SGN Signed flag.
       01 LS-SGN                               PIC S9(9) COMP-5.
      * @record LS-DIALECT SQL dialect.
       01 LS-DIALECT                           PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-PMODE Parameter mode.
       01 LS-PMODE                             PIC S9(9) COMP-5.
      * @record LS-OUT-SQL Output SQL buffer.
       01 LS-OUT-SQL                           PIC X(65536).
      * @record LS-SQL-CAP SQL capacity.
       01 LS-SQL-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-PRM-HDL Output params handle.
       01 LS-PRM-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-KIND LS-EARR LS-STRIDE LS-CNT LS-DIG
               LS-SCL
           LS-SGN LS-DIALECT LS-WOPTS LS-PMODE LS-OUT-SQL
           LS-SQL-CAP LS-OUT-LEN LS-PRM-HDL LS-ERR.
      * @paragraph MAIN-PARA Emit SQL IN (...) list for scalar array.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           SET WS-PPTR TO NULL
           CALL "cobol_serde_sql_scalar_arr_to_in_list"
           USING BY VALUE LS-KIND
           BY REFERENCE LS-EARR
           BY VALUE LS-STRIDE
           BY VALUE LS-CNT
           BY VALUE LS-DIG
           BY VALUE LS-SCL
           BY VALUE LS-SGN
           BY VALUE LS-DIALECT
           BY REFERENCE WS-WO-REC
           BY VALUE LS-PMODE
           BY REFERENCE LS-OUT-SQL
           BY VALUE LS-SQL-CAP
           BY REFERENCE LS-OUT-LEN
           BY REFERENCE WS-PPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-PTAG WS-PPTR LS-PRM-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-SARR-IN.

      * @subprogram CSRD-SQL-SARR-PGA Format OCCURS scalar array as SQL
      * ARRAY[...].
      * @param [in] LS-KIND Scalar kind.
      * @param [in] LS-EARR Contiguous OCCURS scalar array.
      * @param [in] LS-STRIDE Element byte stride.
      * @param [in] LS-CNT Element count.
      * @param [in] LS-DIG Precision digits.
      * @param [in] LS-SCL Scale digits.
      * @param [in] LS-SGN Signed flag.
      * @param [in] LS-BRACE Non-zero for '{...}' brace syntax, 0 for
      * ARRAY[...].
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-SQL Destination SQL ARRAY literal.
      * @param [in] LS-SQL-CAP Capacity of LS-OUT-SQL.
      * @param [out] LS-OUT-LEN Unpadded SQL length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes ARRAY[...] or '{...}' literal to LS-OUT-SQL.
      * @errors CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-SARR-PGA.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-SARR-PGA".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-KIND Scalar kind.
       01 LS-KIND                              PIC S9(9) COMP-5.
      * @record LS-EARR Contiguous scalar array.
       01 LS-EARR                              PIC X(65536).
      * @record LS-STRIDE Element byte stride.
       01 LS-STRIDE                            PIC 9(9) COMP-5.
      * @record LS-CNT Element count.
       01 LS-CNT                               PIC 9(9) COMP-5.
      * @record LS-DIG Precision digits.
       01 LS-DIG                               PIC 9(9) COMP-5.
      * @record LS-SCL Scale digits.
       01 LS-SCL                               PIC 9(9) COMP-5.
      * @record LS-SGN Signed flag.
       01 LS-SGN                               PIC S9(9) COMP-5.
      * @record LS-BRACE Brace syntax flag.
       01 LS-BRACE                             PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-SQL Output SQL buffer.
       01 LS-OUT-SQL                           PIC X(65536).
      * @record LS-SQL-CAP SQL capacity.
       01 LS-SQL-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-KIND LS-EARR LS-STRIDE LS-CNT LS-DIG
               LS-SCL
           LS-SGN LS-BRACE LS-WOPTS LS-OUT-SQL LS-SQL-CAP
           LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Emit SQL ARRAY[...] literal.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "cobol_serde_sql_scalar_arr_to_pg_array"
           USING BY VALUE LS-KIND
           BY REFERENCE LS-EARR
           BY VALUE LS-STRIDE
           BY VALUE LS-CNT
           BY VALUE LS-DIG
           BY VALUE LS-SCL
           BY VALUE LS-SGN
           BY VALUE LS-BRACE
           BY REFERENCE WS-WO-REC
           BY REFERENCE LS-OUT-SQL
           BY VALUE LS-SQL-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-SARR-PGA.

      * @subprogram CSRD-SQL-PGA-SARR Parse SQL ARRAY[...] / '{...}' to
      * OCCURS array.
      * @param [in] LS-PGARR Source SQL ARRAY[...] or '{...}' literal.
      * @param [in] LS-PLEN Byte length of LS-PGARR.
      * @param [in] LS-KIND Scalar kind.
      * @param [in] LS-STRIDE Element byte stride.
      * @param [in] LS-DIG Precision digits.
      * @param [in] LS-SCL Scale digits.
      * @param [in] LS-SGN Signed flag.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-EARR Destination OCCURS scalar array.
      * @param [in] LS-MAX-ELEMS Max element capacity.
      * @param [out] LS-OUT-CNT Hydrated element count.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-EARR and LS-OUT-CNT.
      * @errors CSRD-ERR-SQL-SYNTAX or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-PGA-SARR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-PGA-SARR".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-PGARR Source SQL array literal.
       01 LS-PGARR                             PIC X(65536).
      * @record LS-PLEN Literal length.
       01 LS-PLEN                              PIC 9(9) COMP-5.
      * @record LS-KIND Scalar kind.
       01 LS-KIND                              PIC S9(9) COMP-5.
      * @record LS-STRIDE Element byte stride.
       01 LS-STRIDE                            PIC 9(9) COMP-5.
      * @record LS-DIG Precision digits.
       01 LS-DIG                               PIC 9(9) COMP-5.
      * @record LS-SCL Scale digits.
       01 LS-SCL                               PIC 9(9) COMP-5.
      * @record LS-SGN Signed flag.
       01 LS-SGN                               PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-EARR Output scalar array.
       01 LS-OUT-EARR                         PIC X(65536).
      * @record LS-MAX-ELEMS Max elements.
       01 LS-MAX-ELEMS                         PIC 9(9) COMP-5.
      * @record LS-OUT-CNT Hydrated element count.
       01 LS-OUT-CNT                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-PGARR LS-PLEN LS-KIND LS-STRIDE
               LS-DIG LS-SCL
           LS-SGN LS-WOPTS LS-OUT-EARR LS-MAX-ELEMS LS-OUT-CNT
       LS-ERR.
      * @paragraph MAIN-PARA Parse SQL ARRAY literal into OCCURS scalar
      * array.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "cobol_serde_sql_scalar_arr_from_pg_array"
           USING BY REFERENCE LS-PGARR
           BY VALUE LS-PLEN
           BY VALUE LS-KIND
           BY VALUE LS-STRIDE
           BY VALUE LS-DIG
           BY VALUE LS-SCL
           BY VALUE LS-SGN
           BY REFERENCE WS-WO-REC
           BY REFERENCE LS-OUT-EARR
           BY VALUE LS-MAX-ELEMS
           BY REFERENCE LS-OUT-CNT
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-PGA-SARR.

      * @subprogram CSRD-SQL-RSET-SAR Hydrate OCCURS scalar array from
      * rowset column.
      * @param [in] LS-RSET-HDL SQL rowset handle ("CSRDRS01").
      * @param [in] LS-COL-IDX 0-based column index.
      * @param [in] LS-KIND Scalar kind.
      * @param [in] LS-STRIDE Element byte stride.
      * @param [in] LS-DIG Precision digits.
      * @param [in] LS-SCL Scale digits.
      * @param [in] LS-SGN Signed flag.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-EARR Destination OCCURS scalar array.
      * @param [in] LS-MAX-ELEMS Max elements.
      * @param [out] LS-OUT-CNT Hydrated row count.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Extracts column across N rows into LS-OUT-EARR.
      * @errors CSRD-ERR-OUT-OF-BOUNDS or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-RSET-SAR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated rowset pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDRS01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-RSET-SAR".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-RSET-HDL SQL rowset handle.
       01 LS-RSET-HDL                          PIC X(24).
      * @record LS-COL-IDX Column index.
       01 LS-COL-IDX                           PIC 9(9) COMP-5.
      * @record LS-KIND Scalar kind.
       01 LS-KIND                              PIC S9(9) COMP-5.
      * @record LS-STRIDE Element stride.
       01 LS-STRIDE                            PIC 9(9) COMP-5.
      * @record LS-DIG Precision digits.
       01 LS-DIG                               PIC 9(9) COMP-5.
      * @record LS-SCL Scale digits.
       01 LS-SCL                               PIC 9(9) COMP-5.
      * @record LS-SGN Signed flag.
       01 LS-SGN                               PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-EARR Output scalar array.
       01 LS-OUT-EARR                         PIC X(65536).
      * @record LS-MAX-ELEMS Max elements.
       01 LS-MAX-ELEMS                         PIC 9(9) COMP-5.
      * @record LS-OUT-CNT Hydrated count.
       01 LS-OUT-CNT                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-RSET-HDL LS-COL-IDX LS-KIND LS-STRIDE
               LS-DIG
           LS-SCL LS-SGN LS-WOPTS LS-OUT-EARR LS-MAX-ELEMS
           LS-OUT-CNT LS-ERR.
      * @paragraph MAIN-PARA Hydrate OCCURS scalar array from SQL rowset
      * column.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-RSET-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_sql_scalar_arr_from_rowset"
           USING BY VALUE WS-PTR
           BY VALUE LS-COL-IDX
           BY VALUE LS-KIND
           BY VALUE LS-STRIDE
           BY VALUE LS-DIG
           BY VALUE LS-SCL
           BY VALUE LS-SGN
           BY REFERENCE WS-WO-REC
           BY REFERENCE LS-OUT-EARR
           BY VALUE LS-MAX-ELEMS
           BY REFERENCE LS-OUT-CNT
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-RSET-SAR.

      * @subprogram CSRD-SQL-TO-DDL Emit dialect-specific CREATE TABLE
      * DDL for type.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-TBL Table name buffer.
      * @param [in] LS-TLEN Table name byte length.
      * @param [in] LS-DIALECT SQL dialect enum (0..5).
      * @param [out] LS-OUT-SQL Destination DDL text.
      * @param [in] LS-SQL-CAP Capacity of LS-OUT-SQL.
      * @param [out] LS-OUT-LEN Unpadded DDL length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes CREATE TABLE statement to LS-OUT-SQL.
      * @errors CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-TO-DDL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated type pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-TO-DDL".
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-TBL Table name buffer.
       01 LS-TBL                               PIC X(256).
      * @record LS-TLEN Table name length.
       01 LS-TLEN                              PIC 9(9) COMP-5.
      * @record LS-DIALECT SQL dialect.
       01 LS-DIALECT                           PIC S9(9) COMP-5.
      * @record LS-OUT-SQL Output DDL buffer.
       01 LS-OUT-SQL                           PIC X(65536).
      * @record LS-SQL-CAP DDL buffer capacity.
       01 LS-SQL-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-TBL LS-TLEN LS-DIALECT
               LS-OUT-SQL
           LS-SQL-CAP LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Generate CREATE TABLE DDL from type handle.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_sql_type_to_ddl"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-TBL
           BY VALUE LS-TLEN
           BY VALUE LS-DIALECT
           BY REFERENCE LS-OUT-SQL
           BY VALUE LS-SQL-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-TO-DDL.

      * @subprogram CSRD-SQL-DDL-CPY Convert SQL CREATE TABLE DDL into
      * COBOL Copybook.
      * @param [in] LS-DDL SQL CREATE TABLE statement buffer.
      * @param [in] LS-DLEN Byte length of LS-DDL.
      * @param [in] LS-FMT Output Copybook format (1=fixed, 2=free).
      * @param [in] LS-DCLGEN Non-zero to emit Db2 EXEC SQL DECLARE + 49
      * VARCHAR.
      * @param [out] LS-OUT-CPY Destination COBOL Copybook buffer.
      * @param [in] LS-CPY-CAP Capacity of LS-OUT-CPY.
      * @param [out] LS-OUT-LEN Unpadded Copybook byte length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes generated COBOL Copybook to LS-OUT-CPY.
      * @errors CSRD-ERR-SQL-SYNTAX or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-DDL-CPY.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-DDL-CPY".
       LINKAGE SECTION.
      * @record LS-DDL SQL DDL buffer.
       01 LS-DDL                               PIC X(65536).
      * @record LS-DLEN DDL length.
       01 LS-DLEN                              PIC 9(9) COMP-5.
      * @record LS-FMT Copybook format.
       01 LS-FMT                               PIC S9(9) COMP-5.
      * @record LS-DCLGEN Emit DCLGEN flag.
       01 LS-DCLGEN                            PIC S9(9) COMP-5.
      * @record LS-OUT-CPY Output Copybook buffer.
       01 LS-OUT-CPY                           PIC X(65536).
      * @record LS-CPY-CAP Copybook capacity.
       01 LS-CPY-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-DDL LS-DLEN LS-FMT LS-DCLGEN
               LS-OUT-CPY
           LS-CPY-CAP LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Convert SQL DDL to COBOL Copybook.
       MAIN-PARA.
           CALL "cobol_serde_sql_ddl_to_cpy"
           USING BY REFERENCE LS-DDL
           BY VALUE LS-DLEN
           BY VALUE LS-FMT
           BY VALUE LS-DCLGEN
           BY REFERENCE LS-OUT-CPY
           BY VALUE LS-CPY-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-DDL-CPY.

      * @subprogram CSRD-SQL-REC-INS Emit SQL INSERT for single 01 wire
      * record.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-TBL Table name.
      * @param [in] LS-TLEN Table name length.
      * @param [in] LS-REC Wire record buffer.
      * @param [in] LS-RLEN Wire record length.
      * @param [in] LS-DIALECT SQL dialect.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-PMODE Parameter mode (0=inline,
      * 1..3=parameterized).
      * @param [out] LS-OUT-SQL Destination SQL INSERT statement.
      * @param [in] LS-SQL-CAP SQL buffer capacity.
      * @param [out] LS-OUT-LEN Unpadded SQL length.
      * @param [out] LS-PRM-HDL Output bind-params handle ("CSRDPM01")
      * when PMODE!=0.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes INSERT INTO tbl (...) VALUES (...) to LS-OUT-SQL.
      * @errors CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-REC-INS.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-TPTR Validated type pointer.
       01 WS-TPTR                              USAGE POINTER VALUE NULL.
      * @record WS-PPTR Output params pointer.
       01 WS-PPTR                              USAGE POINTER VALUE NULL.
      * @record WS-NULL-PTR Null indicator pointer.
       01 WS-NULL-PTR                          USAGE POINTER VALUE NULL.
      * @record WS-ZERO-U Zero indicator count.
       01 WS-ZERO-U                            PIC 9(9) COMP-5 VALUE 0.
      * @record WS-TTAG Expected type tag.
       01 WS-TTAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-PTAG Output params tag.
       01 WS-PTAG PIC X(8) VALUE "CSRDPM01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-REC-INS".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-TBL Table name.
       01 LS-TBL                               PIC X(256).
      * @record LS-TLEN Table name length.
       01 LS-TLEN                              PIC 9(9) COMP-5.
      * @record LS-REC Wire record buffer.
       01 LS-REC                               PIC X(65536).
      * @record LS-RLEN Record length.
       01 LS-RLEN                              PIC 9(9) COMP-5.
      * @record LS-DIALECT SQL dialect.
       01 LS-DIALECT                           PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-PMODE Parameter mode.
       01 LS-PMODE                             PIC S9(9) COMP-5.
      * @record LS-OUT-SQL Output SQL buffer.
       01 LS-OUT-SQL                           PIC X(65536).
      * @record LS-SQL-CAP SQL capacity.
       01 LS-SQL-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-PRM-HDL Output params handle.
       01 LS-PRM-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-TBL LS-TLEN LS-REC
               LS-RLEN
           LS-DIALECT LS-WOPTS LS-PMODE LS-OUT-SQL LS-SQL-CAP
           LS-OUT-LEN LS-PRM-HDL LS-ERR.
      * @paragraph MAIN-PARA Emit SQL INSERT for single 01 record.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           SET WS-PPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TTAG WS-TPTR
               END-CALL
           CALL "cobol_serde_sql_rec_to_insert"
           USING BY VALUE WS-TPTR
           BY REFERENCE LS-TBL
           BY VALUE LS-TLEN
           BY REFERENCE LS-REC
           BY VALUE LS-RLEN
           BY VALUE WS-NULL-PTR
           BY VALUE WS-ZERO-U
           BY VALUE LS-DIALECT
           BY REFERENCE WS-WO-REC
           BY VALUE LS-PMODE
           BY REFERENCE LS-OUT-SQL
           BY VALUE LS-SQL-CAP
           BY REFERENCE LS-OUT-LEN
           BY REFERENCE WS-PPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-PTAG WS-PPTR LS-PRM-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-REC-INS.

      * @subprogram CSRD-SQL-REC-UPS Emit dialect-specific SQL UPSERT
      * for 01 record.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-TBL Table name.
      * @param [in] LS-TLEN Table name length.
      * @param [in] LS-PK Primary-key column name.
      * @param [in] LS-PK-LEN Primary-key length.
      * @param [in] LS-REC Wire record buffer.
      * @param [in] LS-RLEN Wire record length.
      * @param [in] LS-DIALECT SQL dialect (SQLite/PG ON CONFLICT,
      * MySQL, Db2 MERGE).
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-PMODE Parameter mode.
      * @param [out] LS-OUT-SQL Destination SQL UPSERT statement.
      * @param [in] LS-SQL-CAP SQL capacity.
      * @param [out] LS-OUT-LEN Unpadded SQL length.
      * @param [out] LS-PRM-HDL Output bind-params handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes UPSERT / MERGE SQL to LS-OUT-SQL.
      * @errors CSRD-ERR-NOT-FOUND or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-REC-UPS.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-TPTR Validated type pointer.
       01 WS-TPTR                              USAGE POINTER VALUE NULL.
      * @record WS-PPTR Output params pointer.
       01 WS-PPTR                              USAGE POINTER VALUE NULL.
      * @record WS-NULL-PTR Null indicator pointer.
       01 WS-NULL-PTR                          USAGE POINTER VALUE NULL.
      * @record WS-ZERO-U Zero indicator count.
       01 WS-ZERO-U                            PIC 9(9) COMP-5 VALUE 0.
      * @record WS-TTAG Expected type tag.
       01 WS-TTAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-PTAG Output params tag.
       01 WS-PTAG PIC X(8) VALUE "CSRDPM01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-REC-UPS".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-TBL Table name.
       01 LS-TBL                               PIC X(256).
      * @record LS-TLEN Table name length.
       01 LS-TLEN                              PIC 9(9) COMP-5.
      * @record LS-PK Primary key column name.
       01 LS-PK                                PIC X(256).
      * @record LS-PK-LEN PK length.
       01 LS-PK-LEN                            PIC 9(9) COMP-5.
      * @record LS-REC Wire record buffer.
       01 LS-REC                               PIC X(65536).
      * @record LS-RLEN Record length.
       01 LS-RLEN                              PIC 9(9) COMP-5.
      * @record LS-DIALECT SQL dialect.
       01 LS-DIALECT                           PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-PMODE Parameter mode.
       01 LS-PMODE                             PIC S9(9) COMP-5.
      * @record LS-OUT-SQL Output SQL buffer.
       01 LS-OUT-SQL                           PIC X(65536).
      * @record LS-SQL-CAP SQL capacity.
       01 LS-SQL-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-PRM-HDL Output params handle.
       01 LS-PRM-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-TBL LS-TLEN LS-PK
               LS-PK-LEN
           LS-REC LS-RLEN LS-DIALECT LS-WOPTS LS-PMODE
           LS-OUT-SQL LS-SQL-CAP LS-OUT-LEN LS-PRM-HDL LS-ERR.
      * @paragraph MAIN-PARA Emit SQL UPSERT for single 01 record.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           SET WS-PPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TTAG WS-TPTR
               END-CALL
           CALL "cobol_serde_sql_rec_to_upsert"
           USING BY VALUE WS-TPTR
           BY REFERENCE LS-TBL
           BY VALUE SIZE 4 LS-TLEN
           BY REFERENCE LS-PK
           BY VALUE SIZE 4 LS-PK-LEN
           BY REFERENCE LS-REC
           BY VALUE SIZE 4 LS-RLEN
           BY VALUE WS-NULL-PTR
           BY VALUE SIZE 4 WS-ZERO-U
           BY VALUE SIZE 4 LS-DIALECT
           BY REFERENCE WS-WO-REC
           BY VALUE SIZE 4 LS-PMODE
           BY REFERENCE LS-OUT-SQL
           BY VALUE SIZE 4 LS-SQL-CAP
           BY REFERENCE LS-OUT-LEN
           BY REFERENCE WS-PPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-PTAG WS-PPTR LS-PRM-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-REC-UPS.

      * @subprogram CSRD-SQL-REC-UPD Emit SQL UPDATE ... SET ... WHERE
      * pk = ...
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-TBL Table name.
      * @param [in] LS-TLEN Table name length.
      * @param [in] LS-PK Primary-key column name.
      * @param [in] LS-PK-LEN Primary-key length.
      * @param [in] LS-REC Wire record buffer.
      * @param [in] LS-RLEN Wire record length.
      * @param [in] LS-DIALECT SQL dialect.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-PMODE Parameter mode.
      * @param [out] LS-OUT-SQL Destination SQL UPDATE statement.
      * @param [in] LS-SQL-CAP SQL capacity.
      * @param [out] LS-OUT-LEN Unpadded SQL length.
      * @param [out] LS-PRM-HDL Output bind-params handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes UPDATE statement to LS-OUT-SQL.
      * @errors CSRD-ERR-NOT-FOUND or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-REC-UPD.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-TPTR Validated type pointer.
       01 WS-TPTR                              USAGE POINTER VALUE NULL.
      * @record WS-PPTR Output params pointer.
       01 WS-PPTR                              USAGE POINTER VALUE NULL.
      * @record WS-NULL-PTR Null indicator pointer.
       01 WS-NULL-PTR                          USAGE POINTER VALUE NULL.
      * @record WS-ZERO-U Zero indicator count.
       01 WS-ZERO-U                            PIC 9(9) COMP-5 VALUE 0.
      * @record WS-TTAG Expected type tag.
       01 WS-TTAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-PTAG Output params tag.
       01 WS-PTAG PIC X(8) VALUE "CSRDPM01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-REC-UPD".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-TBL Table name.
       01 LS-TBL                               PIC X(256).
      * @record LS-TLEN Table name length.
       01 LS-TLEN                              PIC 9(9) COMP-5.
      * @record LS-PK Primary key column name.
       01 LS-PK                                PIC X(256).
      * @record LS-PK-LEN PK length.
       01 LS-PK-LEN                            PIC 9(9) COMP-5.
      * @record LS-REC Wire record buffer.
       01 LS-REC                               PIC X(65536).
      * @record LS-RLEN Record length.
       01 LS-RLEN                              PIC 9(9) COMP-5.
      * @record LS-DIALECT SQL dialect.
       01 LS-DIALECT                           PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-PMODE Parameter mode.
       01 LS-PMODE                             PIC S9(9) COMP-5.
      * @record LS-OUT-SQL Output SQL buffer.
       01 LS-OUT-SQL                           PIC X(65536).
      * @record LS-SQL-CAP SQL capacity.
       01 LS-SQL-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-PRM-HDL Output params handle.
       01 LS-PRM-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-TBL LS-TLEN LS-PK
               LS-PK-LEN
           LS-REC LS-RLEN LS-DIALECT LS-WOPTS LS-PMODE
           LS-OUT-SQL LS-SQL-CAP LS-OUT-LEN LS-PRM-HDL LS-ERR.
      * @paragraph MAIN-PARA Emit SQL UPDATE for single 01 record.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           SET WS-PPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TTAG WS-TPTR
               END-CALL
           CALL "cobol_serde_sql_rec_to_update"
           USING BY VALUE WS-TPTR
           BY REFERENCE LS-TBL
           BY VALUE SIZE 4 LS-TLEN
           BY REFERENCE LS-PK
           BY VALUE SIZE 4 LS-PK-LEN
           BY REFERENCE LS-REC
           BY VALUE SIZE 4 LS-RLEN
           BY VALUE WS-NULL-PTR
           BY VALUE SIZE 4 WS-ZERO-U
           BY VALUE SIZE 4 LS-DIALECT
           BY REFERENCE WS-WO-REC
           BY VALUE SIZE 4 LS-PMODE
           BY REFERENCE LS-OUT-SQL
           BY VALUE SIZE 4 LS-SQL-CAP
           BY REFERENCE LS-OUT-LEN
           BY REFERENCE WS-PPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-PTAG WS-PPTR LS-PRM-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-REC-UPD.

      * @subprogram CSRD-SQL-REC-SEL Emit projected SELECT column list
      * for 01 record.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-ALIAS Optional table alias (empty/spaces if
      * none).
      * @param [in] LS-ALEN Alias byte length (0 if none).
      * @param [in] LS-DIALECT SQL dialect.
      * @param [out] LS-OUT-SQL Destination column list buffer.
      * @param [in] LS-SQL-CAP SQL capacity.
      * @param [out] LS-OUT-LEN Unpadded SQL length.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes quoted column projection list to LS-OUT-SQL.
      * @errors CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-REC-SEL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated type pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-REC-SEL".
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-ALIAS Table alias buffer.
       01 LS-ALIAS                             PIC X(256).
      * @record LS-ALEN Alias length.
       01 LS-ALEN                              PIC 9(9) COMP-5.
      * @record LS-DIALECT SQL dialect.
       01 LS-DIALECT                           PIC S9(9) COMP-5.
      * @record LS-OUT-SQL Output SQL buffer.
       01 LS-OUT-SQL                           PIC X(65536).
      * @record LS-SQL-CAP SQL capacity.
       01 LS-SQL-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-ALIAS LS-ALEN LS-DIALECT
           LS-OUT-SQL LS-SQL-CAP LS-OUT-LEN LS-ERR.
      * @paragraph MAIN-PARA Emit projected SELECT column list.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_sql_rec_to_select_cols"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-ALIAS
           BY VALUE LS-ALEN
           BY VALUE LS-DIALECT
           BY REFERENCE LS-OUT-SQL
           BY VALUE LS-SQL-CAP
           BY REFERENCE LS-OUT-LEN
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-REC-SEL.

      * @subprogram CSRD-SQL-REC-ROW Dehydrate 01 wire record into
      * CSRD-ROW-HDL.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-REC Wire record buffer.
      * @param [in] LS-RLEN Wire record length.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-ROW-HDL Output SQL row handle ("CSRDRW01").
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-ROW-HDL on CSRD-OK.
      * @errors CSRD-ERR-BUFFER-TOO-SMALL.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-REC-ROW.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-TPTR Validated type pointer.
       01 WS-TPTR                              USAGE POINTER VALUE NULL.
      * @record WS-RPTR Output row pointer.
       01 WS-RPTR                              USAGE POINTER VALUE NULL.
      * @record WS-NULL-PTR Null indicator pointer.
       01 WS-NULL-PTR                          USAGE POINTER VALUE NULL.
      * @record WS-ZERO-U Zero indicator count.
       01 WS-ZERO-U                            PIC 9(9) COMP-5 VALUE 0.
      * @record WS-TTAG Expected type tag.
       01 WS-TTAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-RTAG Output row tag.
       01 WS-RTAG PIC X(8) VALUE "CSRDRW01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-REC-ROW".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-REC Wire record buffer.
       01 LS-REC                               PIC X(65536).
      * @record LS-RLEN Record length.
       01 LS-RLEN                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-ROW-HDL Output SQL row handle.
       01 LS-OUT-ROW-HDL                       PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-REC LS-RLEN LS-WOPTS
           LS-OUT-ROW-HDL LS-ERR.
      * @paragraph MAIN-PARA Convert 01 record into driver-agnostic SQL
      * row.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           SET WS-RPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TTAG WS-TPTR
               END-CALL
           CALL "cobol_serde_sql_rec_to_row"
           USING BY VALUE WS-TPTR
           BY REFERENCE LS-REC
           BY VALUE LS-RLEN
           BY VALUE WS-NULL-PTR
           BY VALUE WS-ZERO-U
           BY REFERENCE WS-WO-REC
           BY REFERENCE WS-RPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-RTAG WS-RPTR
               LS-OUT-ROW-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-REC-ROW.

      * @subprogram CSRD-SQL-ROW-REC Hydrate 01 wire record from
      * CSRD-ROW-HDL.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-ROW-HDL Source SQL row handle.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-VAL88 Validate level-88 flag.
      * @param [out] LS-OUT-REC Destination wire record buffer.
      * @param [in] LS-RCAP Record buffer capacity.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Hydrates LS-OUT-REC from typed SQL row map.
      * @errors CSRD-ERR-ENUM-UNKNOWN or CSRD-ERR-NULL-VALUE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-ROW-REC.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-TPTR Validated type pointer.
       01 WS-TPTR                              USAGE POINTER VALUE NULL.
      * @record WS-RPTR Validated row pointer.
       01 WS-RPTR                              USAGE POINTER VALUE NULL.
      * @record WS-NULL-PTR Null indicator pointer.
       01 WS-NULL-PTR                          USAGE POINTER VALUE NULL.
      * @record WS-ZERO-U Zero indicator count.
       01 WS-ZERO-U                            PIC 9(9) COMP-5 VALUE 0.
      * @record WS-TTAG Expected type tag.
       01 WS-TTAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-RTAG Expected row tag.
       01 WS-RTAG PIC X(8) VALUE "CSRDRW01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-ROW-REC".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-ROW-HDL SQL row handle.
       01 LS-ROW-HDL                           PIC X(24).
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-VAL88 Validate level-88 flag.
       01 LS-VAL88                             PIC S9(9) COMP-5.
      * @record LS-OUT-REC Destination wire record.
       01 LS-OUT-REC                           PIC X(65536).
      * @record LS-RCAP Record capacity.
       01 LS-RCAP                              PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-ROW-HDL LS-WOPTS LS-VAL88
           LS-OUT-REC LS-RCAP LS-ERR.
      * @paragraph MAIN-PARA Hydrate 01 record from SQL row handle.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TTAG WS-TPTR
               END-CALL
           CALL "CSRD-SYNC-PTR" USING LS-ROW-HDL WS-RTAG WS-RPTR
               END-CALL
           CALL "cobol_serde_sql_rec_from_row"
           USING BY VALUE WS-TPTR
           BY VALUE WS-RPTR
           BY REFERENCE WS-WO-REC
           BY VALUE LS-VAL88
           BY REFERENCE LS-OUT-REC
           BY VALUE LS-RCAP
           BY VALUE WS-NULL-PTR
           BY VALUE WS-ZERO-U
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-ROW-REC.

      * @subprogram CSRD-SQL-INS-REC Parse SQL INSERT ... VALUES into 01
      * wire record.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-SQL SQL INSERT ... VALUES statement.
      * @param [in] LS-SLEN Byte length of LS-SQL.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-VAL88 Validate level-88 flag.
      * @param [out] LS-OUT-REC Destination wire record buffer.
      * @param [in] LS-RCAP Record capacity.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Hydrates LS-OUT-REC directly from SQL tuple.
      * @errors CSRD-ERR-SQL-SYNTAX or CSRD-ERR-ENUM-UNKNOWN.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-INS-REC.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated type pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-NULL-PTR Null indicator pointer.
       01 WS-NULL-PTR                          USAGE POINTER VALUE NULL.
      * @record WS-ZERO-U Zero indicator count.
       01 WS-ZERO-U                            PIC 9(9) COMP-5 VALUE 0.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-INS-REC".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-SQL SQL INSERT text.
       01 LS-SQL                               PIC X(65536).
      * @record LS-SLEN SQL length.
       01 LS-SLEN                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-VAL88 Validate level-88 flag.
       01 LS-VAL88                             PIC S9(9) COMP-5.
      * @record LS-OUT-REC Destination wire record.
       01 LS-OUT-REC                           PIC X(65536).
      * @record LS-RCAP Record capacity.
       01 LS-RCAP                              PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-SQL LS-SLEN LS-WOPTS
               LS-VAL88
           LS-OUT-REC LS-RCAP LS-ERR.
      * @paragraph MAIN-PARA Parse SQL INSERT tuple into 01 wire record.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_sql_rec_from_insert_sql"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-SQL
           BY VALUE LS-SLEN
           BY REFERENCE WS-WO-REC
           BY VALUE LS-VAL88
           BY REFERENCE LS-OUT-REC
           BY VALUE LS-RCAP
           BY VALUE WS-NULL-PTR
           BY VALUE WS-ZERO-U
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-INS-REC.

      * @subprogram CSRD-SQL-RARR-INS Emit multi-row batch SQL INSERT
      * for OCCURS rec.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-TBL Table name.
      * @param [in] LS-TLEN Table name length.
      * @param [in] LS-RARR Contiguous OCCURS record array.
      * @param [in] LS-ROWS Active row count.
      * @param [in] LS-DIALECT SQL dialect.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-PMODE Parameter mode.
      * @param [out] LS-OUT-SQL Destination multi-row INSERT SQL.
      * @param [in] LS-SQL-CAP SQL capacity.
      * @param [out] LS-OUT-LEN Unpadded SQL length.
      * @param [out] LS-PRM-HDL Output bind-params handle.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Writes batch INSERT INTO tbl VALUES (...), (...) to
      * LS-OUT-SQL.
      * @errors CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-RARR-INS.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-TPTR Validated type pointer.
       01 WS-TPTR                              USAGE POINTER VALUE NULL.
      * @record WS-PPTR Output params pointer.
       01 WS-PPTR                              USAGE POINTER VALUE NULL.
      * @record WS-TTAG Expected type tag.
       01 WS-TTAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-PTAG Output params tag.
       01 WS-PTAG PIC X(8) VALUE "CSRDPM01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-RARR-INS".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-TBL Table name.
       01 LS-TBL                               PIC X(256).
      * @record LS-TLEN Table name length.
       01 LS-TLEN                              PIC 9(9) COMP-5.
      * @record LS-RARR Contiguous record array.
       01 LS-RARR                              PIC X(65536).
      * @record LS-ROWS Row count.
       01 LS-ROWS                              PIC 9(9) COMP-5.
      * @record LS-DIALECT SQL dialect.
       01 LS-DIALECT                           PIC S9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-PMODE Parameter mode.
       01 LS-PMODE                             PIC S9(9) COMP-5.
      * @record LS-OUT-SQL Output SQL buffer.
       01 LS-OUT-SQL                           PIC X(65536).
      * @record LS-SQL-CAP SQL capacity.
       01 LS-SQL-CAP                           PIC 9(9) COMP-5.
      * @record LS-OUT-LEN Output length.
       01 LS-OUT-LEN                           PIC 9(9) COMP-5.
      * @record LS-PRM-HDL Output params handle.
       01 LS-PRM-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-TBL LS-TLEN LS-RARR
               LS-ROWS
           LS-DIALECT LS-WOPTS LS-PMODE LS-OUT-SQL LS-SQL-CAP
           LS-OUT-LEN LS-PRM-HDL LS-ERR.
      * @paragraph MAIN-PARA Emit multi-row batch INSERT SQL.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           SET WS-PPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TTAG WS-TPTR
               END-CALL
           CALL "cobol_serde_sql_rec_arr_to_insert"
           USING BY VALUE WS-TPTR
           BY REFERENCE LS-TBL
           BY VALUE LS-TLEN
           BY REFERENCE LS-RARR
           BY VALUE LS-ROWS
           BY VALUE LS-DIALECT
           BY REFERENCE WS-WO-REC
           BY VALUE LS-PMODE
           BY REFERENCE LS-OUT-SQL
           BY VALUE LS-SQL-CAP
           BY REFERENCE LS-OUT-LEN
           BY REFERENCE WS-PPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-PTAG WS-PPTR LS-PRM-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-RARR-INS.

      * @subprogram CSRD-SQL-RARR-RST Dehydrate OCCURS record array to
      * CSRD-ROWSET.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-RARR Contiguous OCCURS record array.
      * @param [in] LS-ROWS Active row count.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [out] LS-OUT-RSET-HDL Output SQL rowset handle
      * ("CSRDRS01").
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-RSET-HDL on CSRD-OK.
      * @errors CSRD-ERR-MEMORY.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-RARR-RST.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-TPTR Validated type pointer.
       01 WS-TPTR                              USAGE POINTER VALUE NULL.
      * @record WS-RSPTR Output rowset pointer.
       01 WS-RSPTR                             USAGE POINTER VALUE NULL.
      * @record WS-TTAG Expected type tag.
       01 WS-TTAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-RSTAG Output rowset tag.
       01 WS-RSTAG PIC X(8) VALUE "CSRDRS01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-RARR-RST".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-RARR Contiguous record array.
       01 LS-RARR                              PIC X(65536).
      * @record LS-ROWS Row count.
       01 LS-ROWS                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-OUT-RSET-HDL Output SQL rowset handle.
       01 LS-OUT-RSET-HDL                      PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-RARR LS-ROWS LS-WOPTS
           LS-OUT-RSET-HDL LS-ERR.
      * @paragraph MAIN-PARA Dehydrate OCCURS record array into SQL
      * rowset.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           SET WS-RSPTR TO NULL
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TTAG WS-TPTR
               END-CALL
           CALL "cobol_serde_sql_rec_arr_to_rowset"
           USING BY VALUE WS-TPTR
           BY REFERENCE LS-RARR
           BY VALUE LS-ROWS
           BY REFERENCE WS-WO-REC
           BY REFERENCE WS-RSPTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-RSTAG WS-RSPTR
               LS-OUT-RSET-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-RARR-RST.

      * @subprogram CSRD-SQL-RST-RARR Hydrate OCCURS record array from
      * CSRD-ROWSET.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-RSET-HDL Source SQL rowset handle.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-VAL88 Validate level-88 flag.
      * @param [out] LS-OUT-RARR Destination OCCURS record array.
      * @param [in] LS-MAX-ROWS Max row capacity.
      * @param [out] LS-OUT-ROWS Hydrated row count.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Bulk-hydrates LS-OUT-RARR from SQL rowset.
      * @errors CSRD-ERR-TRUNCATION or CSRD-ERR-ENUM-UNKNOWN.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-RST-RARR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-TPTR Validated type pointer.
       01 WS-TPTR                              USAGE POINTER VALUE NULL.
      * @record WS-RSPTR Validated rowset pointer.
       01 WS-RSPTR                             USAGE POINTER VALUE NULL.
      * @record WS-TTAG Expected type tag.
       01 WS-TTAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-RSTAG Expected rowset tag.
       01 WS-RSTAG PIC X(8) VALUE "CSRDRS01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-RST-RARR".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-RSET-HDL SQL rowset handle.
       01 LS-RSET-HDL                          PIC X(24).
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-VAL88 Validate level-88 flag.
       01 LS-VAL88                             PIC S9(9) COMP-5.
      * @record LS-OUT-RARR Destination record array.
       01 LS-OUT-RARR                          PIC X(65536).
      * @record LS-MAX-ROWS Max rows.
       01 LS-MAX-ROWS                          PIC 9(9) COMP-5.
      * @record LS-OUT-ROWS Hydrated row count.
       01 LS-OUT-ROWS                          PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-RSET-HDL LS-WOPTS
               LS-VAL88
           LS-OUT-RARR LS-MAX-ROWS LS-OUT-ROWS LS-ERR.
      * @paragraph MAIN-PARA Bulk-hydrate OCCURS record array from SQL
      * rowset.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TTAG WS-TPTR
               END-CALL
           CALL "CSRD-SYNC-PTR" USING LS-RSET-HDL WS-RSTAG WS-RSPTR
               END-CALL
           CALL "cobol_serde_sql_rec_arr_from_rowset"
           USING BY VALUE WS-TPTR
           BY VALUE WS-RSPTR
           BY REFERENCE WS-WO-REC
           BY VALUE LS-VAL88
           BY REFERENCE LS-OUT-RARR
           BY VALUE LS-MAX-ROWS
           BY REFERENCE LS-OUT-ROWS
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-RST-RARR.

      * @subprogram CSRD-SQL-VALS-RAR Parse multi-row SQL VALUES dump to
      * OCCURS rec.
      * @param [in] LS-TYPE-HDL Parsed type handle.
      * @param [in] LS-SQL Multi-row SQL INSERT ... VALUES (...), (...)
      * text.
      * @param [in] LS-SLEN Byte length of LS-SQL.
      * @param [in] LS-WOPTS CSRD-WIRE-OPTS envelope.
      * @param [in] LS-VAL88 Validate level-88 flag.
      * @param [out] LS-OUT-RARR Destination OCCURS record array.
      * @param [in] LS-MAX-ROWS Max rows.
      * @param [out] LS-OUT-ROWS Hydrated row count.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-RARR and LS-OUT-ROWS from SQL dump.
      * @errors CSRD-ERR-SQL-SYNTAX or CSRD-ERR-TRUNCATION.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-VALS-RAR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated type pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDTY01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-VALS-RAR".
      * @record WS-WO-REC 01-level 16-byte wire_opts_t copy.
       01 WS-WO-REC PIC X(16) VALUE LOW-VALUES.
       LINKAGE SECTION.
      * @record LS-TYPE-HDL Type handle.
       01 LS-TYPE-HDL                          PIC X(24).
      * @record LS-SQL Multi-row SQL VALUES dump.
       01 LS-SQL                               PIC X(65536).
      * @record LS-SLEN SQL length.
       01 LS-SLEN                              PIC 9(9) COMP-5.
      * @record LS-WOPTS Wire options envelope.
       01 LS-WOPTS.
      * @field LS-WO-TAG Tag.
           05 LS-WO-TAG                         PIC X(8).
      * @field LS-WO-REC 16-byte wire_opts_t.
           05 LS-WO-REC                         PIC X(16).
      * @record LS-VAL88 Validate level-88 flag.
       01 LS-VAL88                             PIC S9(9) COMP-5.
      * @record LS-OUT-RARR Destination record array.
       01 LS-OUT-RARR                          PIC X(65536).
      * @record LS-MAX-ROWS Max rows.
       01 LS-MAX-ROWS                          PIC 9(9) COMP-5.
      * @record LS-OUT-ROWS Hydrated row count.
       01 LS-OUT-ROWS                          PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-TYPE-HDL LS-SQL LS-SLEN LS-WOPTS
               LS-VAL88
           LS-OUT-RARR LS-MAX-ROWS LS-OUT-ROWS LS-ERR.
      * @paragraph MAIN-PARA Parse multi-row SQL VALUES dump into OCCURS
      * table.
       MAIN-PARA.
           MOVE LS-WO-REC TO WS-WO-REC
           CALL "CSRD-SYNC-PTR" USING LS-TYPE-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_sql_rec_arr_from_values_sql"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-SQL
           BY VALUE LS-SLEN
           BY REFERENCE WS-WO-REC
           BY VALUE LS-VAL88
           BY REFERENCE LS-OUT-RARR
           BY VALUE LS-MAX-ROWS
           BY REFERENCE LS-OUT-ROWS
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-VALS-RAR.

      * @subprogram CSRD-SQL-ROW-NEW Allocate empty CSRD-ROW-HDL SQL row
      * map.
      * @param [out] LS-ROW-HDL Output SQL row handle ("CSRDRW01").
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-ROW-HDL on CSRD-OK.
      * @errors CSRD-ERR-MEMORY.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-ROW-NEW.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR New row pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDRW01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-ROW-NEW".
       LINKAGE SECTION.
      * @record LS-ROW-HDL Output row handle.
       01 LS-ROW-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ROW-HDL LS-ERR.
      * @paragraph MAIN-PARA Allocate empty SQL row map.
       MAIN-PARA.
           SET WS-PTR TO NULL
           CALL "cobol_serde_sql_row_new"
           USING BY REFERENCE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-PTR LS-ROW-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-ROW-NEW.

      * @subprogram CSRD-SQL-ROW-FREE Destroy CSRD-ROW-HDL SQL row
      * handle.
      * @param [inout] LS-ROW-HDL SQL row handle to destroy.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Scrubs LS-ROW-HDL to "CSRDFREE" on CSRD-OK.
      * @errors CSRD-ERR-INVALID-HANDLE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-ROW-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDRW01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-ROW-FREE".
       LINKAGE SECTION.
      * @record LS-ROW-HDL SQL row handle.
       01 LS-ROW-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-ROW-HDL LS-ERR.
      * @paragraph MAIN-PARA Free SQL row handle.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-ROW-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_sql_row_free"
           USING BY VALUE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-SCRUB-HDL" USING WS-RC LS-ROW-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-ROW-FREE.

      * @subprogram CSRD-SQL-RSET-NEW Allocate empty CSRD-ROWSET-HDL SQL
      * rowset.
      * @param [out] LS-RSET-HDL Output SQL rowset handle ("CSRDRS01").
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-RSET-HDL on CSRD-OK.
      * @errors CSRD-ERR-MEMORY.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-RSET-NEW.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR New rowset pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDRS01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-RSET-NEW".
       LINKAGE SECTION.
      * @record LS-RSET-HDL Output rowset handle.
       01 LS-RSET-HDL                          PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-RSET-HDL LS-ERR.
      * @paragraph MAIN-PARA Allocate empty SQL rowset.
       MAIN-PARA.
           SET WS-PTR TO NULL
           CALL "cobol_serde_sql_rowset_new"
           USING BY REFERENCE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-INIT-HDL" USING WS-RC WS-TAG WS-PTR LS-RSET-HDL
               END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-RSET-NEW.

      * @subprogram CSRD-SQL-RSET-FRE Destroy CSRD-ROWSET-HDL SQL rowset
      * handle.
      * @param [inout] LS-RSET-HDL SQL rowset handle to destroy.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Scrubs LS-RSET-HDL to "CSRDFREE" on CSRD-OK.
      * @errors CSRD-ERR-INVALID-HANDLE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-RSET-FRE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDRS01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-RSET-FRE".
       LINKAGE SECTION.
      * @record LS-RSET-HDL SQL rowset handle.
       01 LS-RSET-HDL                          PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-RSET-HDL LS-ERR.
      * @paragraph MAIN-PARA Free SQL rowset handle.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-RSET-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_sql_rowset_free"
           USING BY VALUE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-SCRUB-HDL" USING WS-RC LS-RSET-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-RSET-FRE.

      * @subprogram CSRD-SQL-PRM-CNT Query bound parameter count in
      * CSRD-PARAMS-HDL.
      * @param [in] LS-PRM-HDL SQL bind-parameter vector handle
      * ("CSRDPM01").
      * @param [out] LS-OUT-CNT Bound parameter count.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Populates LS-OUT-CNT on CSRD-OK.
      * @errors CSRD-ERR-INVALID-HANDLE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-PRM-CNT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated params pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDPM01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-PRM-CNT".
       LINKAGE SECTION.
      * @record LS-PRM-HDL SQL params handle.
       01 LS-PRM-HDL                           PIC X(24).
      * @record LS-OUT-CNT Output count.
       01 LS-OUT-CNT                           PIC 9(9) COMP-5.
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-PRM-HDL LS-OUT-CNT LS-ERR.
      * @paragraph MAIN-PARA Query SQL bind parameter count.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-PRM-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_sql_params_count"
           USING BY VALUE WS-PTR
           BY REFERENCE LS-OUT-CNT
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-PRM-CNT.

      * @subprogram CSRD-SQL-PRM-FREE Destroy CSRD-PARAMS-HDL
      * bind-parameter handle.
      * @param [inout] LS-PRM-HDL SQL params handle to destroy.
      * @param [out] LS-ERR Unified CSRD-ERROR envelope.
      * @return Scrubs LS-PRM-HDL to "CSRDFREE" on CSRD-OK.
      * @errors CSRD-ERR-INVALID-HANDLE.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-SQL-PRM-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-RC C return status.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PTR Validated pointer.
       01 WS-PTR                               USAGE POINTER VALUE NULL.
      * @record WS-TAG Expected handle tag.
       01 WS-TAG PIC X(8) VALUE "CSRDPM01".
      * @record WS-OP Subprogram name.
       01 WS-OP PIC X(32) VALUE "CSRD-SQL-PRM-FREE".
       LINKAGE SECTION.
      * @record LS-PRM-HDL SQL params handle.
       01 LS-PRM-HDL                           PIC X(24).
      * @record LS-ERR Output CSRD-ERROR envelope.
       01 LS-ERR                               PIC X(188).
       PROCEDURE DIVISION USING LS-PRM-HDL LS-ERR.
      * @paragraph MAIN-PARA Free SQL bind-params handle.
       MAIN-PARA.
           CALL "CSRD-SYNC-PTR" USING LS-PRM-HDL WS-TAG WS-PTR END-CALL
           CALL "cobol_serde_sql_params_free"
           USING BY VALUE WS-PTR
           RETURNING WS-RC
           END-CALL
           CALL "CSRD-SCRUB-HDL" USING WS-RC LS-PRM-HDL END-CALL
           CALL "CSRD-FILL-ERR" USING WS-RC WS-OP LS-ERR END-CALL
           GOBACK.
       END PROGRAM CSRD-SQL-PRM-FREE.

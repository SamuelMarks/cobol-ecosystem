      * @file quickstart_json_and_enum.cbl
      * @module cobol_serde_examples
      * @brief Runnable quickstart demonstrating JSON DOM, RFC 9535
      * JSONPath,
      * RFC 6902 JSON Patch, Draft 2020-12 JSON Schema validation, and
      * Copybook
      * level-88 Enum <-> wire string serialization/deserialization.

      * @subprogram EX-QUICKSTART Run JSON DOM, Query, Patch, Schema &
      * Enum demo.
      * @return Prints EX-QUICKSTART OK and returns 0.
      * @errors Sets RETURN-CODE to 1 and returns on any CSRD-ERROR
      * failure.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. EX-QUICKSTART.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".

      * @record WS-SCHEMA-HDL Magic-tagged JSON value handle for Draft
      * 2020-12 schema.
       01 WS-SCHEMA-HDL.
      * @field WS-SH-TAG Handle magic tag.
           05 WS-SH-TAG PIC X(8) VALUE "CSRDVL01".
      * @field WS-SH-SLOT Legacy slot index.
           05 WS-SH-SLOT                        PIC 9(9) COMP-5 VALUE 0.
      * @field WS-SH-GEN Generation counter.
           05 WS-SH-GEN                         PIC 9(9) COMP-5 VALUE 0.
      * @field WS-SH-PTR C opaque pointer.
           05 WS-SH-PTR USAGE POINTER VALUE NULL.

      * @record WS-PATCH-HDL Magic-tagged JSON value handle for RFC 6902
      * patch array.
       01 WS-PATCH-HDL.
      * @field WS-PH-TAG Handle magic tag.
           05 WS-PH-TAG PIC X(8) VALUE "CSRDVL01".
      * @field WS-PH-SLOT Legacy slot index.
           05 WS-PH-SLOT                        PIC 9(9) COMP-5 VALUE 0.
      * @field WS-PH-GEN Generation counter.
           05 WS-PH-GEN                         PIC 9(9) COMP-5 VALUE 0.
      * @field WS-PH-PTR C opaque pointer.
           05 WS-PH-PTR USAGE POINTER VALUE NULL.

      * @record WS-PATCHED-HDL Magic-tagged JSON value handle for
      * patched document.
       01 WS-PATCHED-HDL.
      * @field WS-PD-TAG Handle magic tag.
           05 WS-PD-TAG PIC X(8) VALUE "CSRDVL01".
      * @field WS-PD-SLOT Legacy slot index.
           05 WS-PD-SLOT                        PIC 9(9) COMP-5 VALUE 0.
      * @field WS-PD-GEN Generation counter.
           05 WS-PD-GEN                         PIC 9(9) COMP-5 VALUE 0.
      * @field WS-PD-PTR C opaque pointer.
           05 WS-PD-PTR USAGE POINTER VALUE NULL.

      * @record WS-SUB-HDL Magic-tagged JSON value handle for queried
      * child node.
       01 WS-SUB-HDL.
      * @field WS-SB-TAG Handle magic tag.
           05 WS-SB-TAG PIC X(8) VALUE "CSRDVL01".
      * @field WS-SB-SLOT Legacy slot index.
           05 WS-SB-SLOT                        PIC 9(9) COMP-5 VALUE 0.
      * @field WS-SB-GEN Generation counter.
           05 WS-SB-GEN                         PIC 9(9) COMP-5 VALUE 0.
      * @field WS-SB-PTR C opaque pointer.
           05 WS-SB-PTR USAGE POINTER VALUE NULL.

      * @record WS-JSON Input JSON order payload (47 bytes).
       01 WS-JSON.
      * @field WS-JSON-A First slice of JSON order document.
           05 WS-JSON-A                         PIC X(27) VALUE
           "{""id"":101,""ccy"":""USD"",""st"":".
      * @field WS-JSON-B Second slice of JSON order document.
           05 WS-JSON-B                         PIC X(20) VALUE
           """pending""}          ".

      * @record WS-SCHEMA Draft 2020-12 JSON Schema text (58 bytes).
       01 WS-SCHEMA.
      * @field WS-SCH-A First slice of JSON Schema.
           05 WS-SCH-A                          PIC X(28) VALUE
           "{""type"":""object"",""required"":".
      * @field WS-SCH-B Second slice of JSON Schema.
           05 WS-SCH-B                          PIC X(30) VALUE
           "[""id"",""ccy"",""st""]}            ".

      * @record WS-PATCH RFC 6902 JSON Patch array text (49 bytes).
       01 WS-PATCH.
      * @field WS-PAT-A First slice of RFC 6902 JSON Patch.
           05 WS-PAT-A                          PIC X(29) VALUE
           "[{""op"":""replace"",""path"":""/st""".
      * @field WS-PAT-B Second slice of RFC 6902 JSON Patch.
           05 WS-PAT-B                          PIC X(24) VALUE
           ",""value"":""shipped""}]    ".

      * @record WS-CPY Copybook containing level-88 enum conditions (78
      * bytes).
       01 WS-CPY.
      * @field WS-CPY-A Field declaration slice.
           05 WS-CPY-A                          PIC X(30) VALUE
           "01 ORD. 05 ORD-ST PIC X(1).   ".
      * @field WS-CPY-B First level-88 condition slice.
           05 WS-CPY-B                          PIC X(24) VALUE
           "88 PENDING VALUE 'P'.   ".
      * @field WS-CPY-C Second level-88 condition slice.
           05 WS-CPY-C                          PIC X(24) VALUE
           "88 SHIPPED VALUE 'S'.   ".

      * @record WS-KEY-ST Object member key "st".
       01 WS-KEY-ST                            PIC X(2) VALUE "st".
      * @record WS-JPATH RFC 9535 JSONPath selector "$.ccy".
       01 WS-JPATH                             PIC X(5) VALUE "$.ccy".
      * @record WS-JPTR RFC 6901 JSON Pointer "/st".
       01 WS-JPTR                              PIC X(3) VALUE "/st".
      * @record WS-FNAME Copybook enum field name "ORD-ST".
       01 WS-FNAME                             PIC X(6) VALUE "ORD-ST".
      * @record WS-ORD-ST Raw 1-byte COBOL status wire field.
       01 WS-ORD-ST                            PIC X(1) VALUE SPACES.
      * @record WS-OUT Shared text output buffer.
       01 WS-OUT                               PIC X(256) VALUE SPACES.
      * @record WS-CAP-256 Capacity of WS-OUT (256).
       01 WS-CAP-256 PIC 9(9) COMP-5 VALUE 256.
      * @record WS-OLEN Active output byte length.
       01 WS-OLEN                              PIC 9(9) COMP-5 VALUE 0.
      * @record WS-LEN-78 Byte length 78.
       01 WS-LEN-78                            PIC 9(9) COMP-5 VALUE 78.
      * @record WS-LEN-58 Byte length 58.
       01 WS-LEN-58                            PIC 9(9) COMP-5 VALUE 58.
      * @record WS-LEN-53 Byte length 53.
       01 WS-LEN-53                            PIC 9(9) COMP-5 VALUE 53.
      * @record WS-LEN-47 Byte length 47.
       01 WS-LEN-47                            PIC 9(9) COMP-5 VALUE 47.
      * @record WS-LEN-7 Byte length 7.
       01 WS-LEN-7                             PIC 9(9) COMP-5 VALUE 7.
      * @record WS-LEN-6 Byte length 6.
       01 WS-LEN-6                             PIC 9(9) COMP-5 VALUE 6.
      * @record WS-LEN-5 Byte length 5.
       01 WS-LEN-5                             PIC 9(9) COMP-5 VALUE 5.
      * @record WS-LEN-3 Byte length 3.
       01 WS-LEN-3                             PIC 9(9) COMP-5 VALUE 3.
      * @record WS-LEN-2 Byte length 2.
       01 WS-LEN-2                             PIC 9(9) COMP-5 VALUE 2.
      * @record WS-LEN-1 Byte length 1.
       01 WS-LEN-1                             PIC 9(9) COMP-5 VALUE 1.
      * @record WS-TRIM-ON Trim trailing spaces flag (1).
       01 WS-TRIM-ON                           PIC S9(9) COMP-5 VALUE 1.
      * @record WS-FMT-FREE Free-format Copybook selector (2).
       01 WS-FMT-FREE                          PIC S9(9) COMP-5 VALUE 2.
      * @record WS-CASE-SNAKE snake_case wire naming style (3).
       01 WS-CASE-SNAKE                        PIC S9(9) COMP-5 VALUE 3.

       PROCEDURE DIVISION.
      * @paragraph MAIN-QUICKSTART Execute JSON DOM, Query, Patch,
      * Schema & Enum flow.
       MAIN-QUICKSTART.
           CALL "CSRD-JSON-PARSE"
           USING WS-JSON WS-LEN-47 WS-TRIM-ON CSRD-VAL-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-QUICKSTART
           END-IF

           CALL "CSRD-VAL-AS-OBJ"
           USING CSRD-VAL-HDL CSRD-OBJ-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-QUICKSTART
           END-IF

           CALL "CSRD-OBJ-GET-STR"
           USING CSRD-OBJ-HDL WS-KEY-ST WS-LEN-2 WS-OUT WS-CAP-256
           WS-OLEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT (1:7) NOT = "pending"
           GO TO FAIL-QUICKSTART
           END-IF

           CALL "CSRD-JSON-PARSE"
           USING WS-SCHEMA WS-LEN-58 WS-TRIM-ON WS-SCHEMA-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-QUICKSTART
           END-IF

           CALL "CSRD-SCHEMA-VAL"
           USING WS-SCHEMA-HDL CSRD-VAL-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-QUICKSTART
           END-IF

           CALL "CSRD-PATH-GET"
           USING CSRD-VAL-HDL WS-JPATH WS-LEN-5 WS-SUB-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-QUICKSTART
           END-IF

           CALL "CSRD-VAL-GET-STR"
           USING WS-SUB-HDL WS-OUT WS-CAP-256 WS-OLEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT (1:3) NOT = "USD"
           GO TO FAIL-QUICKSTART
           END-IF

           CALL "CSRD-VAL-FREE" USING WS-SUB-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-QUICKSTART
           END-IF

           CALL "CSRD-JSON-PARSE"
           USING WS-PATCH WS-LEN-53 WS-TRIM-ON WS-PATCH-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-QUICKSTART
           END-IF

           CALL "CSRD-APPLY-PATCH"
           USING CSRD-VAL-HDL WS-PATCH-HDL WS-PATCHED-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-QUICKSTART
           END-IF

           CALL "CSRD-PTR-GET"
           USING WS-PATCHED-HDL WS-JPTR WS-LEN-3 WS-SUB-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-QUICKSTART
           END-IF

           CALL "CSRD-VAL-GET-STR"
           USING WS-SUB-HDL WS-OUT WS-CAP-256 WS-OLEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT (1:7) NOT = "shipped"
           GO TO FAIL-QUICKSTART
           END-IF

           CALL "CSRD-ENUM-FR-CPY"
           USING WS-CPY WS-LEN-78 WS-FNAME WS-LEN-6 WS-FMT-FREE
           WS-CASE-SNAKE CSRD-ENUM-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-QUICKSTART
           END-IF

           CALL "CSRD-ENUM-STR-FLD"
           USING CSRD-ENUM-HDL WS-OUT WS-LEN-7 CSRD-WIRE-OPTS
           WS-ORD-ST WS-LEN-1 CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-ORD-ST NOT = "S"
           GO TO FAIL-QUICKSTART
           END-IF

           CALL "CSRD-ENUM-VAL-FLD"
           USING CSRD-ENUM-HDL WS-ORD-ST WS-LEN-1 CSRD-WIRE-OPTS
               CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-QUICKSTART
           END-IF

           MOVE SPACES TO WS-OUT
           CALL "CSRD-ENUM-FLD-STR"
           USING CSRD-ENUM-HDL WS-ORD-ST WS-LEN-1 CSRD-WIRE-OPTS
           WS-OUT WS-CAP-256 WS-OLEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT (1:7) NOT = "shipped"
           GO TO FAIL-QUICKSTART
           END-IF

           CALL "CSRD-ENUM-FREE" USING CSRD-ENUM-HDL CSRD-ERROR END-CALL
           CALL "CSRD-VAL-FREE" USING WS-SUB-HDL CSRD-ERROR END-CALL
           CALL "CSRD-VAL-FREE" USING WS-PATCHED-HDL CSRD-ERROR END-CALL
           CALL "CSRD-VAL-FREE" USING WS-PATCH-HDL CSRD-ERROR END-CALL
           CALL "CSRD-VAL-FREE" USING WS-SCHEMA-HDL CSRD-ERROR END-CALL
           CALL "CSRD-OBJ-FREE" USING CSRD-OBJ-HDL CSRD-ERROR END-CALL
           CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL

           DISPLAY "EX-QUICKSTART OK" END-DISPLAY
           GOBACK.

      * @paragraph FAIL-QUICKSTART Report error diagnostic and return
      * status 1.
       FAIL-QUICKSTART.
           DISPLAY "EX-QUICKSTART FAIL OP=" CSRD-ERR-OP
           " CODE=" CSRD-ERR-CODE END-DISPLAY
           MOVE 1 TO RETURN-CODE
           GOBACK.
       END PROGRAM EX-QUICKSTART.

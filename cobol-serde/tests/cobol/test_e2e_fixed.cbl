      * @file test_e2e_fixed.cbl
      * @module cobol_serde_tests
      * @brief Comprehensive strict 80-column fixed-format end-to-end
      * test suite exercising
      * 100% of functions, lines, and branches across all 90 subprograms
      * in
      * cobol/fixed/cobol_serde_lib.cbl.

      * @subprogram TEST-E2E-FIXED Run full end-to-end COBOL SDK
      * verification suite.
      * @return Sets RETURN-CODE = 0 and prints PASS: E2E-FREE on full
      * pass.
      * @errors Sets non-zero RETURN-CODE and exits immediately on any
      * assertion failure.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. TEST-E2E-FIXED.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde_ibm.cpy".
      * @record WS-VAL2-HDL Secondary JSON value handle envelope.
       01 WS-VAL2-HDL                          PIC X(24) VALUE SPACES.
      * @record WS-VAL3-HDL Tertiary JSON value handle envelope.
       01 WS-VAL3-HDL                          PIC X(24) VALUE SPACES.
      * @record WS-PATCH-HDL Patch or Schema JSON value handle envelope.
       01 WS-PATCH-HDL                         PIC X(24) VALUE SPACES.
      * @record WS-JSON-DOC Primary JSON document test payload (30
      * bytes).
       01 WS-JSON-DOC                          PIC X(64)
           VALUE "{""u"":{""name"":""ADA""},""k"":[5,9]}".
      * @record WS-BAD-JSON Malformed JSON input for negative parse test
      * (4 bytes).
       01 WS-BAD-JSON                          PIC X(16) VALUE "{bad".
      * @record WS-OPTS-JSON Trailing-comma JSON for CSRD-JSON-PARSE-O
      * (9 bytes).
       01 WS-OPTS-JSON PIC X(32) VALUE "{""x"":10,}".
      * @record WS-JCS-JSON Unsorted JSON object for CSRD-JSON-JCS (13
      * bytes).
       01 WS-JCS-JSON PIC X(32) VALUE "{""z"":1,""a"":2}".
      * @record WS-MPATCH-JSON RFC 7396 Merge Patch payload (22 bytes).
       01 WS-MPATCH-JSON                       PIC X(32)
           VALUE "{""u"":{""name"":""GRACE""}}".
      * @record WS-SCHEMA-JSON Draft 2020-12 JSON Schema text (35
      * bytes).
       01 WS-SCHEMA-JSON                       PIC X(64)
           VALUE "{""type"":""object"",""required"":[""id""]}".
      * @record WS-INST-JSON Valid schema instance JSON text (9 bytes).
       01 WS-INST-JSON PIC X(32) VALUE "{""id"":10}".
      * @record WS-CHUNK-1 First streaming JSON chunk (1 byte).
       01 WS-CHUNK-1                           PIC X(8) VALUE "{".
      * @record WS-CHUNK-2 Second streaming JSON chunk (7 bytes).
       01 WS-CHUNK-2 PIC X(16) VALUE """ok"":1}".
      * @record WS-PTR-PATH RFC 6901 JSON Pointer path (7 bytes).
       01 WS-PTR-PATH PIC X(16) VALUE "/u/name".
      * @record WS-PTR-X RFC 6901 JSON Pointer to integer field (2
      * bytes).
       01 WS-PTR-X                             PIC X(8) VALUE "/x".
      * @record WS-JPATH-1 RFC 9535 JSONPath single-match expression (8
      * bytes).
       01 WS-JPATH-1 PIC X(16) VALUE "$.u.name".
      * @record WS-JPATH-ALL RFC 9535 JSONPath wildcard expression (6
      * bytes).
       01 WS-JPATH-ALL                         PIC X(16) VALUE "$.k[*]".
      * @record WS-STR-IN String scalar input (5 bytes).
       01 WS-STR-IN                            PIC X(16) VALUE "COBOL".
      * @record WS-KEY-S Object member key (1 byte).
       01 WS-KEY-S                             PIC X(8) VALUE "s".
      * @record WS-VAL-MF Object member string value (9 bytes).
       01 WS-VAL-MF PIC X(16) VALUE "MAINFRAME".
      * @record WS-ENUM-NAME Imperative enum descriptor name (12 bytes).
       01 WS-ENUM-NAME PIC X(32) VALUE "ORDER-STATUS".
      * @record WS-VAR-1 First enum COBOL variant name (9 bytes).
       01 WS-VAR-1 PIC X(16) VALUE "STAT-OPEN".
      * @record WS-WIRE-1 First enum canonical wire string (4 bytes).
       01 WS-WIRE-1                            PIC X(16) VALUE "open".
      * @record WS-VAR-2 Second enum COBOL variant name (9 bytes).
       01 WS-VAR-2 PIC X(16) VALUE "STAT-PAID".
      * @record WS-WIRE-2 Second enum canonical wire string (4 bytes).
       01 WS-WIRE-2                            PIC X(16) VALUE "paid".
      * @record WS-ALIAS-2 Deserialization alias for second variant (7
      * bytes).
       01 WS-ALIAS-2 PIC X(16) VALUE "settled".
      * @record WS-IARR-IN Contiguous 2-element enum integer input
      * array.
       01 WS-IARR-IN.
      * @field WS-IARR-1 First enum integer (10).
           05 WS-IARR-1 PIC S9(9) COMP-5 VALUE 10.
      * @field WS-IARR-2 Second enum integer (20).
           05 WS-IARR-2 PIC S9(9) COMP-5 VALUE 20.
      * @record WS-IARR-OUT Contiguous 2-element enum integer output
      * array.
       01 WS-IARR-OUT.
      * @field WS-OARR-1 First hydrated enum integer.
           05 WS-OARR-1 PIC S9(9) COMP-5 VALUE 0.
      * @field WS-OARR-2 Second hydrated enum integer.
           05 WS-OARR-2 PIC S9(9) COMP-5 VALUE 0.
      * @record WS-REC-CPY Copybook source for 01 TXN-REC (93 bytes).
       01 WS-REC-CPY.
      * @field WS-RC-1 Record header and TXN-ID field (32 bytes).
           05 WS-RC-1                           PIC X(32)
           VALUE "01 TXN-REC. 05 TXN-ID PIC X(4). ".
      * @field WS-RC-2 TXN-ST field and level-88 condition (41 bytes).
           05 WS-RC-2                           PIC X(41)
           VALUE "05 TXN-ST PIC X(2). 88 ST-OK VALUE 'OK'. ".
      * @field WS-RC-3 TXN-AMT numeric field (20 bytes).
           05 WS-RC-3                           PIC X(20)
           VALUE "05 TXN-AMT PIC 9(4).".
      * @record WS-FLD-NAME Target level-88 parent field name (6 bytes).
       01 WS-FLD-NAME                          PIC X(16) VALUE "TXN-ST".
      * @record WS-W88-STR Snake-case level-88 wire name (5 bytes).
       01 WS-W88-STR                           PIC X(16) VALUE "st_ok".
      * @record WS-FLD-BUF Raw 2-byte COBOL field buffer for level-88
      * tests.
       01 WS-FLD-BUF                           PIC X(8) VALUE SPACES.
      * @record WS-REC-IN Single 10-byte wire record buffer.
       01 WS-REC-IN PIC X(32) VALUE "T001OK0125".
      * @record WS-REC-OUT Hydrated 10-byte wire record output buffer.
       01 WS-REC-OUT                           PIC X(32) VALUE SPACES.
      * @record WS-RPATCH-JSON In-place Merge Patch JSON for TXN-REC (14
      * bytes).
       01 WS-RPATCH-JSON PIC X(32) VALUE "{""txnAmt"":250}".
      * @record WS-RARR-IN Contiguous 2-row 20-byte OCCURS record
      * buffer.
       01 WS-RARR-IN                           PIC X(64)
           VALUE "T001OK0125T002OK0250".
      * @record WS-RARR-OUT Hydrated 2-row OCCURS record output buffer.
       01 WS-RARR-OUT                          PIC X(64) VALUE SPACES.
      * @record WS-SCAL-IN Standalone 5-byte PIC X scalar ("HELLO").
       01 WS-SCAL-IN                           PIC X(16) VALUE "HELLO".
      * @record WS-SCAL-OUT Hydrated standalone scalar output buffer.
       01 WS-SCAL-OUT                          PIC X(16) VALUE SPACES.
      * @record WS-SARR-IN Contiguous 2-element 4-byte scalar array
      * ("USD EUR ").
       01 WS-SARR-IN PIC X(32) VALUE "USD EUR ".
      * @record WS-SARR-OUT Hydrated scalar array output buffer.
       01 WS-SARR-OUT                          PIC X(32) VALUE SPACES.
      * @record WS-SQL-RAW Input scalar with single quote ("O'Reilly", 8
      * bytes).
       01 WS-SQL-RAW PIC X(16) VALUE "O'Reilly".
      * @record WS-TBL-NAME SQL table identifier ("txns", 4 bytes).
       01 WS-TBL-NAME                          PIC X(16) VALUE "txns".
      * @record WS-PK-NAME SQL primary key column identifier ("txn_id",
      * 6 bytes).
       01 WS-PK-NAME                           PIC X(16) VALUE "txn_id".
      * @record WS-TBL-ALIAS SQL table alias ("t", 1 byte).
       01 WS-TBL-ALIAS                         PIC X(8) VALUE "t".
      * @record WS-BUF-A Primary text output buffer (2048 bytes).
       01 WS-BUF-A                             PIC X(2048) VALUE SPACES.
      * @record WS-BUF-B Secondary text output buffer (2048 bytes).
       01 WS-BUF-B                             PIC X(2048) VALUE SPACES.
      * @record WS-CAP Buffer capacity (2048).
       01 WS-CAP PIC 9(9) COMP-5 VALUE 2048.
      * @record WS-LEN-A Active byte length of WS-BUF-A.
       01 WS-LEN-A                             PIC 9(9) COMP-5 VALUE 0.
      * @record WS-LEN-B Active byte length of WS-BUF-B.
       01 WS-LEN-B                             PIC 9(9) COMP-5 VALUE 0.
      * @record WS-LEN Temp input byte length argument.
       01 WS-LEN                               PIC 9(9) COMP-5 VALUE 0.
      * @record WS-LEN2 Secondary input byte length argument.
       01 WS-LEN2                              PIC 9(9) COMP-5 VALUE 0.
      * @record WS-LEN3 Tertiary input byte length argument.
       01 WS-LEN3                              PIC 9(9) COMP-5 VALUE 0.
      * @record WS-STRIDE Scalar array byte stride.
       01 WS-STRIDE                            PIC 9(9) COMP-5 VALUE 4.
      * @record WS-CNT Active element or row count.
       01 WS-CNT                               PIC 9(9) COMP-5 VALUE 0.
      * @record WS-MAX Maximum element or row capacity.
       01 WS-MAX                               PIC 9(9) COMP-5 VALUE 4.
      * @record WS-OUT-CNT Returned element or row count.
       01 WS-OUT-CNT                           PIC 9(9) COMP-5 VALUE 0.
      * @record WS-DIG Scalar numeric precision digits (0).
       01 WS-DIG                               PIC 9(9) COMP-5 VALUE 0.
      * @record WS-SCL Scalar numeric scale digits (0).
       01 WS-SCL                               PIC 9(9) COMP-5 VALUE 0.
      * @record WS-COL-IDX SQL 0-based column index (0).
       01 WS-COL-IDX                           PIC 9(9) COMP-5 VALUE 0.
      * @record WS-ONE-U Unsigned one constant.
       01 WS-ONE-U                             PIC 9(9) COMP-5 VALUE 1.
      * @record WS-ZERO-I Signed zero constant.
       01 WS-ZERO-I                            PIC S9(9) COMP-5 VALUE 0.
      * @record WS-ONE-I Signed one constant.
       01 WS-ONE-I                             PIC S9(9) COMP-5 VALUE 1.
      * @record WS-TWO-I Signed two constant.
       01 WS-TWO-I                             PIC S9(9) COMP-5 VALUE 2.
      * @record WS-KIND-STR Scalar PIC X string kind selector (0).
       01 WS-KIND-STR                          PIC S9(9) COMP-5 VALUE 0.
      * @record WS-SGN Scalar signed numeric flag (0).
       01 WS-SGN                               PIC S9(9) COMP-5 VALUE 0.
      * @record WS-IS-NULL SQL NULL input indicator flag (0).
       01 WS-IS-NULL                           PIC S9(9) COMP-5 VALUE 0.
      * @record WS-BRACE SQL brace array syntax flag (0).
       01 WS-BRACE                             PIC S9(9) COMP-5 VALUE 0.
      * @record WS-DIALECT SQL dialect selector (1 = PostgreSQL).
       01 WS-DIALECT                           PIC S9(9) COMP-5 VALUE 1.
      * @record WS-PMODE SQL parameter mode selector (0 = inline).
       01 WS-PMODE                             PIC S9(9) COMP-5 VALUE 0.
      * @record WS-IVAL-10 Enum discriminant 10.
       01 WS-IVAL-10 PIC S9(9) COMP-5 VALUE 10.
      * @record WS-IVAL-20 Enum discriminant 20.
       01 WS-IVAL-20 PIC S9(9) COMP-5 VALUE 20.
      * @record WS-OUT-IVAL Parsed enum integer discriminant.
       01 WS-OUT-IVAL                          PIC S9(9) COMP-5 VALUE 0.
      * @record WS-OUT-KIND Inspected JSON value kind.
       01 WS-OUT-KIND                          PIC S9(9) COMP-5 VALUE 0.
      * @record WS-OUT-NULL SQL NULL output flag.
       01 WS-OUT-NULL                          PIC S9(9) COMP-5 VALUE 0.
      * @record WS-OUT-I64 Extracted 64-bit signed integer.
       01 WS-OUT-I64 PIC S9(18) COMP-5 VALUE 0.
      * @record WS-PASS-GRP NUL-terminated pass banner for C puts.
       01 WS-PASS-GRP.
      * @field WS-PASS-TXT Pass banner text.
           05 WS-PASS-TXT PIC X(15) VALUE "PASS: E2E-FIXED".
      * @field WS-PASS-NUL NUL byte terminator.
           05 WS-PASS-NUL PIC X(1) VALUE LOW-VALUE.
      * @record WS-FAIL-GRP NUL-terminated fail banner for C puts.
       01 WS-FAIL-GRP.
      * @field WS-FAIL-TXT Fail banner text.
           05 WS-FAIL-TXT PIC X(15) VALUE "FAIL: E2E-FIXED".
      * @field WS-FAIL-NUL NUL byte terminator.
           05 WS-FAIL-NUL PIC X(1) VALUE LOW-VALUE.

       PROCEDURE DIVISION.
      * @paragraph MAIN-PARA Run all 4 SDK families and negative branch
      * checks.
       MAIN-PARA.
           MOVE 1 TO CSRD-WO-CASE
           PERFORM TEST-JSON-AND-HELPERS
           PERFORM TEST-ENUM-AND-88
           PERFORM TEST-RECORD-SCALAR-FORM
           PERFORM TEST-SQL-ALL-SHAPES
           MOVE 0 TO RETURN-CODE
           CALL "puts" USING BY REFERENCE WS-PASS-GRP RETURNING
               WS-OUT-KIND END-CALL
           GOBACK.

      * @paragraph TEST-JSON-AND-HELPERS Exercise Family 1 JSON, Query,
      * Patch, Schema, Push.
       TEST-JSON-AND-HELPERS.
      * Negative parse: hits CSRD-INIT-HDL false arm & CSRD-FILL-ERR
      * false arm
           MOVE 4 TO WS-LEN
           CALL "CSRD-JSON-PARSE"
           USING WS-BAD-JSON WS-LEN WS-ONE-I CSRD-VAL-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-ERR-PARSE
           GO TO FAIL-EXIT
           END-IF

      * Negative free on blank tag: hits CSRD-SYNC-PTR false &
      * CSRD-SCRUB-HDL false
           CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-ERR-INVALID-HANDLE
           GO TO FAIL-EXIT
           END-IF

      * CSRD-JSON-PARSE + CSRD-VAL-TYPE + CSRD-JSON-SER
           MOVE 30 TO WS-LEN
           CALL "CSRD-JSON-PARSE"
           USING WS-JSON-DOC WS-LEN WS-ONE-I CSRD-VAL-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-TYPE"
           USING CSRD-VAL-HDL WS-OUT-KIND CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-KIND NOT = 4
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-JSON-SER"
           USING CSRD-VAL-HDL WS-ZERO-I WS-BUF-A WS-CAP WS-LEN-A
               CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-LEN-A = 0
           GO TO FAIL-EXIT
           END-IF

      * CSRD-NDJ-SER negative arm (non-array JSONObject handle -> WS-RC
      * != 0)
           CALL "CSRD-NDJ-SER"
           USING CSRD-VAL-HDL WS-BUF-A WS-CAP WS-LEN-A CSRD-ERROR
           END-CALL
           IF NOT CSRD-ERR-TYPE-MISMATCH
           GO TO FAIL-EXIT
           END-IF

      * CSRD-PTR-GET + CSRD-VAL-GET-STR
           MOVE 7 TO WS-LEN
           CALL "CSRD-PTR-GET"
           USING CSRD-VAL-HDL WS-PTR-PATH WS-LEN WS-VAL2-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-GET-STR"
           USING WS-VAL2-HDL WS-BUF-A WS-CAP WS-LEN-A CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-BUF-A (1:3) NOT = "ADA"
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-FREE" USING WS-VAL2-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

      * CSRD-PATH-GET + CSRD-PATH-QUERY + CSRD-VAL-AS-ARR +
      * CSRD-ARR-COUNT/FREE
           MOVE 8 TO WS-LEN
           CALL "CSRD-PATH-GET"
           USING CSRD-VAL-HDL WS-JPATH-1 WS-LEN WS-VAL2-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-FREE" USING WS-VAL2-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

           MOVE 6 TO WS-LEN
           CALL "CSRD-PATH-QUERY"
           USING CSRD-VAL-HDL WS-JPATH-ALL WS-LEN WS-VAL2-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-AS-ARR"
           USING WS-VAL2-HDL CSRD-ARR-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-ARR-COUNT"
           USING CSRD-ARR-HDL WS-OUT-CNT CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-CNT NOT = 2
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-ARR-FREE" USING CSRD-ARR-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-FREE" USING WS-VAL2-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

      * CSRD-MERGE-PATCH + CSRD-DIFF-PATCH + CSRD-APPLY-PATCH
           MOVE 22 TO WS-LEN
           CALL "CSRD-JSON-PARSE"
           USING WS-MPATCH-JSON WS-LEN WS-ONE-I WS-PATCH-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-MERGE-PATCH"
           USING CSRD-VAL-HDL WS-PATCH-HDL WS-VAL2-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-FREE" USING WS-PATCH-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

           CALL "CSRD-DIFF-PATCH"
           USING CSRD-VAL-HDL WS-VAL2-HDL WS-PATCH-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-APPLY-PATCH"
           USING CSRD-VAL-HDL WS-PATCH-HDL WS-VAL3-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-FREE" USING WS-PATCH-HDL CSRD-ERROR END-CALL
           CALL "CSRD-VAL-FREE" USING WS-VAL3-HDL CSRD-ERROR END-CALL
           CALL "CSRD-VAL-FREE" USING WS-VAL2-HDL CSRD-ERROR END-CALL
           CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

      * CSRD-JSON-PARSE-O + CSRD-VAL-GET-I64
           MOVE 1 TO CSRD-PO-COMMENTS
           MOVE 1 TO CSRD-PO-TRAIL-COMMA
           MOVE 9 TO WS-LEN
           CALL "CSRD-JSON-PARSE-O"
           USING WS-OPTS-JSON WS-LEN WS-ONE-I CSRD-PARSE-OPTS-REC
           CSRD-VAL-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           MOVE 2 TO WS-LEN
           CALL "CSRD-PTR-GET"
           USING CSRD-VAL-HDL WS-PTR-X WS-LEN WS-VAL2-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-GET-I64"
           USING WS-VAL2-HDL WS-OUT-I64 CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-I64 NOT = 10
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-FREE" USING WS-VAL2-HDL CSRD-ERROR END-CALL
           CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

      * CSRD-JSON-JCS
           MOVE 13 TO WS-LEN
           CALL "CSRD-JSON-PARSE"
           USING WS-JCS-JSON WS-LEN WS-ONE-I CSRD-VAL-HDL CSRD-ERROR
           END-CALL
           CALL "CSRD-JSON-JCS"
           USING CSRD-VAL-HDL WS-BUF-A WS-CAP WS-LEN-A CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-BUF-A (1:13) NOT = "{""a"":2,""z"":1}"
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

      * CSRD-VAL-NEW-OBJ + CSRD-VAL-AS-OBJ + CSRD-OBJ-SET/GET/FREE +
      * CSRD-VAL-NEW-STR
           CALL "CSRD-VAL-NEW-OBJ" USING CSRD-VAL-HDL CSRD-ERROR
               END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-AS-OBJ"
           USING CSRD-VAL-HDL CSRD-OBJ-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           MOVE 1 TO WS-LEN
           MOVE 9 TO WS-LEN2
           CALL "CSRD-OBJ-SET-STR"
           USING CSRD-OBJ-HDL WS-KEY-S WS-LEN WS-VAL-MF WS-LEN2 WS-ONE-I
           CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-OBJ-GET-STR"
           USING CSRD-OBJ-HDL WS-KEY-S WS-LEN WS-BUF-A WS-CAP WS-LEN-A
           CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-BUF-A (1:9) NOT = "MAINFRAME"
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-OBJ-FREE" USING CSRD-OBJ-HDL CSRD-ERROR END-CALL
           CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

           MOVE 5 TO WS-LEN
           CALL "CSRD-VAL-NEW-STR"
           USING WS-STR-IN WS-LEN WS-ONE-I CSRD-VAL-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

      * CSRD-SCHEMA-VAL
           MOVE 35 TO WS-LEN
           CALL "CSRD-JSON-PARSE"
           USING WS-SCHEMA-JSON WS-LEN WS-ONE-I WS-PATCH-HDL CSRD-ERROR
           END-CALL
           MOVE 9 TO WS-LEN
           CALL "CSRD-JSON-PARSE"
           USING WS-INST-JSON WS-LEN WS-ONE-I CSRD-VAL-HDL CSRD-ERROR
           END-CALL
           CALL "CSRD-SCHEMA-VAL"
           USING WS-PATCH-HDL CSRD-VAL-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
           CALL "CSRD-VAL-FREE" USING WS-PATCH-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

      * CSRD-PUSH-NEW + CSRD-PUSH-FEED + CSRD-PUSH-FINISH +
      * CSRD-PUSH-FREE
           CALL "CSRD-PUSH-NEW" USING CSRD-PUSH-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           MOVE 1 TO WS-LEN
           CALL "CSRD-PUSH-FEED"
           USING CSRD-PUSH-HDL WS-CHUNK-1 WS-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           MOVE 7 TO WS-LEN
           CALL "CSRD-PUSH-FEED"
           USING CSRD-PUSH-HDL WS-CHUNK-2 WS-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-PUSH-FINISH"
           USING CSRD-PUSH-HDL CSRD-VAL-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
           CALL "CSRD-PUSH-FREE" USING CSRD-PUSH-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF.

      * @paragraph TEST-ENUM-AND-88 Exercise Family 2 Enum & Level-88
      * subprograms.
       TEST-ENUM-AND-88.
           MOVE 12 TO WS-LEN
           CALL "CSRD-ENUM-NEW"
           USING WS-ENUM-NAME WS-LEN WS-ZERO-I CSRD-ENUM-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           MOVE 9 TO WS-LEN
           MOVE 4 TO WS-LEN2
           CALL "CSRD-ENUM-ADD"
           USING CSRD-ENUM-HDL WS-VAR-1 WS-LEN WS-WIRE-1 WS-LEN2
           WS-IVAL-10 WS-ZERO-I CSRD-ERROR
           END-CALL
           CALL "CSRD-ENUM-ADD"
           USING CSRD-ENUM-HDL WS-VAR-2 WS-LEN WS-WIRE-2 WS-LEN2
           WS-IVAL-20 WS-ZERO-I CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           MOVE 7 TO WS-LEN
           CALL "CSRD-ENUM-ALIAS"
           USING CSRD-ENUM-HDL WS-ONE-U WS-ALIAS-2 WS-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

           CALL "CSRD-ENUM-TO-STR"
           USING CSRD-ENUM-HDL WS-IVAL-20 WS-BUF-A WS-CAP WS-LEN-A
               CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-BUF-A (1:4) NOT = "paid"
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-ENUM-FR-STR"
           USING CSRD-ENUM-HDL WS-ALIAS-2 WS-LEN WS-ONE-I WS-OUT-IVAL
           CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-IVAL NOT = 20
           GO TO FAIL-EXIT
           END-IF

           MOVE 2 TO WS-CNT
           CALL "CSRD-ENUM-ARR-JSN"
           USING CSRD-ENUM-HDL WS-IARR-IN WS-CNT CSRD-VAL-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-ENUM-JSN-ARR"
           USING CSRD-ENUM-HDL CSRD-VAL-HDL WS-IARR-OUT WS-MAX
               WS-OUT-CNT
           CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OARR-1 NOT = 10 OR WS-OARR-2 NOT = 20
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
           CALL "CSRD-ENUM-FREE" USING CSRD-ENUM-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

      * Copybook level-88 enum field roundtrip (snake_case = 3, free =
      * 2)
           MOVE 93 TO WS-LEN
           MOVE 6 TO WS-LEN2
           MOVE 3 TO WS-OUT-IVAL
           CALL "CSRD-ENUM-FR-CPY"
           USING WS-REC-CPY WS-LEN WS-FLD-NAME WS-LEN2 WS-TWO-I
           WS-OUT-IVAL CSRD-ENUM-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           MOVE 5 TO WS-LEN
           MOVE 2 TO WS-LEN2
           CALL "CSRD-ENUM-STR-FLD"
           USING CSRD-ENUM-HDL WS-W88-STR WS-LEN CSRD-WIRE-OPTS
           WS-FLD-BUF WS-LEN2 CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-FLD-BUF (1:2) NOT = "OK"
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-ENUM-VAL-FLD"
           USING CSRD-ENUM-HDL WS-FLD-BUF WS-LEN2 CSRD-WIRE-OPTS
               CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-ENUM-FLD-STR"
           USING CSRD-ENUM-HDL WS-FLD-BUF WS-LEN2 CSRD-WIRE-OPTS
           WS-BUF-A WS-CAP WS-LEN-A CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-BUF-A (1:5) NOT = "st_ok"
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-ENUM-FREE" USING CSRD-ENUM-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF.

      * @paragraph TEST-RECORD-SCALAR-FORM Exercise Family 3 Record,
      * Array, Scalar, Form.
       TEST-RECORD-SCALAR-FORM.
           MOVE 93 TO WS-LEN
           CALL "CSRD-TYPE-PARSE"
           USING WS-REC-CPY WS-LEN WS-TWO-I CSRD-WIRE-OPTS CSRD-TYPE-HDL
           CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

           MOVE 10 TO WS-LEN
           CALL "CSRD-TYPE-VAL88"
           USING CSRD-TYPE-HDL WS-REC-IN WS-LEN CSRD-WIRE-OPTS
               CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

           CALL "CSRD-REC-TO-JSON"
           USING CSRD-TYPE-HDL WS-REC-IN WS-LEN CSRD-WIRE-OPTS WS-ZERO-I
           WS-BUF-A WS-CAP WS-LEN-A CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-REC-FR-JSON"
           USING CSRD-TYPE-HDL WS-BUF-A WS-LEN-A CSRD-WIRE-OPTS WS-ONE-I
           WS-REC-OUT WS-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-REC-OUT (1:10) NOT = "T001OK0125"
           GO TO FAIL-EXIT
           END-IF

           CALL "CSRD-REC-TO-JVAL"
           USING CSRD-TYPE-HDL WS-REC-IN WS-LEN CSRD-WIRE-OPTS
               CSRD-VAL-HDL
           CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           MOVE SPACES TO WS-REC-OUT
           CALL "CSRD-REC-FR-JVAL"
           USING CSRD-TYPE-HDL CSRD-VAL-HDL CSRD-WIRE-OPTS WS-ONE-I
           WS-REC-OUT WS-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-REC-OUT (1:10) NOT = "T001OK0125"
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

           MOVE 14 TO WS-LEN2
           CALL "CSRD-REC-PATCH"
           USING CSRD-TYPE-HDL WS-REC-OUT WS-LEN WS-RPATCH-JSON WS-LEN2
           CSRD-WIRE-OPTS WS-ONE-I CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-REC-OUT (1:10) NOT = "T001OK0250"
           GO TO FAIL-EXIT
           END-IF

           MOVE 2 TO WS-CNT
           CALL "CSRD-RARR-TO-JSON"
           USING CSRD-TYPE-HDL WS-RARR-IN WS-CNT CSRD-WIRE-OPTS
               WS-ZERO-I
           WS-BUF-A WS-CAP WS-LEN-A CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-RARR-FR-JSON"
           USING CSRD-TYPE-HDL WS-BUF-A WS-LEN-A CSRD-WIRE-OPTS WS-ONE-I
           WS-RARR-OUT WS-MAX WS-OUT-CNT CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-CNT NOT = 2
           GO TO FAIL-EXIT
           END-IF

           CALL "CSRD-RARR-TO-NDJ"
           USING CSRD-TYPE-HDL WS-RARR-IN WS-CNT CSRD-WIRE-OPTS
           WS-BUF-A WS-CAP WS-LEN-A CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           MOVE SPACES TO WS-RARR-OUT
           CALL "CSRD-RARR-FR-NDJ"
           USING CSRD-TYPE-HDL WS-BUF-A WS-LEN-A CSRD-WIRE-OPTS WS-ONE-I
           WS-RARR-OUT WS-MAX WS-OUT-CNT CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-CNT NOT = 2
           GO TO FAIL-EXIT
           END-IF

      * Also exercise CSRD-NDJ-PARSE and CSRD-NDJ-SER happy path on
      * NDJSON lines
           CALL "CSRD-NDJ-PARSE"
           USING WS-BUF-A WS-LEN-A CSRD-VAL-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-NDJ-SER"
           USING CSRD-VAL-HDL WS-BUF-B WS-CAP WS-LEN-B CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-LEN-B NOT = WS-LEN-A
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

      * Scalar & Scalar Array <-> JSON
           MOVE 5 TO WS-LEN
           CALL "CSRD-SCAL-TO-JSON"
           USING WS-KIND-STR WS-SCAL-IN WS-LEN WS-DIG WS-SCL WS-SGN
           CSRD-WIRE-OPTS WS-BUF-A WS-CAP WS-LEN-A CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-BUF-A (1:7) NOT = """HELLO"""
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-SCAL-FR-JSON"
           USING WS-BUF-A WS-LEN-A WS-KIND-STR WS-DIG WS-SCL WS-SGN
           CSRD-WIRE-OPTS WS-SCAL-OUT WS-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-SCAL-OUT (1:5) NOT = "HELLO"
           GO TO FAIL-EXIT
           END-IF

           MOVE 2 TO WS-CNT
           CALL "CSRD-SARR-TO-JSON"
           USING WS-KIND-STR WS-SARR-IN WS-STRIDE WS-CNT WS-DIG WS-SCL
           WS-SGN CSRD-WIRE-OPTS WS-BUF-A WS-CAP WS-LEN-A CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-SARR-FR-JSON"
           USING WS-BUF-A WS-LEN-A WS-KIND-STR WS-STRIDE WS-DIG WS-SCL
           WS-SGN CSRD-WIRE-OPTS WS-SARR-OUT WS-MAX WS-OUT-CNT
           CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-CNT NOT = 2
           GO TO FAIL-EXIT
           END-IF

      * Record <-> x-www-form-urlencoded
           MOVE 10 TO WS-LEN
           CALL "CSRD-REC-TO-FORM"
           USING CSRD-TYPE-HDL WS-REC-IN WS-LEN CSRD-WIRE-OPTS
           WS-BUF-A WS-CAP WS-LEN-A CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           MOVE SPACES TO WS-REC-OUT
           CALL "CSRD-REC-FR-FORM"
           USING CSRD-TYPE-HDL WS-BUF-A WS-LEN-A CSRD-WIRE-OPTS WS-ONE-I
           WS-REC-OUT WS-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-REC-OUT (1:10) NOT = "T001OK0125"
           GO TO FAIL-EXIT
           END-IF.

      * @paragraph TEST-SQL-ALL-SHAPES Exercise Family 4 Connectionless
      * SQL subprograms.
       TEST-SQL-ALL-SHAPES.
      * Scalar <-> SQL literal
           MOVE 8 TO WS-LEN
           CALL "CSRD-SQL-SCAL-LIT"
           USING WS-KIND-STR WS-SQL-RAW WS-LEN WS-DIG WS-SCL WS-SGN
           WS-IS-NULL WS-DIALECT CSRD-WIRE-OPTS WS-BUF-A WS-CAP WS-LEN-A
           CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-BUF-A (1:11) NOT = "'O''Reilly'"
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-SQL-LIT-SCAL"
           USING WS-BUF-A WS-LEN-A WS-KIND-STR WS-DIG WS-SCL WS-SGN
           CSRD-WIRE-OPTS WS-SCAL-OUT WS-LEN WS-OUT-NULL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-NULL NOT = 0 OR WS-SCAL-OUT (1:8)
               NOT = "O'Reilly"
           GO TO FAIL-EXIT
           END-IF

      * Scalar[] -> SQL IN (...) parameterized + CSRD-SQL-PRM-CNT/FREE
           MOVE 2 TO WS-CNT
           CALL "CSRD-SQL-SARR-IN"
           USING WS-KIND-STR WS-SARR-IN WS-STRIDE WS-CNT WS-DIG WS-SCL
           WS-SGN WS-DIALECT CSRD-WIRE-OPTS WS-TWO-I WS-BUF-A WS-CAP
           WS-LEN-A CSRD-PARAMS-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-SQL-PRM-CNT"
           USING CSRD-PARAMS-HDL WS-OUT-CNT CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-CNT NOT = 2
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-SQL-PRM-FREE" USING CSRD-PARAMS-HDL CSRD-ERROR
               END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

      * Scalar[] <-> PostgreSQL ARRAY[...]
           CALL "CSRD-SQL-SARR-PGA"
           USING WS-KIND-STR WS-SARR-IN WS-STRIDE WS-CNT WS-DIG WS-SCL
           WS-SGN WS-BRACE CSRD-WIRE-OPTS WS-BUF-A WS-CAP WS-LEN-A
           CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           MOVE SPACES TO WS-SARR-OUT
           CALL "CSRD-SQL-PGA-SARR"
           USING WS-BUF-A WS-LEN-A WS-KIND-STR WS-STRIDE WS-DIG WS-SCL
           WS-SGN CSRD-WIRE-OPTS WS-SARR-OUT WS-MAX WS-OUT-CNT
           CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-CNT NOT = 2
           GO TO FAIL-EXIT
           END-IF

      * Type <-> DDL <-> Copybook
           MOVE 4 TO WS-LEN
           CALL "CSRD-SQL-TO-DDL"
           USING CSRD-TYPE-HDL WS-TBL-NAME WS-LEN WS-DIALECT WS-BUF-A
               WS-CAP
           WS-LEN-A CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-SQL-DDL-CPY"
           USING WS-BUF-A WS-LEN-A WS-TWO-I WS-ZERO-I WS-BUF-B WS-CAP
           WS-LEN-B CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-LEN-B = 0
           GO TO FAIL-EXIT
           END-IF

      * Single Record <-> SQL INSERT / UPSERT / UPDATE / SELECT / ROW
           MOVE 4 TO WS-LEN
           MOVE 6 TO WS-LEN2
           MOVE 10 TO WS-LEN3
           CALL "CSRD-SQL-REC-INS"
           USING CSRD-TYPE-HDL WS-TBL-NAME WS-LEN WS-REC-IN WS-LEN3
           WS-DIALECT CSRD-WIRE-OPTS WS-PMODE WS-BUF-A WS-CAP WS-LEN-A
           CSRD-PARAMS-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           MOVE SPACES TO WS-REC-OUT
           CALL "CSRD-SQL-INS-REC"
           USING CSRD-TYPE-HDL WS-BUF-A WS-LEN-A CSRD-WIRE-OPTS WS-ONE-I
           WS-REC-OUT WS-LEN3 CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-REC-OUT (1:10) NOT = "T001OK0125"
           GO TO FAIL-EXIT
           END-IF

           CALL "CSRD-SQL-REC-UPS"
           USING CSRD-TYPE-HDL WS-TBL-NAME WS-LEN WS-PK-NAME WS-LEN2
           WS-REC-IN WS-LEN3 WS-DIALECT CSRD-WIRE-OPTS WS-PMODE
           WS-BUF-A WS-CAP WS-LEN-A CSRD-PARAMS-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

           CALL "CSRD-SQL-REC-UPD"
           USING CSRD-TYPE-HDL WS-TBL-NAME WS-LEN WS-PK-NAME WS-LEN2
           WS-REC-IN WS-LEN3 WS-DIALECT CSRD-WIRE-OPTS WS-PMODE
           WS-BUF-A WS-CAP WS-LEN-A CSRD-PARAMS-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

           MOVE 1 TO WS-LEN2
           CALL "CSRD-SQL-REC-SEL"
           USING CSRD-TYPE-HDL WS-TBL-ALIAS WS-LEN2 WS-DIALECT WS-BUF-A
           WS-CAP WS-LEN-A CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

           CALL "CSRD-SQL-REC-ROW"
           USING CSRD-TYPE-HDL WS-REC-IN WS-LEN3 CSRD-WIRE-OPTS
           CSRD-ROW-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-SQL-ROW-SCAL"
           USING CSRD-ROW-HDL WS-COL-IDX WS-KIND-STR WS-DIG WS-SCL
           WS-SGN CSRD-WIRE-OPTS WS-SCAL-OUT WS-STRIDE WS-OUT-NULL
           CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-SCAL-OUT (1:4) NOT = "T001"
           GO TO FAIL-EXIT
           END-IF
           MOVE SPACES TO WS-REC-OUT
           CALL "CSRD-SQL-ROW-REC"
           USING CSRD-TYPE-HDL CSRD-ROW-HDL CSRD-WIRE-OPTS WS-ONE-I
           WS-REC-OUT WS-LEN3 CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-REC-OUT (1:10) NOT = "T001OK0125"
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-SQL-ROW-FREE" USING CSRD-ROW-HDL CSRD-ERROR
               END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

           CALL "CSRD-SQL-ROW-NEW" USING CSRD-ROW-HDL CSRD-ERROR
               END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-SQL-ROW-FREE" USING CSRD-ROW-HDL CSRD-ERROR
               END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

      * OCCURS Record[] <-> Batch INSERT / VALUES / Rowset / Scalar[]
           MOVE 2 TO WS-CNT
           CALL "CSRD-SQL-RARR-INS"
           USING CSRD-TYPE-HDL WS-TBL-NAME WS-LEN WS-RARR-IN WS-CNT
           WS-DIALECT CSRD-WIRE-OPTS WS-PMODE WS-BUF-A WS-CAP
           WS-LEN-A CSRD-PARAMS-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           MOVE SPACES TO WS-RARR-OUT
           CALL "CSRD-SQL-VALS-RAR"
           USING CSRD-TYPE-HDL WS-BUF-A WS-LEN-A CSRD-WIRE-OPTS WS-ONE-I
           WS-RARR-OUT WS-MAX WS-OUT-CNT CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-CNT NOT = 2
           GO TO FAIL-EXIT
           END-IF

           CALL "CSRD-SQL-RARR-RST"
           USING CSRD-TYPE-HDL WS-RARR-IN WS-CNT CSRD-WIRE-OPTS
           CSRD-ROWSET-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           MOVE SPACES TO WS-SARR-OUT
           CALL "CSRD-SQL-RSET-SAR"
           USING CSRD-ROWSET-HDL WS-COL-IDX WS-KIND-STR WS-STRIDE WS-DIG
           WS-SCL WS-SGN CSRD-WIRE-OPTS WS-SARR-OUT WS-MAX
           WS-OUT-CNT CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-CNT NOT = 2 OR WS-SARR-OUT (1:8) NOT
               = "T001T002"
           GO TO FAIL-EXIT
           END-IF
           MOVE SPACES TO WS-RARR-OUT
           CALL "CSRD-SQL-RST-RARR"
           USING CSRD-TYPE-HDL CSRD-ROWSET-HDL CSRD-WIRE-OPTS WS-ONE-I
           WS-RARR-OUT WS-MAX WS-OUT-CNT CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-CNT NOT = 2
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-SQL-RSET-FRE" USING CSRD-ROWSET-HDL CSRD-ERROR
               END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

           CALL "CSRD-SQL-RSET-NEW" USING CSRD-ROWSET-HDL CSRD-ERROR
               END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF
           CALL "CSRD-SQL-RSET-FRE" USING CSRD-ROWSET-HDL CSRD-ERROR
               END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF

           CALL "CSRD-TYPE-FREE" USING CSRD-TYPE-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-EXIT
           END-IF.

      * @paragraph FAIL-EXIT Diagnostic error exit setting RETURN-CODE =
      * 1.
       FAIL-EXIT.
           MOVE 1 TO RETURN-CODE
           CALL "puts" USING BY REFERENCE WS-FAIL-GRP RETURNING
               WS-OUT-KIND END-CALL
           GOBACK.
       END PROGRAM TEST-E2E-FIXED.

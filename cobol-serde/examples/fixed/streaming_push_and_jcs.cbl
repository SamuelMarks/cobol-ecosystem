      * @file streaming_push_and_jcs.cbl
      * @module cobol_serde_examples
      * @brief Runnable example demonstrating incremental non-blocking
      * chunked JSON
      * push parsing across token boundaries, intermediate nesting state
      * inspection,
      * and deterministic RFC 8785 JCS canonical serialization.

      * @subprogram EX-STREAM-JCS Run non-blocking push stream & RFC
      * 8785 JCS demo.
      * @return Prints EX-STREAM-JCS OK and returns 0.
      * @errors Sets RETURN-CODE to 1 and returns on any FFI or
      * CSRD-ERROR failure.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. EX-STREAM-JCS.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".

      * @record WS-SUB-HDL Magic-tagged JSON value handle for Pointer
      * lookup.
       01 WS-SUB-HDL.
      * @field WS-SUB-TAG Handle magic tag.
           05 WS-SUB-TAG PIC X(8) VALUE "CSRDVL01".
      * @field WS-SUB-SLOT Legacy slot index.
           05 WS-SUB-SLOT                       PIC 9(9) COMP-5 VALUE 0.
      * @field WS-SUB-GEN Generation counter.
           05 WS-SUB-GEN                        PIC 9(9) COMP-5 VALUE 0.
      * @field WS-SUB-PTR C opaque pointer.
           05 WS-SUB-PTR USAGE POINTER VALUE NULL.

      * @record WS-PUSH-PTR Opaque cobol_serde_push_t C pointer.
       01 WS-PUSH-PTR                          USAGE POINTER VALUE NULL.
      * @record WS-VAL-PTR Opaque cobol_serde_val_t C pointer from
      * push_finish.
       01 WS-VAL-PTR                           USAGE POINTER VALUE NULL.
      * @record WS-RC C89 FFI status code.
       01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
      * @record WS-DEPTH Current push parser nesting depth.
       01 WS-DEPTH                             PIC S9(9) COMP-5 VALUE 0.
      * @record WS-IN-STR Non-zero when push parser is inside a string
      * literal.
       01 WS-IN-STR                            PIC S9(9) COMP-5 VALUE 0.

      * @record WS-CHUNK-1 First 17-byte JSON network chunk (unsorted
      * keys).
       01 WS-CHUNK-1                           PIC X(17) VALUE
           "{""z"":10,""a"":{""d"":".
      * @record WS-CHUNK-2 Second 17-byte JSON chunk split mid-object.
       01 WS-CHUNK-2                           PIC X(17) VALUE
           "2,""b"":""stream-ok""".
      * @record WS-CHUNK-3 Final 11-byte JSON chunk closing root object.
       01 WS-CHUNK-3                           PIC X(11) VALUE
           "},""m"":true}".

      * @record WS-EXP-JCS Expected 45-byte RFC 8785 JCS sorted
      * canonical JSON.
       01 WS-EXP-JCS.
      * @field WS-JCS-1 First 23 bytes of expected JCS output.
           05 WS-JCS-1                          PIC X(23) VALUE
           "{""a"":{""b"":""stream-ok"",""".
      * @field WS-JCS-2 Remaining 22 bytes of expected JCS output.
           05 WS-JCS-2                          PIC X(22) VALUE
           "d"":2},""m"":true,""z"":10}".

      * @record WS-PTR RFC 6901 JSON Pointer "/a/b".
       01 WS-PTR                               PIC X(4) VALUE "/a/b".
      * @record WS-OUT Serialized output text buffer.
       01 WS-OUT                               PIC X(128) VALUE SPACES.
      * @record WS-CAP-128 Capacity of WS-OUT (128).
       01 WS-CAP-128 PIC 9(9) COMP-5 VALUE 128.
      * @record WS-OLEN Active output byte length.
       01 WS-OLEN                              PIC 9(9) COMP-5 VALUE 0.
      * @record WS-LEN-17 Byte length 17.
       01 WS-LEN-17                            PIC 9(9) COMP-5 VALUE 17.
      * @record WS-LEN-11 Byte length 11.
       01 WS-LEN-11                            PIC 9(9) COMP-5 VALUE 11.
      * @record WS-LEN-4 Byte length 4.
       01 WS-LEN-4                             PIC 9(9) COMP-5 VALUE 4.

       PROCEDURE DIVISION.
      * @paragraph MAIN-STREAM-JCS Feed 3 JSON chunks and emit RFC 8785
      * JCS text.
       MAIN-STREAM-JCS.
           CALL "cobol_serde_push_new"
           USING BY REFERENCE WS-PUSH-PTR
           RETURNING WS-RC
           END-CALL
           IF WS-RC NOT = 0
           GO TO FAIL-STREAM-JCS
           END-IF

           CALL "cobol_serde_push_feed"
           USING BY VALUE WS-PUSH-PTR
           BY REFERENCE WS-CHUNK-1
           BY VALUE WS-LEN-17
           RETURNING WS-RC
           END-CALL
           IF WS-RC NOT = 0
           GO TO FAIL-STREAM-JCS
           END-IF

           CALL "cobol_serde_push_state"
           USING BY VALUE WS-PUSH-PTR
           BY REFERENCE WS-DEPTH
           BY REFERENCE WS-IN-STR
           RETURNING WS-RC
           END-CALL
           IF WS-RC NOT = 0 OR WS-DEPTH NOT = 2 OR WS-IN-STR NOT = 0
           GO TO FAIL-STREAM-JCS
           END-IF

           CALL "cobol_serde_push_feed"
           USING BY VALUE WS-PUSH-PTR
           BY REFERENCE WS-CHUNK-2
           BY VALUE WS-LEN-17
           RETURNING WS-RC
           END-CALL
           IF WS-RC NOT = 0
           GO TO FAIL-STREAM-JCS
           END-IF

           CALL "cobol_serde_push_feed"
           USING BY VALUE WS-PUSH-PTR
           BY REFERENCE WS-CHUNK-3
           BY VALUE WS-LEN-11
           RETURNING WS-RC
           END-CALL
           IF WS-RC NOT = 0
           GO TO FAIL-STREAM-JCS
           END-IF

           CALL "cobol_serde_push_finish"
           USING BY VALUE WS-PUSH-PTR
           BY REFERENCE WS-VAL-PTR
           RETURNING WS-RC
           END-CALL
           IF WS-RC NOT = 0
           GO TO FAIL-STREAM-JCS
           END-IF
           MOVE WS-VAL-PTR TO CSRD-VAL-PTR

           CALL "CSRD-PTR-GET"
           USING CSRD-VAL-HDL WS-PTR WS-LEN-4 WS-SUB-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-STREAM-JCS
           END-IF

           CALL "CSRD-VAL-GET-STR"
           USING WS-SUB-HDL WS-OUT WS-CAP-128 WS-OLEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OLEN NOT = 9 OR WS-OUT (1:9) NOT =
               "stream-ok"
           GO TO FAIL-STREAM-JCS
           END-IF

           MOVE SPACES TO WS-OUT
           CALL "CSRD-JSON-JCS"
           USING CSRD-VAL-HDL WS-OUT WS-CAP-128 WS-OLEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OLEN NOT = 45 OR WS-OUT (1:45) NOT =
               WS-EXP-JCS
           GO TO FAIL-STREAM-JCS
           END-IF

           CALL "CSRD-VAL-FREE" USING WS-SUB-HDL CSRD-ERROR END-CALL
           CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
           CALL "cobol_serde_push_free"
           USING BY VALUE WS-PUSH-PTR
           RETURNING WS-RC
           END-CALL
           IF NOT CSRD-OK OR WS-RC NOT = 0
           GO TO FAIL-STREAM-JCS
           END-IF

           DISPLAY "EX-STREAM-JCS OK" END-DISPLAY
           GOBACK.

      * @paragraph FAIL-STREAM-JCS Report error diagnostic and return
      * status 1.
       FAIL-STREAM-JCS.
           DISPLAY "EX-STREAM-JCS FAIL RC=" WS-RC
           " CODE=" CSRD-ERR-CODE END-DISPLAY
           MOVE 1 TO RETURN-CODE
           GOBACK.
       END PROGRAM EX-STREAM-JCS.

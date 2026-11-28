      * @file record_and_array_json_form.cbl
      * @module cobol_serde_examples
      * @brief Runnable example demonstrating mainframe financial 01
      * record and
      * OCCURS array serde (COMP-3, Zoned Decimal, IBM037 EBCDIC,
      * DCLGEN) across
      * JSON, NDJSON, and application/x-www-form-urlencoded.

      * @subprogram EX-REC-FORM Run Record, Array, EBCDIC, JSON, NDJSON
      * & Form demo.
      * @return Prints EX-REC-FORM OK and returns 0.
      * @errors Sets RETURN-CODE to 1 and returns on any CSRD-ERROR
      * failure.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. EX-REC-FORM.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".

      * @record WS-DCL-CPY DCLGEN + financial 01 Copybook source (168
      * bytes).
       01 WS-DCL-CPY.
      * @field WS-CPY-1 EXEC SQL DECLARE header slice.
           05 WS-CPY-1                          PIC X(42) VALUE
           "EXEC SQL DECLARE LEDGER_TXN TABLE (       ".
      * @field WS-CPY-2 DCLGEN column list and END-EXEC slice.
           05 WS-CPY-2                          PIC X(42) VALUE
           "TXN_ID CHAR(6)) END-EXEC. 01 LEDGER-REC.  ".
      * @field WS-CPY-3 Alphanumeric ID and Zoned Decimal rate slice.
           05 WS-CPY-3                          PIC X(42) VALUE
           "05 TXN-ID PIC X(6). 05 TXN-RT PIC 9(2)V99.".
      * @field WS-CPY-4 COMP-3 amount and level-88 status slice.
           05 WS-CPY-4                          PIC X(42) VALUE
           " 05 AMT PIC S9(7)V99 COMP-3. 05 ST PIC X. ".

      * @record WS-TXN-IN Source 16-byte mainframe financial wire
      * record.
       01 WS-TXN-IN.
      * @field WS-IN-ID 6-byte transaction ID.
           05 WS-IN-ID                          PIC X(6) VALUE "TX0100".
      * @field WS-IN-RT 4-byte Zoned Decimal rate (05.25).
           05 WS-IN-RT                          PIC 9(2)V99 VALUE 05.25.
      * @field WS-IN-AMT 5-byte COMP-3 signed amount (+12345.67).
           05 WS-IN-AMT PIC S9(7)V99 COMP-3 VALUE +12345.67.
      * @field WS-IN-ST 1-byte status code.
           05 WS-IN-ST                          PIC X(1) VALUE "A".

      * @record WS-TXN-OUT Hydrated 16-byte wire record from JSON.
       01 WS-TXN-OUT PIC X(16) VALUE LOW-VALUES.
      * @record WS-TXN-FORM-OUT Hydrated 16-byte wire record from
      * Form-Urlencoded.
       01 WS-TXN-FORM-OUT PIC X(16) VALUE LOW-VALUES.

      * @record WS-TXN-TABLE Contiguous 2-row OCCURS financial line-item
      * table (32B).
       01 WS-TXN-TABLE.
      * @field WS-TXN-ROW Line-item OCCURS entry (16 bytes per row).
           05 WS-TXN-ROW                        OCCURS 2 TIMES.
      * @field WS-ROW-ID Row transaction ID.
           10 WS-ROW-ID                      PIC X(6).
      * @field WS-ROW-RT Row Zoned Decimal rate.
           10 WS-ROW-RT                      PIC 9(2)V99.
      * @field WS-ROW-AMT Row COMP-3 amount.
           10 WS-ROW-AMT                     PIC S9(7)V99 COMP-3.
      * @field WS-ROW-ST Row status code.
           10 WS-ROW-ST                      PIC X(1).

      * @record WS-TAB-JSON-OUT Hydrated 2-row table from JSON array.
       01 WS-TAB-JSON-OUT PIC X(32) VALUE LOW-VALUES.
      * @record WS-TAB-NDJ-OUT Hydrated 2-row table from NDJSON stream.
       01 WS-TAB-NDJ-OUT PIC X(32) VALUE LOW-VALUES.

      * @record WS-JSON-OK-LIT JSON string literal """OK""" (4 bytes).
       01 WS-JSON-OK-LIT                      PIC X(4) VALUE """OK""".
      * @record WS-LEN-4 Byte length 4.
       01 WS-LEN-4                            PIC 9(9) COMP-5 VALUE 4.
      * @record WS-EBCDIC-BUF Transcoded 2-byte IBM037 EBCDIC wire
      * buffer.
       01 WS-EBCDIC-BUF                       PIC X(2) VALUE SPACES.

      * @record WS-BUF Shared serialized text buffer.
       01 WS-BUF                              PIC X(512) VALUE SPACES.
      * @record WS-CAP-512 Byte capacity of WS-BUF (512).
       01 WS-CAP-512                          PIC 9(9) COMP-5 VALUE 512.
      * @record WS-OUT-LEN Active serialized byte length.
       01 WS-OUT-LEN                          PIC 9(9) COMP-5 VALUE 0.
      * @record WS-OUT-ROWS Hydrated row count for OCCURS array calls.
       01 WS-OUT-ROWS                         PIC 9(9) COMP-5 VALUE 0.
      * @record WS-LEN-168 Copybook byte length (168).
       01 WS-LEN-168                          PIC 9(9) COMP-5 VALUE 168.
      * @record WS-LEN-16 Single wire record byte length (16).
       01 WS-LEN-16                           PIC 9(9) COMP-5 VALUE 16.
      * @record WS-LEN-2 Byte/row count 2.
       01 WS-LEN-2                            PIC 9(9) COMP-5 VALUE 2.
      * @record WS-DIG-0 Zero precision digits constant.
       01 WS-DIG-0                            PIC 9(9) COMP-5 VALUE 0.
      * @record WS-SCL-0 Zero scale digits constant.
       01 WS-SCL-0                            PIC 9(9) COMP-5 VALUE 0.
      * @record WS-ZERO-I Signed zero constant (compact serialization
      * mode).
       01 WS-ZERO-I                           PIC S9(9) COMP-5 VALUE 0.
      * @record WS-SCAL-STR Alphanumeric scalar kind constant (0).
       01 WS-SCAL-STR                         PIC S9(9) COMP-5 VALUE 0.
      * @record WS-UNSIGNED Unsigned scalar flag constant (0).
       01 WS-UNSIGNED                         PIC S9(9) COMP-5 VALUE 0.
      * @record WS-ONE-I Signed one constant (validate level-88
      * enabled).
       01 WS-ONE-I                            PIC S9(9) COMP-5 VALUE 1.
      * @record WS-FMT-FREE Free-format Copybook selector (2).
       01 WS-FMT-FREE                         PIC S9(9) COMP-5 VALUE 2.

       PROCEDURE DIVISION.
      * @paragraph MAIN-REC-FORM Execute Record, OCCURS, NDJSON, Form &
      * EBCDIC demo.
       MAIN-REC-FORM.
           CALL "CSRD-TYPE-PARSE"
           USING WS-DCL-CPY WS-LEN-168 WS-FMT-FREE CSRD-WIRE-OPTS
           CSRD-TYPE-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-REC-FORM
           END-IF

           CALL "CSRD-TYPE-VAL88"
           USING CSRD-TYPE-HDL WS-TXN-IN WS-LEN-16 CSRD-WIRE-OPTS
               CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-REC-FORM
           END-IF

           CALL "CSRD-REC-TO-JSON"
           USING CSRD-TYPE-HDL WS-TXN-IN WS-LEN-16 CSRD-WIRE-OPTS
           WS-ZERO-I WS-BUF WS-CAP-512 WS-OUT-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-REC-FORM
           END-IF

           CALL "CSRD-REC-FR-JSON"
           USING CSRD-TYPE-HDL WS-BUF WS-OUT-LEN CSRD-WIRE-OPTS
           WS-ONE-I WS-TXN-OUT WS-LEN-16 CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-TXN-OUT NOT = WS-TXN-IN
           GO TO FAIL-REC-FORM
           END-IF

           CALL "CSRD-REC-TO-FORM"
           USING CSRD-TYPE-HDL WS-TXN-IN WS-LEN-16 CSRD-WIRE-OPTS
           WS-BUF WS-CAP-512 WS-OUT-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-REC-FORM
           END-IF

           CALL "CSRD-REC-FR-FORM"
           USING CSRD-TYPE-HDL WS-BUF WS-OUT-LEN CSRD-WIRE-OPTS
           WS-ONE-I WS-TXN-FORM-OUT WS-LEN-16 CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-TXN-FORM-OUT NOT = WS-TXN-IN
           GO TO FAIL-REC-FORM
           END-IF

           MOVE "TX0101" TO WS-ROW-ID (1)
           MOVE 03.75 TO WS-ROW-RT (1)
           MOVE +500.25 TO WS-ROW-AMT (1)
           MOVE "A" TO WS-ROW-ST (1)
           MOVE "TX0102" TO WS-ROW-ID (2)
           MOVE 07.50 TO WS-ROW-RT (2)
           MOVE -125.50 TO WS-ROW-AMT (2)
           MOVE "H" TO WS-ROW-ST (2)

           CALL "CSRD-RARR-TO-JSON"
           USING CSRD-TYPE-HDL WS-TXN-TABLE WS-LEN-2 CSRD-WIRE-OPTS
           WS-ZERO-I WS-BUF WS-CAP-512 WS-OUT-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-REC-FORM
           END-IF

           CALL "CSRD-RARR-FR-JSON"
           USING CSRD-TYPE-HDL WS-BUF WS-OUT-LEN CSRD-WIRE-OPTS
           WS-ONE-I WS-TAB-JSON-OUT WS-LEN-2 WS-OUT-ROWS CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-ROWS NOT = 2
           OR WS-TAB-JSON-OUT NOT = WS-TXN-TABLE
           GO TO FAIL-REC-FORM
           END-IF

           CALL "CSRD-RARR-TO-NDJ"
           USING CSRD-TYPE-HDL WS-TXN-TABLE WS-LEN-2 CSRD-WIRE-OPTS
           WS-BUF WS-CAP-512 WS-OUT-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-REC-FORM
           END-IF

           CALL "CSRD-RARR-FR-NDJ"
           USING CSRD-TYPE-HDL WS-BUF WS-OUT-LEN CSRD-WIRE-OPTS
           WS-ONE-I WS-TAB-NDJ-OUT WS-LEN-2 WS-OUT-ROWS CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-ROWS NOT = 2
           OR WS-TAB-NDJ-OUT NOT = WS-TXN-TABLE
           GO TO FAIL-REC-FORM
           END-IF

           SET CSRD-CP-IBM037 TO TRUE
           CALL "CSRD-SCAL-FR-JSON"
           USING WS-JSON-OK-LIT WS-LEN-4 WS-SCAL-STR WS-DIG-0 WS-SCL-0
           WS-UNSIGNED CSRD-WIRE-OPTS WS-EBCDIC-BUF WS-LEN-2 CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-EBCDIC-BUF = "OK"
           GO TO FAIL-REC-FORM
           END-IF

           CALL "CSRD-SCAL-TO-JSON"
           USING WS-SCAL-STR WS-EBCDIC-BUF WS-LEN-2 WS-DIG-0 WS-SCL-0
           WS-UNSIGNED CSRD-WIRE-OPTS WS-BUF WS-CAP-512
           WS-OUT-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-BUF (1:4) NOT = """OK"""
           GO TO FAIL-REC-FORM
           END-IF

           CALL "CSRD-TYPE-FREE" USING CSRD-TYPE-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-REC-FORM
           END-IF

           DISPLAY "EX-REC-FORM OK" END-DISPLAY
           GOBACK.

      * @paragraph FAIL-REC-FORM Report error diagnostic and return
      * status 1.
       FAIL-REC-FORM.
           DISPLAY "EX-REC-FORM FAIL OP=" CSRD-ERR-OP
           " CODE=" CSRD-ERR-CODE END-DISPLAY
           MOVE 1 TO RETURN-CODE
           GOBACK.
       END PROGRAM EX-REC-FORM.

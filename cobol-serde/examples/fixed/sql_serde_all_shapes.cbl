      * @file sql_serde_all_shapes.cbl
      * @module cobol_serde_examples
      * @brief Runnable example demonstrating connectionless SQL serde
      * across
      * PostgreSQL, IBM Db2, and SQLite for all 4 shapes: Scalar
      * literals, OCCURS
      * scalar arrays (IN & ARRAY[...]), single 01 records (DDL, INSERT,
      * UPSERT,
      * sql_row_t), and OCCURS record arrays (batch INSERT &
      * sql_rowset_t).

      * @subprogram EX-SQL-SERDE Run connectionless SQL 4-shape
      * multi-dialect demo.
      * @return Prints EX-SQL-SERDE OK and returns 0.
      * @errors Sets RETURN-CODE to 1 and returns on any CSRD-ERROR
      * failure.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. EX-SQL-SERDE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".

      * @record WS-ACCT-CPY Copybook for 8-byte account record (60
      * bytes).
       01 WS-ACCT-CPY.
      * @field WS-AC-1 First slice of account Copybook.
           05 WS-AC-1                           PIC X(30) VALUE
           "01 ACCT. 05 ACCT-ID PIC X(4). ".
      * @field WS-AC-2 Second slice of account Copybook.
           05 WS-AC-2                           PIC X(30) VALUE
           "05 BAL PIC S9(5)V99 COMP-3.   ".

      * @record WS-DEC-IN Signed COMP-3 scalar (-987.65, 5 bytes).
       01 WS-DEC-IN PIC S9(7)V99 COMP-3 VALUE -987.65.
      * @record WS-DEC-OUT Hydrated COMP-3 scalar from SQL literal.
       01 WS-DEC-OUT PIC S9(7)V99 COMP-3 VALUE 0.

      * @record WS-CCY-ARR 3-element OCCURS currency code scalar array
      * (12B).
       01 WS-CCY-ARR.
      * @field WS-CCY-ITEM Individual 4-byte currency code element.
           05 WS-CCY-ITEM                       PIC X(4) OCCURS 3 TIMES.
      * @record WS-CCY-OUT Hydrated 3-element currency code array from
      * SQL ARRAY.
       01 WS-CCY-OUT                           PIC X(12) VALUE SPACES.

      * @record WS-ACCT-IN Single 8-byte account wire record.
       01 WS-ACCT-IN.
      * @field WS-ACCT-ID 4-byte account key.
           05 WS-ACCT-ID                        PIC X(4) VALUE "A100".
      * @field WS-ACCT-BAL 4-byte COMP-3 balance (+450.75).
           05 WS-ACCT-BAL PIC S9(5)V99 COMP-3 VALUE +450.75.
      * @record WS-ACCT-OUT Hydrated 8-byte account wire record from
      * sql_row_t.
       01 WS-ACCT-OUT PIC X(8) VALUE LOW-VALUES.

      * @record WS-ACCT-BATCH 2-row OCCURS account record array (16
      * bytes).
       01 WS-ACCT-BATCH.
      * @field WS-BATCH-ROW Account row entry (8 bytes).
           05 WS-BATCH-ROW                      OCCURS 2 TIMES.
      * @field WS-B-ID Row account ID.
           10 WS-B-ID                        PIC X(4).
      * @field WS-B-BAL Row COMP-3 balance.
           10 WS-B-BAL                       PIC S9(5)V99 COMP-3.
      * @record WS-BATCH-OUT Hydrated 2-row account array from
      * sql_rowset_t.
       01 WS-BATCH-OUT PIC X(16) VALUE LOW-VALUES.

      * @record WS-TBL Target SQL table name "ACCOUNTS".
       01 WS-TBL PIC X(8) VALUE "ACCOUNTS".
      * @record WS-PK Primary key column name "acct_id".
       01 WS-PK                                PIC X(7) VALUE "acct_id".
      * @record WS-SQL-BUF Shared SQL output text buffer.
       01 WS-SQL-BUF                           PIC X(512) VALUE SPACES.
      * @record WS-CAP-512 Byte capacity of WS-SQL-BUF (512).
       01 WS-CAP-512 PIC 9(9) COMP-5 VALUE 512.
      * @record WS-SQL-LEN Emitted SQL text byte length.
       01 WS-SQL-LEN                           PIC 9(9) COMP-5 VALUE 0.
      * @record WS-OUT-CNT Returned element/row/param count.
       01 WS-OUT-CNT                           PIC 9(9) COMP-5 VALUE 0.
      * @record WS-IS-NULL SQL NULL indicator flag (0 = non-null).
       01 WS-IS-NULL                           PIC S9(9) COMP-5 VALUE 0.
      * @record WS-SCAL-STR Alphanumeric scalar kind (0).
       01 WS-SCAL-STR                          PIC S9(9) COMP-5 VALUE 0.
      * @record WS-SCAL-COMP3 Packed BCD COMP-3 scalar kind (7).
       01 WS-SCAL-COMP3                        PIC S9(9) COMP-5 VALUE 7.
      * @record WS-DIAL-SQLITE SQLite dialect selector (0).
       01 WS-DIAL-SQLITE                       PIC S9(9) COMP-5 VALUE 0.
      * @record WS-DIAL-PG PostgreSQL dialect selector (1).
       01 WS-DIAL-PG                           PIC S9(9) COMP-5 VALUE 1.
      * @record WS-DIAL-DB2 IBM Db2 dialect selector (3).
       01 WS-DIAL-DB2                          PIC S9(9) COMP-5 VALUE 3.
      * @record WS-PM-INLINE Inline escaped SQL literal mode (0).
       01 WS-PM-INLINE                         PIC S9(9) COMP-5 VALUE 0.
      * @record WS-PM-QMARK Positional ? parameter mode (1).
       01 WS-PM-QMARK                          PIC S9(9) COMP-5 VALUE 1.
      * @record WS-FMT-FREE Free-format Copybook selector (2).
       01 WS-FMT-FREE                          PIC S9(9) COMP-5 VALUE 2.
      * @record WS-ZERO-I Signed zero constant (non-null indicator).
       01 WS-ZERO-I                            PIC S9(9) COMP-5 VALUE 0.
      * @record WS-UNSIGNED Unsigned scalar flag constant (0).
       01 WS-UNSIGNED                          PIC S9(9) COMP-5 VALUE 0.
      * @record WS-BRACE-ARR SQL ARRAY[...] style selector (0).
       01 WS-BRACE-ARR                         PIC S9(9) COMP-5 VALUE 0.
      * @record WS-ONE-I Signed one constant.
       01 WS-ONE-I                             PIC S9(9) COMP-5 VALUE 1.
      * @record WS-DIG-0 Zero precision digits constant.
       01 WS-DIG-0                             PIC 9(9) COMP-5 VALUE 0.
      * @record WS-SCL-0 Zero scale digits constant.
       01 WS-SCL-0                             PIC 9(9) COMP-5 VALUE 0.
      * @record WS-LEN-60 Byte length 60.
       01 WS-LEN-60                            PIC 9(9) COMP-5 VALUE 60.
      * @record WS-LEN-9 Precision 9 digits.
       01 WS-LEN-9                             PIC 9(9) COMP-5 VALUE 9.
      * @record WS-TBL-LEN Table name byte length (8).
       01 WS-TBL-LEN                           PIC 9(9) COMP-5 VALUE 8.
      * @record WS-REC-LEN Account wire record byte length (8).
       01 WS-REC-LEN                           PIC 9(9) COMP-5 VALUE 8.
      * @record WS-LEN-7 Byte length 7.
       01 WS-LEN-7                             PIC 9(9) COMP-5 VALUE 7.
      * @record WS-LEN-5 Byte length 5.
       01 WS-LEN-5                             PIC 9(9) COMP-5 VALUE 5.
      * @record WS-LEN-4 Stride 4 bytes.
       01 WS-LEN-4                             PIC 9(9) COMP-5 VALUE 4.
      * @record WS-LEN-3 Element count 3.
       01 WS-LEN-3                             PIC 9(9) COMP-5 VALUE 3.
      * @record WS-LEN-2 Scale/row count 2.
       01 WS-LEN-2                             PIC 9(9) COMP-5 VALUE 2.

       PROCEDURE DIVISION.
      * @paragraph MAIN-SQL-SERDE Exercise all 4 SQL serde shapes across
      * 3 dialects.
       MAIN-SQL-SERDE.
           CALL "CSRD-SQL-SCAL-LIT"
           USING WS-SCAL-COMP3 WS-DEC-IN WS-LEN-5 WS-LEN-9 WS-LEN-2
           WS-ONE-I WS-ZERO-I WS-DIAL-DB2 CSRD-WIRE-OPTS
           WS-SQL-BUF WS-CAP-512 WS-SQL-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-SQL-BUF (1:7) NOT = "-987.65"
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-SQL-LIT-SCAL"
           USING WS-SQL-BUF WS-SQL-LEN WS-SCAL-COMP3 WS-LEN-9 WS-LEN-2
           WS-ONE-I CSRD-WIRE-OPTS WS-DEC-OUT WS-LEN-5
           WS-IS-NULL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-IS-NULL NOT = 0 OR WS-DEC-OUT NOT =
               WS-DEC-IN
           GO TO FAIL-SQL-SERDE
           END-IF

           MOVE "USD " TO WS-CCY-ITEM (1)
           MOVE "EUR " TO WS-CCY-ITEM (2)
           MOVE "JPY " TO WS-CCY-ITEM (3)

           CALL "CSRD-SQL-SARR-IN"
           USING WS-SCAL-STR WS-CCY-ARR WS-LEN-4 WS-LEN-3 WS-DIG-0
           WS-SCL-0 WS-UNSIGNED WS-DIAL-PG CSRD-WIRE-OPTS
           WS-PM-INLINE WS-SQL-BUF WS-CAP-512 WS-SQL-LEN
           CSRD-PARAMS-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-SQL-SARR-PGA"
           USING WS-SCAL-STR WS-CCY-ARR WS-LEN-4 WS-LEN-3 WS-DIG-0
           WS-SCL-0 WS-UNSIGNED WS-BRACE-ARR CSRD-WIRE-OPTS
           WS-SQL-BUF WS-CAP-512 WS-SQL-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-SQL-BUF (1:6) NOT = "ARRAY["
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-SQL-PGA-SARR"
           USING WS-SQL-BUF WS-SQL-LEN WS-SCAL-STR WS-LEN-4 WS-DIG-0
           WS-SCL-0 WS-UNSIGNED CSRD-WIRE-OPTS WS-CCY-OUT
           WS-LEN-3 WS-OUT-CNT CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-CNT NOT = 3 OR WS-CCY-OUT NOT =
               WS-CCY-ARR
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-TYPE-PARSE"
           USING WS-ACCT-CPY WS-LEN-60 WS-FMT-FREE CSRD-WIRE-OPTS
           CSRD-TYPE-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-SQL-TO-DDL"
           USING CSRD-TYPE-HDL WS-TBL WS-TBL-LEN WS-DIAL-PG
           WS-SQL-BUF WS-CAP-512 WS-SQL-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-SQL-BUF (1:12) NOT = "CREATE TABLE"
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-SQL-REC-INS"
           USING CSRD-TYPE-HDL WS-TBL WS-TBL-LEN WS-ACCT-IN WS-REC-LEN
           WS-DIAL-SQLITE CSRD-WIRE-OPTS WS-PM-QMARK
           WS-SQL-BUF WS-CAP-512 WS-SQL-LEN CSRD-PARAMS-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-SQL-PRM-CNT"
           USING CSRD-PARAMS-HDL WS-OUT-CNT CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-CNT NOT = 2
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-SQL-PRM-FREE" USING CSRD-PARAMS-HDL CSRD-ERROR
               END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-SQL-REC-UPS"
           USING CSRD-TYPE-HDL WS-TBL WS-TBL-LEN WS-PK WS-LEN-7
           WS-ACCT-IN WS-REC-LEN WS-DIAL-DB2 CSRD-WIRE-OPTS
           WS-PM-INLINE WS-SQL-BUF WS-CAP-512 WS-SQL-LEN
           CSRD-PARAMS-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-SQL-REC-UPS"
           USING CSRD-TYPE-HDL WS-TBL WS-TBL-LEN WS-PK WS-LEN-7
           WS-ACCT-IN WS-REC-LEN WS-DIAL-PG CSRD-WIRE-OPTS
           WS-PM-INLINE WS-SQL-BUF WS-CAP-512 WS-SQL-LEN
           CSRD-PARAMS-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-SQL-REC-ROW"
           USING CSRD-TYPE-HDL WS-ACCT-IN WS-REC-LEN CSRD-WIRE-OPTS
           CSRD-ROW-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-SQL-ROW-REC"
           USING CSRD-TYPE-HDL CSRD-ROW-HDL CSRD-WIRE-OPTS WS-ONE-I
           WS-ACCT-OUT WS-REC-LEN CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-ACCT-OUT NOT = WS-ACCT-IN
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-SQL-ROW-FREE" USING CSRD-ROW-HDL CSRD-ERROR
               END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-SQL-SERDE
           END-IF

           MOVE "A201" TO WS-B-ID (1)
           MOVE +100.50 TO WS-B-BAL (1)
           MOVE "A202" TO WS-B-ID (2)
           MOVE -250.25 TO WS-B-BAL (2)

           CALL "CSRD-SQL-RARR-INS"
           USING CSRD-TYPE-HDL WS-TBL WS-TBL-LEN WS-ACCT-BATCH WS-LEN-2
           WS-DIAL-PG CSRD-WIRE-OPTS WS-PM-INLINE
           WS-SQL-BUF WS-CAP-512 WS-SQL-LEN CSRD-PARAMS-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-SQL-BUF (1:6) NOT = "INSERT"
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-SQL-RARR-RST"
           USING CSRD-TYPE-HDL WS-ACCT-BATCH WS-LEN-2 CSRD-WIRE-OPTS
           CSRD-ROWSET-HDL CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-SQL-RST-RARR"
           USING CSRD-TYPE-HDL CSRD-ROWSET-HDL CSRD-WIRE-OPTS WS-ONE-I
           WS-BATCH-OUT WS-LEN-2 WS-OUT-CNT CSRD-ERROR
           END-CALL
           IF NOT CSRD-OK OR WS-OUT-CNT NOT = 2
           OR WS-BATCH-OUT NOT = WS-ACCT-BATCH
           GO TO FAIL-SQL-SERDE
           END-IF

           CALL "CSRD-SQL-RSET-FRE" USING CSRD-ROWSET-HDL CSRD-ERROR
               END-CALL
           CALL "CSRD-TYPE-FREE" USING CSRD-TYPE-HDL CSRD-ERROR END-CALL
           IF NOT CSRD-OK
           GO TO FAIL-SQL-SERDE
           END-IF

           DISPLAY "EX-SQL-SERDE OK" END-DISPLAY
           GOBACK.

      * @paragraph FAIL-SQL-SERDE Report error diagnostic and return
      * status 1.
       FAIL-SQL-SERDE.
           DISPLAY "EX-SQL-SERDE FAIL OP=" CSRD-ERR-OP
           " CODE=" CSRD-ERR-CODE END-DISPLAY
           MOVE 1 TO RETURN-CODE
           GOBACK.
       END PROGRAM EX-SQL-SERDE.

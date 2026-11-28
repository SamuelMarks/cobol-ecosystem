      * @file cobol_serde_test.cbl
      * @brief Auto-generated COBOL Copybook ABI layout test program.
      * @module TST-COBOL-SERDE
      * @details Verifies FUNCTION BYTE-LENGTH against C ABI layout
      * sizes.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. TST-COBOL-SERDE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
      * @record WS-ACTUAL-LEN Measured byte size of current record.
       01 WS-ACTUAL-LEN USAGE BINARY-LONG UNSIGNED VALUE 0.
      * @subprogram TST-COBOL-SERDE Run ABI byte-length assertions.
      * @return Returns 0 on exact match; non-zero exit on mismatch.
      * @errors Exits with status 1 if any record size mismatches C ABI.
       PROCEDURE DIVISION.
      * @paragraph MAIN-ENTRY Verify every emitted C struct and union
      * size.
       MAIN-ENTRY.
           MOVE CDD-FFI-ABI-READY TO WS-ACTUAL-LEN
           MOVE FUNCTION BYTE-LENGTH(COBOL-SERDE-PARSE-OPTS) TO
               WS-ACTUAL-LEN
           IF WS-ACTUAL-LEN NOT = 16
           STOP RUN RETURNING 1
           END-IF
           MOVE FUNCTION BYTE-LENGTH(COBOL-SERDE-DIAG) TO WS-ACTUAL-LEN
           IF WS-ACTUAL-LEN NOT = 24
           STOP RUN RETURNING 1
           END-IF
           MOVE FUNCTION BYTE-LENGTH(COBOL-SERDE-I128) TO WS-ACTUAL-LEN
           IF WS-ACTUAL-LEN NOT = 16
           STOP RUN RETURNING 1
           END-IF
           MOVE FUNCTION BYTE-LENGTH(COBOL-SERDE-DECIMAL) TO
               WS-ACTUAL-LEN
           IF WS-ACTUAL-LEN NOT = 44
           STOP RUN RETURNING 1
           END-IF
           MOVE FUNCTION BYTE-LENGTH(COBOL-SERDE-WIRE-OPTS) TO
               WS-ACTUAL-LEN
           IF WS-ACTUAL-LEN NOT = 16
           STOP RUN RETURNING 1
           END-IF
           MOVE FUNCTION BYTE-LENGTH(COBOL-SERDE-TYPE-INFO) TO
               WS-ACTUAL-LEN
           IF WS-ACTUAL-LEN NOT = 16
           STOP RUN RETURNING 1
           END-IF
           MOVE FUNCTION BYTE-LENGTH(COBOL-SERDE-COMMAREA) TO
               WS-ACTUAL-LEN
           IF WS-ACTUAL-LEN NOT = 1088
           STOP RUN RETURNING 1
           END-IF
           GOBACK.
       END PROGRAM TST-COBOL-SERDE.

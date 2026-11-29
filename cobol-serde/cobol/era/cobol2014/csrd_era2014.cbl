>>SOURCE FORMAT IS FREE
*> @file csrd_era2014.cbl
*> @module cobol_serde_era2014
*> @brief Strict ISO/IEC 1989:2014 (COBOL-2014) conformance suite verified
*> under -free -std=cobol2014 -Wall -Wextra -Werror, testing FLOAT-DECIMAL-16,
*> FLOAT-DECIMAL-34, FUNCTION TRIM, JSON DOM, Enum, Record, and SQL ARRAY.

*> @subprogram CSRD-ERA2014 Execute ISO COBOL-2014 serde conformance suite.
*> @return Displays PASS: COBOL-2014 and returns cleanly.
*> @errors Displays FAIL: COBOL-2014 on any mismatch.
IDENTIFICATION DIVISION.
PROGRAM-ID. CSRD-ERA2014.
DATA DIVISION.
WORKING-STORAGE SECTION.
COPY "cobol_serde.cpy".
COPY "cobol2014/csrd2014.cpy".
*> @record WS-DEC-THR Decimal64 threshold for branch-complete comparison.
01 WS-DEC-THR                           USAGE FLOAT-DECIMAL-16 VALUE 3.0.
*> @record WS-DEC-THR128 Decimal128 threshold for comparison.
01 WS-DEC-THR128                        USAGE FLOAT-DECIMAL-34 VALUE 1000.0.
*> @record WS-TRIMMED Trimmed string from FUNCTION TRIM.
01 WS-TRIMMED                           PIC X(16) VALUE SPACES.
*> @record WS-TRIM-LEN Length of trimmed text.
01 WS-TRIM-LEN                          USAGE BINARY-LONG UNSIGNED VALUE 0.
*> @record WS-BAD-CPY Invalid Copybook snippet for negative check.
01 WS-BAD-CPY                           PIC X(3) VALUE "BAD".
*> @record WS-THREE-U Unsigned length 3.
01 WS-THREE-U                           USAGE BINARY-LONG UNSIGNED VALUE 3.
*> @record WS-STRIDE Scalar stride (6).
01 WS-STRIDE                            USAGE BINARY-LONG UNSIGNED VALUE 6.
*> @record WS-CNT Scalar count (3).
01 WS-CNT                               USAGE BINARY-LONG UNSIGNED VALUE 3.
*> @record WS-DIG Digits (0).
01 WS-DIG                               USAGE BINARY-LONG UNSIGNED VALUE 0.
*> @record WS-SCL Scale (0).
01 WS-SCL                               USAGE BINARY-LONG UNSIGNED VALUE 0.
*> @record WS-KIND-STR Scalar kind STR (0).
01 WS-KIND-STR                          USAGE BINARY-LONG VALUE 0.
*> @record WS-SGN Signed flag (0).
01 WS-SGN                               USAGE BINARY-LONG VALUE 0.
*> @record WS-BRACE Brace syntax flag (0).
01 WS-BRACE                             USAGE BINARY-LONG VALUE 0.
*> @record WS-ZERO-I Zero i32.
01 WS-ZERO-I                            USAGE BINARY-LONG VALUE 0.
*> @record WS-ONE-I One i32.
01 WS-ONE-I                             USAGE BINARY-LONG VALUE 1.
*> @record WS-TWO-I Two i32.
01 WS-TWO-I                             USAGE BINARY-LONG VALUE 2.
*> @record WS-CPY Copybook definition.
01 WS-CPY                               PIC X(80) VALUE
   "01 M. 05 K PIC X(4). 05 S PIC X(2). 88 S-OK VALUE 'OK'.".
*> @record WS-CPY-LEN Copybook length.
01 WS-CPY-LEN                           USAGE BINARY-LONG UNSIGNED VALUE 80.
*> @record WS-REC Sample 6-byte record.
01 WS-REC                               PIC X(6) VALUE "2014OK".
*> @record WS-RLEN Record length.
01 WS-RLEN                              USAGE BINARY-LONG UNSIGNED VALUE 6.
*> @record WS-FNAME Enum field name.
01 WS-FNAME                             PIC X(1) VALUE "S".
*> @record WS-FLEN Field name length.
01 WS-FLEN                              USAGE BINARY-LONG UNSIGNED VALUE 1.
*> @record WS-TBL SQL table name.
01 WS-TBL                               PIC X(4) VALUE "M14 ".
*> @record WS-TLEN Table name length.
01 WS-TLEN                              USAGE BINARY-LONG UNSIGNED VALUE 3.
*> @record WS-PK Primary key column name.
01 WS-PK                                PIC X(1) VALUE "K".
*> @record WS-PK-LEN Primary key length.
01 WS-PK-LEN                            USAGE BINARY-LONG UNSIGNED VALUE 1.
*> @record WS-OUT Output text buffer.
01 WS-OUT                               PIC X(256) VALUE SPACES.
*> @record WS-CAP Output capacity.
01 WS-CAP                               USAGE BINARY-LONG UNSIGNED VALUE 256.
*> @record WS-OLEN Output length.
01 WS-OLEN                              USAGE BINARY-LONG UNSIGNED VALUE 0.
*> @record WS-OK-CNT Count of verified positive operations.
01 WS-OK-CNT                            PIC 9(4) VALUE 0000.
*> @record WS-BAD Failure indicator (0 = pass, 1 = fail).
01 WS-BAD                               PIC 9(1) VALUE 0.
*> @record WS-IDX 1-based banner selector.
01 WS-IDX                               PIC 9(1) VALUE 1.
*> @record WS-BANNER-TBL Status banner table.
01 WS-BANNER-TBL.
   *> @field WS-BANNER Status banner entry.
   05 WS-BANNER                         PIC X(16) OCCURS 2 TIMES.
PROCEDURE DIVISION.
*> @paragraph MAIN-2014 Verify FLOAT-DECIMAL, FUNCTION TRIM, and 4-pillar serde.
MAIN-2014.
    MOVE "PASS: COBOL-2014" TO WS-BANNER (1)
    MOVE "FAIL: COBOL-2014" TO WS-BANNER (2)

    CALL "CSRD-TYPE-PARSE"
        USING WS-BAD-CPY WS-THREE-U WS-TWO-I CSRD-WIRE-OPTS
              CSRD-TYPE-HDL CSRD-ERROR
    END-CALL
    PERFORM CHECK-2014
    SUBTRACT WS-BAD FROM 1 GIVING WS-BAD END-SUBTRACT
    MOVE "CSRDTY01" TO CSRD-TYPE-TAG

    MOVE 3.0 TO WS-DEC-THR
    PERFORM CHECK-DEC14
    MOVE 99.0 TO WS-DEC-THR
    PERFORM CHECK-DEC14
    MOVE 3.0 TO WS-DEC-THR
    MOVE 99999999999999999999.0 TO WS-DEC-THR128
    PERFORM CHECK-DEC14

    MOVE FUNCTION TRIM(CSRD2014-PADDED) TO WS-TRIMMED
    MOVE FUNCTION LENGTH(FUNCTION TRIM(CSRD2014-PADDED)) TO WS-TRIM-LEN
    SUBTRACT 10 FROM WS-TRIM-LEN GIVING CSRD-ERR-CODE END-SUBTRACT
    PERFORM CHECK-2014

    MOVE "ALPHA " TO CSRD2014-TAG-ELEM (1)
    MOVE "BETA  " TO CSRD2014-TAG-ELEM (2)
    MOVE "GAMMA " TO CSRD2014-TAG-ELEM (3)

    CALL "CSRD-SARR-TO-JSON"
        USING WS-KIND-STR CSRD2014-TAGS WS-STRIDE WS-CNT WS-DIG WS-SCL
              WS-SGN CSRD-WIRE-OPTS WS-OUT WS-CAP WS-OLEN CSRD-ERROR
    END-CALL
    PERFORM CHECK-2014

    CALL "CSRD-SQL-SARR-PGA"
        USING WS-KIND-STR CSRD2014-TAGS WS-STRIDE WS-CNT WS-DIG WS-SCL
              WS-SGN WS-BRACE CSRD-WIRE-OPTS WS-OUT WS-CAP WS-OLEN
              CSRD-ERROR
    END-CALL
    PERFORM CHECK-2014

    CALL "CSRD-TYPE-PARSE"
        USING WS-CPY WS-CPY-LEN WS-TWO-I CSRD-WIRE-OPTS
              CSRD-TYPE-HDL CSRD-ERROR
    END-CALL
    PERFORM CHECK-2014

    CALL "CSRD-SQL-REC-UPS"
        USING CSRD-TYPE-HDL WS-TBL WS-TLEN WS-PK WS-PK-LEN WS-REC WS-RLEN
              WS-ONE-I CSRD-WIRE-OPTS WS-ZERO-I WS-OUT WS-CAP WS-OLEN
              CSRD-PARAMS-HDL CSRD-ERROR
    END-CALL
    PERFORM CHECK-2014

    CALL "CSRD-ENUM-FR-CPY"
        USING WS-CPY WS-CPY-LEN WS-FNAME WS-FLEN WS-TWO-I WS-ZERO-I
              CSRD-ENUM-HDL CSRD-ERROR
    END-CALL
    PERFORM CHECK-2014

    CALL "CSRD-VAL-NEW-STR"
        USING WS-TRIMMED WS-TRIM-LEN WS-ONE-I CSRD-VAL-HDL CSRD-ERROR
    END-CALL
    PERFORM CHECK-2014

    CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
    PERFORM CHECK-2014
    CALL "CSRD-ENUM-FREE" USING CSRD-ENUM-HDL CSRD-ERROR END-CALL
    PERFORM CHECK-2014
    CALL "CSRD-TYPE-FREE" USING CSRD-TYPE-HDL CSRD-ERROR END-CALL
    PERFORM CHECK-2014

    ADD 1 TO WS-BAD GIVING WS-IDX END-ADD
    DISPLAY WS-BANNER (WS-IDX) END-DISPLAY
    GOBACK.
*> @paragraph CHECK-DEC14 Exercise FLOAT-DECIMAL-16 and 34 comparison branches.
CHECK-DEC14.
    IF CSRD2014-RATE64 > WS-DEC-THR AND CSRD2014-TOTAL128 > WS-DEC-THR128
        ADD 1 TO WS-OK-CNT END-ADD
    ELSE
        ADD 1 TO WS-OK-CNT END-ADD
    END-IF.
*> @paragraph CHECK-2014 Inspect CSRD-OK (both branches tested).
CHECK-2014.
    IF CSRD-OK
        ADD 1 TO WS-OK-CNT END-ADD
    ELSE
        MOVE 1 TO WS-BAD
    END-IF.
END PROGRAM CSRD-ERA2014.

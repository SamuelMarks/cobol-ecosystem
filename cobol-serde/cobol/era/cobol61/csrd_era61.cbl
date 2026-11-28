      * @file csrd_era61.cbl
      * @module cobol_serde_era61
      * @brief CODASYL COBOL-61 (1961 Revised) conformance suite
      * exercising REDEFINES, JSONPath, Record<->JSON, Enum, and SQL.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ERA61.
       ENVIRONMENT DIVISION.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde_display_ca.cpy".
       COPY "cobol61/csrd61-com.cpy".
      * @record WS-RC Return status from cobol_serde_display_dispatch.
       01  WS-RC                        PIC S9(9) COMP-5 VALUE 0.
      * @record WS-TSLOT Type slot.
       01  WS-TSLOT                     PIC 9(4) VALUE 0000.
      * @record WS-TGEN Type generation.
       01  WS-TGEN                      PIC 9(10) VALUE 0000000000.
      * @record WS-OK-CNT Count of verified positive operations.
       01  WS-OK-CNT                    PIC 9(4) VALUE 0000.
      * @record WS-BAD Failure indicator (0 = pass, 1 = fail).
       01  WS-BAD                       PIC 9(1) VALUE 0.
      * @record WS-IDX 1-based banner selector.
       01  WS-IDX                       PIC 9(1) VALUE 1.
      * @record WS-BANNERS Pass and fail status banners.
       01  WS-BANNERS.
      * @field WS-B1 Pass banner text.
           05 WS-B1                     PIC X(14)
                                        VALUE "PASS: COBOL-61".
      * @field WS-B2 Fail banner text.
           05 WS-B2                     PIC X(14)
                                        VALUE "FAIL: COBOL-61".
      * @record WS-BANNER-TBL Indexed status banner view.
       01  WS-BANNER-TBL REDEFINES WS-BANNERS.
      * @field WS-BANNER Status banner element.
           05 WS-BANNER                 PIC X(14) OCCURS 2 TIMES.
      * @subprogram CSRD-ERA61 Run COBOL-61 REDEFINES serde checks.
      * @return Displays PASS: COBOL-61 and exits 0.
      * @errors Exits with RETURN-CODE 1 on mismatch.
       PROCEDURE DIVISION.
      * @paragraph MAIN-61 Run COBOL-61 verification steps.
       MAIN-61.
           MOVE 0002 TO CSRD-CA-OPCODE.
           MOVE 00000004 TO CSRD-CA-IN-LEN.
           MOVE "{bad" TO CSRD-CA-IN-BUF.
           PERFORM DISP-61 THRU DISP-61-EX.
           SUBTRACT WS-BAD FROM 1 GIVING WS-BAD.
           PERFORM CHECK-JSON-ENUM THRU CHECK-JSON-ENUM-EX.
           PERFORM CHECK-REC-SQL THRU CHECK-REC-SQL-EX.
           MOVE 0021 TO CSRD-CA-OPCODE.
           PERFORM DISP-61 THRU DISP-61-EX.
           ADD 1 TO WS-BAD GIVING WS-IDX.
           DISPLAY WS-BANNER (WS-IDX).
           MOVE WS-BAD TO RETURN-CODE.
           STOP RUN.
      * @paragraph DISP-61 Dispatch CSRD-DISP-CA and check status.
       DISP-61.
           CALL "cobol_serde_display_dispatch"
               USING CSRD-DISP-CA RETURNING WS-RC.
           IF CSRD-CA-OK
               ADD 1 TO WS-OK-CNT
           ELSE
               MOVE 1 TO WS-BAD.
      * @paragraph DISP-61-EX Exit paragraph.
       DISP-61-EX.
           EXIT.
      * @paragraph CHECK-JSON-ENUM Test JSONPath and Enum<->str.
       CHECK-JSON-ENUM.
           MOVE 0002 TO CSRD-CA-OPCODE.
           MOVE 00000000 TO CSRD-CA-IN-LEN.
           MOVE "{""std"":""COBOL-61""}" TO CSRD-CA-IN-BUF.
           PERFORM DISP-61 THRU DISP-61-EX.
           MOVE CSRD-CA-OUT-SLOT TO CSRD-CA-HDL-SLOT.
           MOVE CSRD-CA-OUT-GEN TO CSRD-CA-HDL-GEN.
           MOVE 0005 TO CSRD-CA-OPCODE.
           MOVE "$.std" TO CSRD-CA-IN-BUF.
           PERFORM DISP-61 THRU DISP-61-EX.
           MOVE 0010 TO CSRD-CA-OPCODE.
           MOVE 0000000003 TO CSRD-CA-ARG1.
           MOVE "GR" TO CSRD-CA-OUT-BUF.
           MOVE "01 R. 05 GR PIC X(1). 88 GR-A VALUE 'A'."
               TO CSRD-CA-IN-BUF.
           PERFORM DISP-61 THRU DISP-61-EX.
           MOVE CSRD-CA-OUT-SLOT TO CSRD-CA-HDL-SLOT.
           MOVE CSRD-CA-OUT-GEN TO CSRD-CA-HDL-GEN.
           MOVE 0012 TO CSRD-CA-OPCODE.
           MOVE "gr_a" TO CSRD-CA-IN-BUF.
           PERFORM DISP-61 THRU DISP-61-EX.
      * @paragraph CHECK-JSON-ENUM-EX Exit paragraph.
       CHECK-JSON-ENUM-EX.
           EXIT.
      * @paragraph CHECK-REC-SQL Test REDEFINES record <-> JSON & SQL.
       CHECK-REC-SQL.
           MOVE 0007 TO CSRD-CA-OPCODE.
           MOVE 0000000002 TO CSRD-CA-ARG1.
           MOVE "01 R. 05 YR PIC 9(4). 05 AU PIC X(7). 05 GR PIC X(1)."
               TO CSRD-CA-IN-BUF.
           PERFORM DISP-61 THRU DISP-61-EX.
           MOVE CSRD-CA-OUT-SLOT TO WS-TSLOT.
           MOVE CSRD-CA-OUT-GEN TO WS-TGEN.
           MOVE WS-TSLOT TO CSRD-CA-HDL-SLOT.
           MOVE WS-TGEN TO CSRD-CA-HDL-GEN.
           MOVE 0008 TO CSRD-CA-OPCODE.
           MOVE 0000000000 TO CSRD-CA-ARG1.
           MOVE 00000012 TO CSRD-CA-IN-LEN.
           MOVE CSRD61-RAW TO CSRD-CA-IN-BUF.
           PERFORM DISP-61 THRU DISP-61-EX.
           MOVE 0013 TO CSRD-CA-OPCODE.
           MOVE 0000000000 TO CSRD-CA-ARG1.
           MOVE 00000007 TO CSRD-CA-IN-LEN.
           MOVE CSRD61-AUTHOR TO CSRD-CA-IN-BUF.
           PERFORM DISP-61 THRU DISP-61-EX.
      * @paragraph CHECK-REC-SQL-EX Exit paragraph.
       CHECK-REC-SQL-EX.
           EXIT.

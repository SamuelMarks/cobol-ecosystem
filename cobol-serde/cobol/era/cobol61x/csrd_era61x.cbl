      * @file csrd_era61x.cbl
      * @module cobol_serde_era61x
      * @brief CODASYL COBOL-61 Extended (1962) conformance suite
      * exercising 66 RENAMES, COMPUTE, JSON, Enum, Record, and SQL.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ERA61X.
       ENVIRONMENT DIVISION.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde_display_ca.cpy".
       COPY "cobol61x/csrd61x-com.cpy".
      * @record WS-RC Dispatcher status.
       01  WS-RC                        PIC S9(9) COMP-5 VALUE 0.
      * @record WS-SPAN-LEN Computed byte length of 66 RENAMES span.
       01  WS-SPAN-LEN                  PIC 9(8) VALUE 00000000.
      * @record WS-CPY61X COBOL-61 Extended Copybook definition group.
       01  WS-CPY61X.
      * @field WS-CPY61X-A Record fields segment.
           05 WS-CPY61X-A               PIC X(36)
              VALUE "01 I. 05 C PIC 9(4). 05 T PIC X(8). ".
      * @field WS-CPY61X-B Level-66 RENAMES clause segment.
           05 WS-CPY61X-B               PIC X(22)
              VALUE "66 S RENAMES C THRU T.".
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
           05 WS-B1                     PIC X(15)
                                        VALUE "PASS: COBOL-61X".
      * @field WS-B2 Fail banner text.
           05 WS-B2                     PIC X(15)
                                        VALUE "FAIL: COBOL-61X".
      * @record WS-BANNER-TBL Indexed status banner view.
       01  WS-BANNER-TBL REDEFINES WS-BANNERS.
      * @field WS-BANNER Status banner element.
           05 WS-BANNER                 PIC X(15) OCCURS 2 TIMES.
      * @subprogram CSRD-ERA61X Run COBOL-61 Extended checks.
      * @return Displays PASS: COBOL-61X and exits 0.
      * @errors Exits with RETURN-CODE 1 on error.
       PROCEDURE DIVISION.
      * @paragraph MAIN-61X Run 66 RENAMES and COMPUTE serde checks.
       MAIN-61X.
           MOVE 0099 TO CSRD-CA-OPCODE.
           PERFORM DISP-61X THRU DISP-61X-EX.
           COMPUTE WS-BAD = 1 - WS-BAD.
           COMPUTE WS-SPAN-LEN = 4 + 8.
           MOVE 0013 TO CSRD-CA-OPCODE.
           MOVE 0000000000 TO CSRD-CA-ARG1.
           MOVE WS-SPAN-LEN TO CSRD-CA-IN-LEN.
           MOVE CSRD61X-KEY-SPAN TO CSRD-CA-IN-BUF.
           PERFORM DISP-61X THRU DISP-61X-EX.
           MOVE 0007 TO CSRD-CA-OPCODE.
           MOVE 00000000 TO CSRD-CA-IN-LEN.
           MOVE 0000000002 TO CSRD-CA-ARG1.
           MOVE WS-CPY61X TO CSRD-CA-IN-BUF.
           PERFORM DISP-61X THRU DISP-61X-EX.
           MOVE CSRD-CA-OUT-SLOT TO WS-TSLOT.
           MOVE CSRD-CA-OUT-GEN TO WS-TGEN.
           MOVE WS-TSLOT TO CSRD-CA-HDL-SLOT.
           MOVE WS-TGEN TO CSRD-CA-HDL-GEN.
           MOVE 0008 TO CSRD-CA-OPCODE.
           MOVE 0000000002 TO CSRD-CA-ARG1.
           MOVE 00000012 TO CSRD-CA-IN-LEN.
           MOVE CSRD61X-KEY-SPAN TO CSRD-CA-IN-BUF.
           PERFORM DISP-61X THRU DISP-61X-EX.
           MOVE 0010 TO CSRD-CA-OPCODE.
           MOVE 00000000 TO CSRD-CA-IN-LEN.
           MOVE 0000000003 TO CSRD-CA-ARG1.
           MOVE "MD" TO CSRD-CA-OUT-BUF.
           MOVE "01 R. 05 MD PIC X(2). 88 MD-RW VALUE 'RW'."
               TO CSRD-CA-IN-BUF.
           PERFORM DISP-61X THRU DISP-61X-EX.
           MOVE 0021 TO CSRD-CA-OPCODE.
           PERFORM DISP-61X THRU DISP-61X-EX.
           COMPUTE WS-IDX = 1 + WS-BAD.
           DISPLAY WS-BANNER (WS-IDX).
           MOVE WS-BAD TO RETURN-CODE.
           STOP RUN.
      * @paragraph DISP-61X Dispatch CSRD-DISP-CA and check status.
       DISP-61X.
           CALL "cobol_serde_display_dispatch"
               USING CSRD-DISP-CA RETURNING WS-RC.
           IF CSRD-CA-OK
               ADD 1 TO WS-OK-CNT
           ELSE
               MOVE 1 TO WS-BAD.
      * @paragraph DISP-61X-EX Exit paragraph.
       DISP-61X-EX.
           EXIT.

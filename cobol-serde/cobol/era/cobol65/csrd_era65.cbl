      * @file csrd_era65.cbl
      * @module cobol_serde_era65
      * @brief CODASYL COBOL-65 conformance suite exercising INDEXED BY,
      * SET, SEARCH, SQL IN (...), batch SQL INSERT, JSON, and Enum.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ERA65.
       ENVIRONMENT DIVISION.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde_display_ca.cpy".
       COPY "cobol65/csrd65-com.cpy".
      * @record WS-RC Dispatcher status.
       01  WS-RC                        PIC S9(9) COMP-5 VALUE 0.
      * @record WS-FOUND Search match flag.
       01  WS-FOUND                     PIC 9(1) VALUE 0.
      * @record WS-NEEDLE Search target code.
       01  WS-NEEDLE                    PIC X(4) VALUE SPACES.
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
                                        VALUE "PASS: COBOL-65".
      * @field WS-B2 Fail banner text.
           05 WS-B2                     PIC X(14)
                                        VALUE "FAIL: COBOL-65".
      * @record WS-BANNER-TBL Indexed status banner view.
       01  WS-BANNER-TBL REDEFINES WS-BANNERS.
      * @field WS-BANNER Status banner element.
           05 WS-BANNER                 PIC X(14) OCCURS 2 TIMES.
      * @subprogram CSRD-ERA65 Run COBOL-65 table/SEARCH serde suite.
      * @return Displays PASS: COBOL-65 and exits 0.
      * @errors Exits with RETURN-CODE 1 on failure.
       PROCEDURE DIVISION.
      * @paragraph MAIN-65 Populate indexed table, SEARCH, and serde.
       MAIN-65.
           SET CSRD65-IDX TO 1.
           MOVE "C60 " TO CSRD65-TAG (CSRD65-IDX).
           SET CSRD65-IDX UP BY 1.
           MOVE "C65 " TO CSRD65-TAG (CSRD65-IDX).
           SET CSRD65-IDX UP BY 1.
           MOVE "C68 " TO CSRD65-TAG (CSRD65-IDX).
           MOVE "MISS" TO WS-NEEDLE.
           PERFORM RUN-SEARCH THRU RUN-SEARCH-EX.
           ADD WS-FOUND TO WS-BAD.
           MOVE "C65 " TO WS-NEEDLE.
           PERFORM RUN-SEARCH THRU RUN-SEARCH-EX.
           SUBTRACT WS-FOUND FROM 1 GIVING WS-FOUND.
           ADD WS-FOUND TO WS-BAD.
           MOVE 0099 TO CSRD-CA-OPCODE.
           PERFORM DISP-65 THRU DISP-65-EX.
           SUBTRACT WS-BAD FROM 1 GIVING WS-BAD.
           MOVE 0017 TO CSRD-CA-OPCODE.
           MOVE 0000000000 TO CSRD-CA-ARG1.
           MOVE 0000262147 TO CSRD-CA-ARG2.
           MOVE 00000012 TO CSRD-CA-IN-LEN.
           MOVE CSRD65-BATCH TO CSRD-CA-IN-BUF.
           PERFORM DISP-65 THRU DISP-65-EX.
           MOVE 0007 TO CSRD-CA-OPCODE.
           MOVE 00000000 TO CSRD-CA-IN-LEN.
           MOVE 0000000002 TO CSRD-CA-ARG1.
           MOVE "01 R. 05 TG PIC X(4). 88 TG-65 VALUE 'C65 '."
               TO CSRD-CA-IN-BUF.
           PERFORM DISP-65 THRU DISP-65-EX.
           MOVE CSRD-CA-OUT-SLOT TO CSRD-CA-HDL-SLOT.
           MOVE CSRD-CA-OUT-GEN TO CSRD-CA-HDL-GEN.
           MOVE 0018 TO CSRD-CA-OPCODE.
           MOVE 0000000001 TO CSRD-CA-ARG1.
           MOVE 0000000003 TO CSRD-CA-ARG2.
           MOVE 00000012 TO CSRD-CA-IN-LEN.
           MOVE "ERAS" TO CSRD-CA-OUT-BUF.
           MOVE CSRD65-BATCH TO CSRD-CA-IN-BUF.
           PERFORM DISP-65 THRU DISP-65-EX.
           MOVE 0010 TO CSRD-CA-OPCODE.
           MOVE 00000000 TO CSRD-CA-IN-LEN.
           MOVE 0000000003 TO CSRD-CA-ARG1.
           MOVE "TG" TO CSRD-CA-OUT-BUF.
           MOVE "01 R. 05 TG PIC X(4). 88 TG-65 VALUE 'C65 '."
               TO CSRD-CA-IN-BUF.
           PERFORM DISP-65 THRU DISP-65-EX.
           MOVE 0021 TO CSRD-CA-OPCODE.
           PERFORM DISP-65 THRU DISP-65-EX.
           ADD 1 TO WS-BAD GIVING WS-IDX.
           DISPLAY WS-BANNER (WS-IDX).
           MOVE WS-BAD TO RETURN-CODE.
           STOP RUN.
      * @paragraph RUN-SEARCH Linear SEARCH hitting AT END and WHEN.
       RUN-SEARCH.
           SET CSRD65-IDX TO 1.
           SEARCH CSRD65-CODES
               AT END MOVE 0 TO WS-FOUND
               WHEN CSRD65-TAG (CSRD65-IDX) = WS-NEEDLE
                   MOVE 1 TO WS-FOUND.
      * @paragraph RUN-SEARCH-EX Exit paragraph.
       RUN-SEARCH-EX.
           EXIT.
      * @paragraph DISP-65 Dispatch CSRD-DISP-CA and check status.
       DISP-65.
           CALL "cobol_serde_display_dispatch"
               USING CSRD-DISP-CA RETURNING WS-RC.
           IF CSRD-CA-OK
               ADD 1 TO WS-OK-CNT
           ELSE
               MOVE 1 TO WS-BAD.
      * @paragraph DISP-65-EX Exit paragraph.
       DISP-65-EX.
           EXIT.

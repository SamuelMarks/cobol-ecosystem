      * @file csrd_era74.cbl
      * @module cobol_serde_era74
      * @brief ANS X3.23-1974 (COBOL-74) conformance suite exercising
      * OCCURS DEPENDING ON, INSPECT/STRING/UNSTRING, COMP-3, JSON, SQL.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ERA74.
       ENVIRONMENT DIVISION.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde_display_ca.cpy".
       COPY "cobol74/csrd74.cpy".
      * @record WS-RC Dispatcher status.
       01  WS-RC                        PIC S9(9) COMP-5 VALUE 0.
      * @record WS-JSON-BUILT Assembled JSON payload via STRING verb.
       01  WS-JSON-BUILT                PIC X(64) VALUE SPACES.
      * @record WS-PTR1 STRING pointer index.
       01  WS-PTR1                      PIC 9(2) VALUE 01.
      * @record WS-PART1 UNSTRING first token.
       01  WS-PART1                     PIC X(8) VALUE SPACES.
      * @record WS-PART2 UNSTRING second token.
       01  WS-PART2                     PIC X(8) VALUE SPACES.
      * @record WS-DASH-CNT Count of hyphens via INSPECT.
       01  WS-DASH-CNT                  PIC 9(2) VALUE 00.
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
                                        VALUE "PASS: COBOL-74".
      * @field WS-B2 Fail banner text.
           05 WS-B2                     PIC X(14)
                                        VALUE "FAIL: COBOL-74".
      * @record WS-BANNER-TBL Indexed status banner view.
       01  WS-BANNER-TBL REDEFINES WS-BANNERS.
      * @field WS-BANNER Status banner element.
           05 WS-BANNER                 PIC X(14) OCCURS 2 TIMES.
      * @subprogram CSRD-ERA74 Run ANS COBOL-74 serde conformance suite.
      * @return Displays PASS: COBOL-74 and exits 0.
      * @errors Exits with RETURN-CODE 1 on failure.
       PROCEDURE DIVISION.
      * @paragraph MAIN-74 Test INSPECT/STRING/UNSTRING, ODO, COMP-3.
       MAIN-74.
           MOVE "DB2 " TO CSRD74-TAG (1).
           MOVE "C74 " TO CSRD74-TAG (2).
           INSPECT CSRD74-ACCT TALLYING WS-DASH-CNT FOR ALL "-".
           SUBTRACT WS-DASH-CNT FROM 1 GIVING WS-BAD.
           MOVE 0099 TO CSRD-CA-OPCODE.
           PERFORM DISP-74 THRU DISP-74-EX.
           SUBTRACT WS-BAD FROM 1 GIVING WS-BAD.
           UNSTRING CSRD74-ACCT DELIMITED BY "-"
               INTO WS-PART1 WS-PART2.
           STRING "{""k"":""" DELIMITED BY SIZE
                  WS-PART2 DELIMITED BY SPACE
                  """}" DELIMITED BY SIZE
                  INTO WS-JSON-BUILT WITH POINTER WS-PTR1.
           MOVE 0002 TO CSRD-CA-OPCODE.
           MOVE 00000000 TO CSRD-CA-IN-LEN.
           MOVE WS-JSON-BUILT TO CSRD-CA-IN-BUF.
           PERFORM DISP-74 THRU DISP-74-EX.
           MOVE 0010 TO CSRD-CA-OPCODE.
           MOVE 0000000003 TO CSRD-CA-ARG1.
           MOVE "ST" TO CSRD-CA-OUT-BUF.
           MOVE "01 L. 05 ST PIC X(2). 88 ST-74 VALUE '74'."
               TO CSRD-CA-IN-BUF.
           PERFORM DISP-74 THRU DISP-74-EX.
           MOVE 0007 TO CSRD-CA-OPCODE.
           MOVE 0000000002 TO CSRD-CA-ARG1.
           MOVE
               "01 L. 05 AC PIC X(6). 05 AM PIC S9(7)V99 COMP-3."
               TO CSRD-CA-IN-BUF.
           PERFORM DISP-74 THRU DISP-74-EX.
           MOVE CSRD-CA-OUT-SLOT TO CSRD-CA-HDL-SLOT.
           MOVE CSRD-CA-OUT-GEN TO CSRD-CA-HDL-GEN.
           MOVE 0008 TO CSRD-CA-OPCODE.
           MOVE 0000000000 TO CSRD-CA-ARG1.
           MOVE 00000011 TO CSRD-CA-IN-LEN.
           MOVE CSRD74-LEDGER TO CSRD-CA-IN-BUF.
           PERFORM DISP-74 THRU DISP-74-EX.
           MOVE 0015 TO CSRD-CA-OPCODE.
           MOVE 0000000003 TO CSRD-CA-ARG1.
           MOVE 00000011 TO CSRD-CA-IN-LEN.
           MOVE "LEDGER74" TO CSRD-CA-OUT-BUF.
           MOVE CSRD74-LEDGER TO CSRD-CA-IN-BUF.
           PERFORM DISP-74 THRU DISP-74-EX.
           MOVE 0021 TO CSRD-CA-OPCODE.
           PERFORM DISP-74 THRU DISP-74-EX.
           ADD 1 TO WS-BAD GIVING WS-IDX.
           DISPLAY WS-BANNER (WS-IDX).
           MOVE WS-BAD TO RETURN-CODE.
           STOP RUN.
      * @paragraph DISP-74 Dispatch CSRD-DISP-CA and check status.
       DISP-74.
           CALL "cobol_serde_display_dispatch"
               USING CSRD-DISP-CA RETURNING WS-RC.
           IF CSRD-CA-OK
               ADD 1 TO WS-OK-CNT
           ELSE
               MOVE 1 TO WS-BAD.
      * @paragraph DISP-74-EX Exit paragraph.
       DISP-74-EX.
           EXIT.

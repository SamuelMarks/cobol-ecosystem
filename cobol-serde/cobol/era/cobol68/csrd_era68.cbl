      * @file csrd_era68.cbl
      * @module cobol_serde_era68
      * @brief ANS X3.23-1968 (COBOL-68) conformance suite exercising
      * COPY, 77 items, LINKAGE SECTION subprogram, period-terminated
      * CALL, ASCENDING KEY + SEARCH ALL, JSON, Enum, and SQL.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ERA68.
       ENVIRONMENT DIVISION.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde_display_ca.cpy".
       COPY "cobol68/csrd68.cpy".
      * @record WS-HIT Binary search hit indicator.
       77  WS-HIT                       PIC 9(1) VALUE 0.
      * @record WS-KEY Search key target.
       77  WS-KEY                       PIC X(2) VALUE SPACES.
      * @record WS-OK-CNT Count of verified positive operations.
       77  WS-OK-CNT                    PIC 9(4) VALUE 0000.
      * @record WS-BAD Failure indicator (0 = pass, 1 = fail).
       77  WS-BAD                       PIC 9(1) VALUE 0.
      * @record WS-IDX 1-based banner selector.
       77  WS-IDX                       PIC 9(1) VALUE 1.
      * @record WS-BANNERS Pass and fail status banners.
       01  WS-BANNERS.
      * @field WS-B1 Pass banner text.
           05 WS-B1                     PIC X(14)
                                        VALUE "PASS: COBOL-68".
      * @field WS-B2 Fail banner text.
           05 WS-B2                     PIC X(14)
                                        VALUE "FAIL: COBOL-68".
      * @record WS-BANNER-TBL Indexed status banner view.
       01  WS-BANNER-TBL REDEFINES WS-BANNERS.
      * @field WS-BANNER Status banner element.
           05 WS-BANNER                 PIC X(14) OCCURS 2 TIMES.
      * @subprogram CSRD-ERA68 Run ANS COBOL-68 conformance checks.
      * @return Displays PASS: COBOL-68 and exits 0.
      * @errors Exits with RETURN-CODE 1 on failure.
       PROCEDURE DIVISION.
      * @paragraph MAIN-68 Populate sorted table, SEARCH ALL, and serde.
       MAIN-68.
           MOVE "ACACTIVE  " TO CSRD68-ENTRY (1).
           MOVE "HDON-HOLD " TO CSRD68-ENTRY (2).
           MOVE "XXCLOSED  " TO CSRD68-ENTRY (3).
           MOVE "ZZ" TO WS-KEY.
           PERFORM BIN-SEARCH THRU BIN-SEARCH-EX.
           ADD WS-HIT TO WS-BAD.
           MOVE "HD" TO WS-KEY.
           PERFORM BIN-SEARCH THRU BIN-SEARCH-EX.
           MOVE 0099 TO CSRD-CA-OPCODE.
           PERFORM DISP-68 THRU DISP-68-EX.
           SUBTRACT WS-BAD FROM 1 GIVING WS-BAD.
           SUBTRACT WS-HIT FROM 1 GIVING WS-HIT.
           ADD WS-HIT TO WS-BAD.
           MOVE 0007 TO CSRD-CA-OPCODE.
           MOVE 00000000 TO CSRD-CA-IN-LEN.
           MOVE 0000000002 TO CSRD-CA-ARG1.
           MOVE "01 E. 05 K PIC X(2). 88 K-A VALUE 'AC'. 05 D PIC X(8)."
               TO CSRD-CA-IN-BUF.
           PERFORM DISP-68 THRU DISP-68-EX.
           MOVE CSRD-CA-OUT-SLOT TO CSRD-CA-HDL-SLOT.
           MOVE CSRD-CA-OUT-GEN TO CSRD-CA-HDL-GEN.
           MOVE 0009 TO CSRD-CA-OPCODE.
           MOVE 0000000000 TO CSRD-CA-ARG1.
           MOVE "{""k"":""AC"",""d"":""COBOL-68""}" TO CSRD-CA-IN-BUF.
           PERFORM DISP-68 THRU DISP-68-EX.
           MOVE 0016 TO CSRD-CA-OPCODE.
           MOVE "INSERT INTO E VALUES ('68', 'ANSI68')"
               TO CSRD-CA-IN-BUF.
           PERFORM DISP-68 THRU DISP-68-EX.
           MOVE 0010 TO CSRD-CA-OPCODE.
           MOVE 0000000003 TO CSRD-CA-ARG1.
           MOVE "K" TO CSRD-CA-OUT-BUF.
           MOVE "01 E. 05 K PIC X(2). 88 K-A VALUE 'AC'."
               TO CSRD-CA-IN-BUF.
           PERFORM DISP-68 THRU DISP-68-EX.
           MOVE 0021 TO CSRD-CA-OPCODE.
           PERFORM DISP-68 THRU DISP-68-EX.
           ADD 1 TO WS-BAD GIVING WS-IDX.
           DISPLAY WS-BANNER (WS-IDX).
           MOVE WS-BAD TO RETURN-CODE.
           STOP RUN.
      * @paragraph BIN-SEARCH Binary SEARCH ALL hitting AT END and WHEN.
       BIN-SEARCH.
           SEARCH ALL CSRD68-ENTRY
               AT END MOVE 0 TO WS-HIT
               WHEN CSRD68-KEY (CSRD68-KIDX) = WS-KEY
                   MOVE 1 TO WS-HIT.
      * @paragraph BIN-SEARCH-EX Exit paragraph.
       BIN-SEARCH-EX.
           EXIT.
      * @paragraph DISP-68 Call COBOL-68 LINKAGE subprogram & inspect.
       DISP-68.
           CALL "CSRD68-SUB" USING CSRD-DISP-CA.
           IF CSRD-CA-OK
               ADD 1 TO WS-OK-CNT
           ELSE
               MOVE 1 TO WS-BAD.
      * @paragraph DISP-68-EX Exit paragraph.
       DISP-68-EX.
           EXIT.
       END PROGRAM CSRD-ERA68.

      * @module CSRD68-SUB
      * @subprogram CSRD68-SUB ANS COBOL-68 LINKAGE SECTION FFI bridge.
      * @param [inout] LS-CA 1152-byte pure DISPLAY communication area.
      * @return Dispatches LS-CA through cobol_serde_display_dispatch.
      * @errors Populates CSRD-CA-STATUS in LS-CA on any error.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD68-SUB.
       ENVIRONMENT DIVISION.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record WS-SUB-RC Native FFI dispatcher return code.
       77  WS-SUB-RC                    PIC S9(9) COMP-5 VALUE 0.
       LINKAGE SECTION.
      * @record LS-CA Caller 1152-byte DISPLAY communication area.
       01  LS-CA                        PIC X(1152).
       PROCEDURE DIVISION USING LS-CA.
      * @paragraph SUB-DISPATCH Period-terminated CALL to C89 bridge.
       SUB-DISPATCH.
           CALL "cobol_serde_display_dispatch"
               USING LS-CA RETURNING WS-SUB-RC.
           EXIT PROGRAM.
       END PROGRAM CSRD68-SUB.

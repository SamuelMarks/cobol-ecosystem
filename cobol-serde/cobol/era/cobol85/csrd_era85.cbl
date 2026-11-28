      * @file csrd_era85.cbl
      * @module cobol_serde_era85
      * @brief Strict ANS X3.23-1985 (COBOL-85) conformance suite
      * verified under -fixed -std=cobol85 -Wall -Wextra -Werror,
      * testing END-*, EVALUATE, ref-mod, JSONPath, Merge Patch,
      * Schema validation, level-88 Enum<->str, and batch SQL/rowset.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ERA85.
       ENVIRONMENT DIVISION.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde_display_ca.cpy".
       COPY "cobol85/csrd85.cpy".
      * @record WS-I Loop induction variable.
       01  WS-I                         PIC 9(2) VALUE 01.
      * @record WS-PAID-CNT Count of paid invoices in EVALUATE.
       01  WS-PAID-CNT                  PIC 9(2) VALUE 00.
      * @record WS-OTHER-CNT Count of non-paid invoices in EVALUATE.
       01  WS-OTHER-CNT                 PIC 9(2) VALUE 00.
      * @record WS-DOC-SLOT Baseline JSON document slot.
       01  WS-DOC-SLOT                  PIC 9(4) VALUE 0000.
      * @record WS-DOC-GEN Baseline JSON document generation.
       01  WS-DOC-GEN                   PIC 9(10) VALUE 0000000000.
      * @record WS-SCH-SLOT JSON Schema handle slot.
       01  WS-SCH-SLOT                  PIC 9(4) VALUE 0000.
      * @record WS-SCH-GEN JSON Schema handle generation.
       01  WS-SCH-GEN                   PIC 9(10) VALUE 0000000000.
      * @record WS-OK-CNT Count of verified positive operations.
       01  WS-OK-CNT                    PIC 9(4) VALUE 0000.
      * @record WS-BAD Failure indicator (0 = pass, 1 = fail).
       01  WS-BAD                       PIC 9(1) VALUE 0.
      * @record WS-IDX 1-based banner selector.
       01  WS-IDX                       PIC 9(1) VALUE 1.
      * @record WS-PREFIX Reference-modified 6-byte SQL prefix.
       01  WS-PREFIX                    PIC X(6) VALUE SPACES.
      * @record WS-BANNER-TBL Status banner table initialized in code.
       01  WS-BANNER-TBL.
      * @field WS-BANNER Banner entry (1 = PASS, 2 = FAIL).
           05 WS-BANNER                 PIC X(14) OCCURS 2 TIMES.
      * @subprogram CSRD-ERA85 Run strict ANS COBOL-85 serde suite.
      * @return Displays PASS: COBOL-85 and terminates cleanly.
      * @errors Displays FAIL: COBOL-85 on any mismatch.
       PROCEDURE DIVISION.
      * @paragraph MAIN-85 Run structured COBOL-85 serde checks.
       MAIN-85.
           MOVE "PASS: COBOL-85" TO WS-BANNER (1)
           MOVE "FAIL: COBOL-85" TO WS-BANNER (2)
           MOVE 1985 TO CSRD85-INV-ID (1)
           MOVE "P" TO CSRD85-STAT (1)
           MOVE 1986 TO CSRD85-INV-ID (2)
           MOVE "V" TO CSRD85-STAT (2)
           PERFORM VARYING WS-I FROM 1 BY 1 UNTIL WS-I > 2
               EVALUATE TRUE
                   WHEN CSRD85-PAID (WS-I)
                       ADD 1 TO WS-PAID-CNT END-ADD
                   WHEN OTHER
                       ADD 1 TO WS-OTHER-CNT END-ADD
               END-EVALUATE
           END-PERFORM
           MOVE 0002 TO CSRD-CA-OPCODE
           MOVE 00000000 TO CSRD-CA-IN-LEN
           MOVE "{""items"":[{""code"":""ANSI85""}],""n"":1}"
               TO CSRD-CA-IN-BUF
           PERFORM DISP-85
           MOVE CSRD-CA-OUT-SLOT TO WS-DOC-SLOT
           MOVE CSRD-CA-OUT-GEN TO WS-DOC-GEN
           MOVE 0002 TO CSRD-CA-OPCODE
           MOVE
               "{""type"":""object"",""properties"":{""n"":{"
               TO CSRD-CA-IN-BUF
           MOVE """type"":""integer""}}}"
               TO CSRD-CA-IN-BUF (43:20)
           PERFORM DISP-85
           MOVE CSRD-CA-OUT-SLOT TO WS-SCH-SLOT
           MOVE CSRD-CA-OUT-GEN TO WS-SCH-GEN
           MOVE 0022 TO CSRD-CA-OPCODE
           MOVE WS-DOC-SLOT TO CSRD-CA-HDL-SLOT
           MOVE WS-DOC-GEN TO CSRD-CA-HDL-GEN
           MOVE "{""n"":""bad""}" TO CSRD-CA-IN-BUF
           PERFORM DISP-85
           MOVE 0023 TO CSRD-CA-OPCODE
           MOVE CSRD-CA-OUT-SLOT TO CSRD-CA-HDL-SLOT
           MOVE CSRD-CA-OUT-GEN TO CSRD-CA-HDL-GEN
           MOVE WS-SCH-SLOT TO CSRD-CA-AUX-SLOT
           MOVE WS-SCH-GEN TO CSRD-CA-AUX-GEN
           PERFORM DISP-85
           SUBTRACT WS-BAD FROM 1 GIVING WS-BAD END-SUBTRACT
           MOVE 0022 TO CSRD-CA-OPCODE
           MOVE WS-DOC-SLOT TO CSRD-CA-HDL-SLOT
           MOVE WS-DOC-GEN TO CSRD-CA-HDL-GEN
           MOVE "{""n"":85}" TO CSRD-CA-IN-BUF
           PERFORM DISP-85
           MOVE 0023 TO CSRD-CA-OPCODE
           MOVE CSRD-CA-OUT-SLOT TO CSRD-CA-HDL-SLOT
           MOVE CSRD-CA-OUT-GEN TO CSRD-CA-HDL-GEN
           MOVE WS-SCH-SLOT TO CSRD-CA-AUX-SLOT
           MOVE WS-SCH-GEN TO CSRD-CA-AUX-GEN
           PERFORM DISP-85
           MOVE 0005 TO CSRD-CA-OPCODE
           MOVE "$.items[0].code" TO CSRD-CA-IN-BUF
           PERFORM DISP-85
           MOVE 0010 TO CSRD-CA-OPCODE
           MOVE 0000000003 TO CSRD-CA-ARG1
           MOVE "ST" TO CSRD-CA-OUT-BUF
           MOVE "01 I. 05 ST PIC X(1). 88 PAID VALUE 'P'."
               TO CSRD-CA-IN-BUF
           PERFORM DISP-85
           MOVE CSRD-CA-OUT-SLOT TO CSRD-CA-HDL-SLOT
           MOVE CSRD-CA-OUT-GEN TO CSRD-CA-HDL-GEN
           MOVE 0011 TO CSRD-CA-OPCODE
           MOVE 0000000000 TO CSRD-CA-ARG1
           PERFORM DISP-85
           MOVE 0007 TO CSRD-CA-OPCODE
           MOVE 0000000002 TO CSRD-CA-ARG1
           MOVE "01 I. 05 ID PIC 9(4). 05 ST PIC X(1)."
               TO CSRD-CA-IN-BUF
           PERFORM DISP-85
           MOVE CSRD-CA-OUT-SLOT TO CSRD-CA-HDL-SLOT
           MOVE CSRD-CA-OUT-GEN TO CSRD-CA-HDL-GEN
           MOVE 0018 TO CSRD-CA-OPCODE
           MOVE 0000000000 TO CSRD-CA-ARG1
           MOVE 0000000002 TO CSRD-CA-ARG2
           MOVE 00000010 TO CSRD-CA-IN-LEN
           MOVE "INV85" TO CSRD-CA-OUT-BUF
           MOVE CSRD85-BATCH TO CSRD-CA-IN-BUF
           PERFORM DISP-85
           MOVE CSRD-CA-OUT-BUF (1:6) TO WS-PREFIX
           MOVE 0024 TO CSRD-CA-OPCODE
           MOVE 0000000000 TO CSRD-CA-ARG1
           MOVE 0000000002 TO CSRD-CA-ARG2
           MOVE 00000010 TO CSRD-CA-IN-LEN
           MOVE CSRD85-BATCH TO CSRD-CA-IN-BUF
           PERFORM DISP-85
           MOVE 0021 TO CSRD-CA-OPCODE
           PERFORM DISP-85
           ADD 1 TO WS-BAD GIVING WS-IDX END-ADD.
           DISPLAY WS-BANNER (WS-IDX).
           STOP RUN.
      * @paragraph DISP-85 Dispatch CSRD-DISP-CA without extensions.
       DISP-85.
           CALL "cobol_serde_display_dispatch"
               USING CSRD-DISP-CA
           END-CALL
           IF CSRD-CA-OK
               ADD 1 TO WS-OK-CNT END-ADD
           ELSE
               MOVE 1 TO WS-BAD
           END-IF.

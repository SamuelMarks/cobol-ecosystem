>>SOURCE FORMAT IS FREE
*> @file CSRDDOCC.cbl
*> @brief 100.00% COBOL documentation coverage verifier across file, module,
*> class, field, function, and arg granularities.
*> @module CSRDDOCC
*> @details Provides CLI entry CSRDDOCC (bin/csrd-doc-check) and callable
*> in-memory buffer verifier CSRDDOCB.
IDENTIFICATION DIVISION.
PROGRAM-ID. CSRDDOCC.
DATA DIVISION.
WORKING-STORAGE SECTION.
*> @record WS-RC Return status from csrd_tool_check_doc_repo.
01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
*> @record WS-STATS 52-byte csrd_doc_stats_t wire counters.
01 WS-STATS.
   *> @field WS-FILE-TOT Total files scanned.
   05 WS-FILE-TOT                       PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-FILE-COV Covered files.
   05 WS-FILE-COV                       PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-MOD-TOT Total modules scanned.
   05 WS-MOD-TOT                        PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-MOD-COV Covered modules.
   05 WS-MOD-COV                        PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-CLS-TOT Total classes/records/typedefs scanned.
   05 WS-CLS-TOT                        PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-CLS-COV Covered classes/records/typedefs.
   05 WS-CLS-COV                        PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-FLD-TOT Total fields scanned.
   05 WS-FLD-TOT                        PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-FLD-COV Covered fields.
   05 WS-FLD-COV                        PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-FN-TOT Total callable/procedural units scanned.
   05 WS-FN-TOT                         PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-FN-COV Covered callable/procedural units.
   05 WS-FN-COV                         PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-ARG-TOT Total USING parameters scanned.
   05 WS-ARG-TOT                        PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-ARG-COV Covered USING parameters.
   05 WS-ARG-COV                        PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-VIOLATIONS Total documentation violations.
   05 WS-VIOLATIONS                     PIC 9(9) COMP-5 VALUE 0.
*> @subprogram CSRDDOCC Verify 100.00% COBOL doc coverage in repository.
*> @return Sets RETURN-CODE = 0 on 100.00%, else RETURN-CODE = 1.
*> @errors Sets RETURN-CODE = 1 on missing manifest or doc violation.
PROCEDURE DIVISION.
*> @paragraph MAIN-ENTRY Run repository doc scan and print summary table.
MAIN-ENTRY.
    CALL "csrd_tool_check_doc_repo" USING BY REFERENCE WS-STATS
        RETURNING WS-RC
    END-CALL
    DISPLAY "[COB-DOC] file    : " WS-FILE-COV "/" WS-FILE-TOT END-DISPLAY
    DISPLAY "[COB-DOC] module  : " WS-MOD-COV "/" WS-MOD-TOT END-DISPLAY
    DISPLAY "[COB-DOC] class   : " WS-CLS-COV "/" WS-CLS-TOT END-DISPLAY
    DISPLAY "[COB-DOC] field   : " WS-FLD-COV "/" WS-FLD-TOT END-DISPLAY
    DISPLAY "[COB-DOC] function: " WS-FN-COV "/" WS-FN-TOT END-DISPLAY
    DISPLAY "[COB-DOC] arg     : " WS-ARG-COV "/" WS-ARG-TOT END-DISPLAY
    IF WS-RC = 0 AND WS-VIOLATIONS = 0
        DISPLAY "[COB-DOC] PASS: 100.00% COBOL doc coverage." END-DISPLAY
        MOVE 0 TO RETURN-CODE
    ELSE
        DISPLAY "[COB-DOC] FAIL: violations=" WS-VIOLATIONS END-DISPLAY
        MOVE 1 TO RETURN-CODE
    END-IF
    GOBACK.
END PROGRAM CSRDDOCC.

*> @module CSRDDOCB
IDENTIFICATION DIVISION.
PROGRAM-ID. CSRDDOCB.
DATA DIVISION.
WORKING-STORAGE SECTION.
*> @record WS-RC Return status from csrd_tool_check_doc_buf.
01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
LINKAGE SECTION.
*> @record LS-VPATH Virtual path buffer.
01 LS-VPATH                             PIC X(256).
*> @record LS-VPATH-LEN Byte length of LS-VPATH.
01 LS-VPATH-LEN                         PIC 9(9) COMP-5.
*> @record LS-SRC COBOL source buffer to verify.
01 LS-SRC                               PIC X(65536).
*> @record LS-SRC-LEN Byte length of LS-SRC.
01 LS-SRC-LEN                           PIC 9(9) COMP-5.
*> @record LS-STATS 52-byte csrd_doc_stats_t output record.
01 LS-STATS                             PIC X(52).
*> @record LS-OUT-RC Resulting verifier status (0=OK, >0=fail).
01 LS-OUT-RC                            PIC S9(9) COMP-5.
*> @subprogram CSRDDOCB Verify COBOL doc coverage on memory slice.
*> @param [in] LS-VPATH Virtual file path string.
*> @param [in] LS-VPATH-LEN Active byte length of LS-VPATH.
*> @param [in] LS-SRC Source text buffer.
*> @param [in] LS-SRC-LEN Active byte length of LS-SRC.
*> @param [inout] LS-STATS 52-byte csrd_doc_stats_t accumulator.
*> @param [out] LS-OUT-RC Receives 0 when clean, non-zero cobol_serde_error_t on violation.
*> @return Populates LS-STATS and LS-OUT-RC.
*> @errors Sets non-zero LS-OUT-RC on any missing doc tag.
PROCEDURE DIVISION USING LS-VPATH LS-VPATH-LEN LS-SRC LS-SRC-LEN
    LS-STATS LS-OUT-RC.
*> @paragraph MAIN-ENTRY Invoke csrd_tool_check_doc_buf.
MAIN-ENTRY.
    CALL "csrd_tool_check_doc_buf" USING
        BY REFERENCE LS-VPATH
        BY VALUE SIZE 4 LS-VPATH-LEN
        BY REFERENCE LS-SRC
        BY VALUE SIZE 4 LS-SRC-LEN
        BY REFERENCE LS-STATS
        RETURNING WS-RC
    END-CALL
    MOVE WS-RC TO LS-OUT-RC
    GOBACK.
END PROGRAM CSRDDOCB.

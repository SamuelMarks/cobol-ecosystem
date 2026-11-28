>>SOURCE FORMAT IS FREE
*> @file CSRDLINT.cbl
*> @brief Zero-panic, checked-CALL, and 72-column COBOL static linter for
*> cobol-serde library code.
*> @module CSRDLINT
*> @details Provides CLI entry CSRDLINT (bin/csrd-lint) and callable in-memory
*> buffer linter CSRDLNTB.
IDENTIFICATION DIVISION.
PROGRAM-ID. CSRDLINT.
DATA DIVISION.
WORKING-STORAGE SECTION.
*> @record WS-RC Return status from csrd_tool_check_lint_repo.
01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
*> @record WS-STATS 16-byte csrd_lint_stats_t wire counters.
01 WS-STATS.
   *> @field WS-FILES Library files linted.
   05 WS-FILES                          PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-CALLS CALL statements verified.
   05 WS-CALLS                          PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-LINES Fixed/Dual lines checked for <=72 columns.
   05 WS-LINES                          PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-VIOLATIONS Total lint violations detected.
   05 WS-VIOLATIONS                     PIC 9(9) COMP-5 VALUE 0.
*> @subprogram CSRDLINT Run zero-panic & 72-col lint across repository.
*> @return Sets RETURN-CODE = 0 when clean, else RETURN-CODE = 1.
*> @errors Sets RETURN-CODE = 1 on STOP RUN, unchecked CALL, or >72-col line.
PROCEDURE DIVISION.
*> @paragraph MAIN-ENTRY Execute repository lint pass.
MAIN-ENTRY.
    CALL "csrd_tool_check_lint_repo" USING BY REFERENCE WS-STATS
        RETURNING WS-RC
    END-CALL
    DISPLAY "[COB-LINT] files=" WS-FILES " calls=" WS-CALLS
        " fixed_lines=" WS-LINES
    END-DISPLAY
    IF WS-RC = 0 AND WS-VIOLATIONS = 0
        DISPLAY "[COB-LINT] PASS: zero panics & 72-col clean." END-DISPLAY
        MOVE 0 TO RETURN-CODE
    ELSE
        DISPLAY "[COB-LINT] FAIL: violations=" WS-VIOLATIONS END-DISPLAY
        MOVE 1 TO RETURN-CODE
    END-IF
    GOBACK.
END PROGRAM CSRDLINT.

*> @module CSRDLNTB
IDENTIFICATION DIVISION.
PROGRAM-ID. CSRDLNTB.
DATA DIVISION.
WORKING-STORAGE SECTION.
*> @record WS-RC Return status from csrd_tool_check_lint_buf.
01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
LINKAGE SECTION.
*> @record LS-VPATH Virtual path buffer.
01 LS-VPATH                             PIC X(256).
*> @record LS-VPATH-LEN Byte length of LS-VPATH.
01 LS-VPATH-LEN                         PIC 9(9) COMP-5.
*> @record LS-SRC COBOL source buffer to lint.
01 LS-SRC                               PIC X(65536).
*> @record LS-SRC-LEN Byte length of LS-SRC.
01 LS-SRC-LEN                           PIC 9(9) COMP-5.
*> @record LS-STATS 16-byte csrd_lint_stats_t accumulator.
01 LS-STATS                             PIC X(16).
*> @record LS-OUT-RC Resulting lint status (0=OK, >0=fail).
01 LS-OUT-RC                            PIC S9(9) COMP-5.
*> @subprogram CSRDLNTB Verify lint rules on in-memory slice.
*> @param [in] LS-VPATH Virtual file path string.
*> @param [in] LS-VPATH-LEN Active byte length of LS-VPATH.
*> @param [in] LS-SRC Source text buffer.
*> @param [in] LS-SRC-LEN Active byte length of LS-SRC.
*> @param [inout] LS-STATS 16-byte csrd_lint_stats_t accumulator.
*> @param [out] LS-OUT-RC Receives 0 when clean, non-zero cobol_serde_error_t on violation.
*> @return Populates LS-STATS and LS-OUT-RC.
*> @errors Sets non-zero LS-OUT-RC on panic, unchecked CALL, or >72c.
PROCEDURE DIVISION USING LS-VPATH LS-VPATH-LEN LS-SRC LS-SRC-LEN
    LS-STATS LS-OUT-RC.
*> @paragraph MAIN-ENTRY Invoke csrd_tool_check_lint_buf.
MAIN-ENTRY.
    CALL "csrd_tool_check_lint_buf" USING
        BY REFERENCE LS-VPATH
        BY VALUE SIZE 4 LS-VPATH-LEN
        BY REFERENCE LS-SRC
        BY VALUE SIZE 4 LS-SRC-LEN
        BY REFERENCE LS-STATS
        RETURNING WS-RC
    END-CALL
    MOVE WS-RC TO LS-OUT-RC
    GOBACK.
END PROGRAM CSRDLNTB.

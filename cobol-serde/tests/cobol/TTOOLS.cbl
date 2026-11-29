>>SOURCE FORMAT IS FREE
*> @file TTOOLS.cbl
*> @module cobol_serde_tests
*> @brief Positive and negative unit test suite for all 6 self-hosted COBOL
*> static analysis and coverage tools (CSRDDOCC, CSRDTYPC, CSRDLINT, CSRDINST,
*> CSRDCOVR, and CSRDCOVC).
*> @subprogram TTOOLS Execute positive and negative tool verification checks.
*> @return Sets RETURN-CODE = 0 and prints PASS: TTOOLS when all assertions pass.
*> @errors Sets RETURN-CODE = 1 if any verifier or coverage assertion fails.
IDENTIFICATION DIVISION.
PROGRAM-ID. TTOOLS.
DATA DIVISION.
WORKING-STORAGE SECTION.
*> @record WS-RC C/COBOL tool return status.
01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
*> @record WS-OUT-RC Callable verifier output return code.
01 WS-OUT-RC                            PIC S9(9) COMP-5 VALUE 0.
*> @record WS-VPATH-LEN Virtual path byte length.
01 WS-VPATH-LEN                         PIC 9(9) COMP-5 VALUE 0.
*> @record WS-SRC-LEN Source text byte length.
01 WS-SRC-LEN                           PIC 9(9) COMP-5 VALUE 0.
*> @record WS-OUT-CAP Output source capacity (65536).
01 WS-OUT-CAP                           PIC 9(9) COMP-5 VALUE 65536.
*> @record WS-OUT-LEN Instrumented source output length.
01 WS-OUT-LEN                           PIC 9(9) COMP-5 VALUE 0.
*> @record WS-NEXT-ID Probe ID counter.
01 WS-NEXT-ID                           PIC 9(9) COMP-5 VALUE 1.
*> @record WS-TSV-CAP TSV capacity (65536).
01 WS-TSV-CAP                           PIC 9(9) COMP-5 VALUE 65536.
*> @record WS-TSV-LEN TSV active length.
01 WS-TSV-LEN                           PIC 9(9) COMP-5 VALUE 0.
*> @record WS-FAILS Accumulated failure count.
01 WS-FAILS                             PIC 9(9) COMP-5 VALUE 0.
*> @record WS-EMPTY Null-terminated empty C string.
01 WS-EMPTY                             PIC X(2) VALUE LOW-VALUES.
*> @record WS-DEF-DIR1 Default coverage parent directory for CBL_CREATE_DIR.
01 WS-DEF-DIR1                          PIC X(32)
   VALUE "build-cov" & X"00".
*> @record WS-DEF-DIR2 Default instrumented source directory for CBL_CREATE_DIR.
01 WS-DEF-DIR2                          PIC X(32)
   VALUE "build-cov/cobol-inst" & X"00".
*> @record WS-BAD-MAN Null-terminated missing manifest path.
01 WS-BAD-MAN                           PIC X(48)
   VALUE "build-cov/csrd_missing_manifest_999.lst" & X"00".
*> @record WS-TINY-MAN Null-terminated tiny manifest path.
01 WS-TINY-MAN                          PIC X(48)
   VALUE "build-cov/csrd_ttools_tiny.lst" & X"00".
*> @record WS-TINY-PRB Null-terminated temp probes TSV path.
01 WS-TINY-PRB                          PIC X(48)
   VALUE "build-cov/csrd_ttools_probes.tsv" & X"00".
*> @record WS-TINY-DAT Null-terminated temp hits data path.
01 WS-TINY-DAT                          PIC X(48)
   VALUE "build-cov/csrd_ttools_hits.bin" & X"00".
*> @record WS-TINY-FIX Null-terminated temporary tiny fixture path.
01 WS-TINY-FIX                          PIC X(48)
   VALUE "tools/csrd_tiny_fixture.cbl" & X"00".
*> @record WS-TINY-INST Null-terminated temporary instrumented fixture path.
01 WS-TINY-INST                         PIC X(64)
   VALUE "build-cov/cobol-inst/tools_csrd_tiny_fixture.cbl" & X"00".
*> @record WS-VPATH Virtual path buffer for in-memory checks.
01 WS-VPATH                             PIC X(256) VALUE SPACES.
*> @record WS-SRC Source text buffer (65536 bytes).
01 WS-SRC                               PIC X(65536) VALUE SPACES.
*> @record WS-OUT-SRC Instrumented output buffer (65536 bytes).
01 WS-OUT-SRC                           PIC X(65536) VALUE SPACES.
*> @record WS-TSV Probe TSV buffer (65536 bytes).
01 WS-TSV                               PIC X(65536) VALUE SPACES.
*> @record WS-DOC-STATS 52-byte csrd_doc_stats_t buffer.
01 WS-DOC-STATS                         PIC X(52) VALUE LOW-VALUES.
*> @record WS-TYP-STATS 16-byte csrd_type_stats_t buffer.
01 WS-TYP-STATS                         PIC X(16) VALUE LOW-VALUES.
*> @record WS-LNT-STATS 16-byte csrd_lint_stats_t buffer.
01 WS-LNT-STATS                         PIC X(16) VALUE LOW-VALUES.
*> @record WS-INS-STATS 16-byte csrd_inst_stats_t buffer.
01 WS-INS-STATS                         PIC X(16) VALUE LOW-VALUES.
*> @record WS-COV-STATS 28-byte csrd_cov_stats_t buffer.
01 WS-COV-STATS                         PIC X(28) VALUE LOW-VALUES.
*> @record WS-PID6 6-digit probe ID string for CSRDCOVR.
01 WS-PID6                              PIC X(6) VALUE "000001".
PROCEDURE DIVISION.
*> @paragraph MAIN-ENTRY Run CLI pass/fail, buffer verifiers, and coverage cycle.
MAIN-ENTRY.
    CALL "csrd_tool_set_quiet" USING BY VALUE 1 RETURNING WS-RC
    END-CALL

    PERFORM TEST-CLI-PASS-PATHS
    PERFORM TEST-CLI-FAIL-PATHS
    PERFORM TEST-BUFFER-SUBPROGRAMS
    PERFORM TEST-COV-TOOL-CYCLE

    CALL "csrd_tool_set_manifest" USING BY REFERENCE WS-EMPTY
        RETURNING WS-RC
    END-CALL
    CALL "csrd_cov_set_paths" USING BY VALUE 0
        BY VALUE 0 RETURNING WS-RC
    END-CALL
    CALL "csrd_tool_set_quiet" USING BY VALUE 0 RETURNING WS-RC
    END-CALL

    IF WS-FAILS > 0
        DISPLAY "FAIL: TTOOLS FAILS=" WS-FAILS END-DISPLAY
        MOVE 1 TO RETURN-CODE
    ELSE
        DISPLAY "PASS: TTOOLS" END-DISPLAY
        MOVE 0 TO RETURN-CODE
    END-IF
    GOBACK.

*> @paragraph TEST-CLI-PASS-PATHS Verify 0 exit status on clean repository.
TEST-CLI-PASS-PATHS.
    CALL "csrd_tool_set_manifest" USING BY REFERENCE WS-EMPTY
        RETURNING WS-RC
    END-CALL
    CALL "CSRDDOCC" END-CALL
    IF RETURN-CODE NOT = 0
        ADD 1 TO WS-FAILS END-ADD
    END-IF
    CALL "CSRDTYPC" END-CALL
    IF RETURN-CODE NOT = 0
        ADD 1 TO WS-FAILS END-ADD
    END-IF
    CALL "CSRDLINT" END-CALL
    IF RETURN-CODE NOT = 0
        ADD 1 TO WS-FAILS END-ADD
    END-IF.

*> @paragraph TEST-CLI-FAIL-PATHS Verify 1 exit status on missing manifest.
TEST-CLI-FAIL-PATHS.
    CALL "csrd_tool_set_manifest" USING BY REFERENCE WS-BAD-MAN
        RETURNING WS-RC
    END-CALL
    CALL "CSRDDOCC" END-CALL
    IF RETURN-CODE NOT = 1
        ADD 1 TO WS-FAILS END-ADD
    END-IF
    CALL "CSRDTYPC" END-CALL
    IF RETURN-CODE NOT = 1
        ADD 1 TO WS-FAILS END-ADD
    END-IF
    CALL "CSRDLINT" END-CALL
    IF RETURN-CODE NOT = 1
        ADD 1 TO WS-FAILS END-ADD
    END-IF
    CALL "CSRDINST" END-CALL
    IF RETURN-CODE NOT = 1
        ADD 1 TO WS-FAILS END-ADD
    END-IF.

*> @paragraph TEST-BUFFER-SUBPROGRAMS Exercise CSRDDOCB, CSRDTYPB, CSRDLNTB, CSRDINSB.
TEST-BUFFER-SUBPROGRAMS.
    MOVE "cobol/free/bad.cbl" TO WS-VPATH
    MOVE 18 TO WS-VPATH-LEN
    MOVE "IDENTIFICATION DIVISION." & X"0A"
        & "PROGRAM-ID. BADP." & X"0A"
        & "DATA DIVISION." & X"0A"
        & "LINKAGE SECTION." & X"0A"
        & "01 LS-X PIC X(4)." & X"0A"
        & "PROCEDURE DIVISION USING LS-X." & X"0A"
        & "MAIN-P." & X"0A"
        & "    STOP RUN." & X"0A"
        & "END PROGRAM BADP." & X"0A"
        TO WS-SRC
    MOVE 159 TO WS-SRC-LEN
    MOVE LOW-VALUES TO WS-DOC-STATS
    CALL "CSRDDOCB" USING WS-VPATH WS-VPATH-LEN WS-SRC
        WS-SRC-LEN WS-DOC-STATS WS-OUT-RC
    END-CALL
    IF WS-OUT-RC = 0
        ADD 1 TO WS-FAILS END-ADD
    END-IF

    MOVE LOW-VALUES TO WS-TYP-STATS
    CALL "CSRDTYPB" USING WS-VPATH WS-VPATH-LEN WS-SRC
        WS-SRC-LEN WS-TYP-STATS WS-OUT-RC
    END-CALL
    IF WS-OUT-RC = 0
        ADD 1 TO WS-FAILS END-ADD
    END-IF

    MOVE LOW-VALUES TO WS-LNT-STATS
    CALL "CSRDLNTB" USING WS-VPATH WS-VPATH-LEN WS-SRC
        WS-SRC-LEN WS-LNT-STATS WS-OUT-RC
    END-CALL
    IF WS-OUT-RC = 0
        ADD 1 TO WS-FAILS END-ADD
    END-IF

    MOVE LOW-VALUES TO WS-INS-STATS
    MOVE 1 TO WS-NEXT-ID
    MOVE 0 TO WS-TSV-LEN
    CALL "CSRDINSB" USING WS-VPATH WS-VPATH-LEN WS-SRC
        WS-SRC-LEN WS-OUT-SRC WS-OUT-CAP WS-OUT-LEN WS-NEXT-ID
        WS-TSV WS-TSV-CAP WS-TSV-LEN WS-INS-STATS WS-OUT-RC
    END-CALL
    IF WS-OUT-RC NOT = 0 OR WS-OUT-LEN = 0 OR WS-TSV-LEN = 0
        ADD 1 TO WS-FAILS END-ADD
    END-IF.

*> @paragraph TEST-COV-TOOL-CYCLE Exercise CSRDINST, CSRDCOVR, CSRDCOVB, CSRDCOVC.
TEST-COV-TOOL-CYCLE.
    CALL "CBL_CREATE_DIR" USING WS-DEF-DIR1 RETURNING WS-RC END-CALL
    CALL "CBL_CREATE_DIR" USING WS-DEF-DIR2 RETURNING WS-RC END-CALL
    CALL "remove" USING BY REFERENCE WS-TINY-DAT RETURNING WS-RC END-CALL
    CALL "csrd_test_write_tiny_manifest" USING
        BY REFERENCE WS-TINY-MAN RETURNING WS-RC
    END-CALL
    CALL "csrd_tool_set_manifest" USING BY REFERENCE WS-TINY-MAN
        RETURNING WS-RC
    END-CALL
    CALL "csrd_cov_set_paths" USING BY REFERENCE WS-TINY-PRB
        BY REFERENCE WS-TINY-DAT RETURNING WS-RC
    END-CALL

    CALL "CSRDINST" END-CALL
    IF RETURN-CODE NOT = 0
        ADD 1 TO WS-FAILS END-ADD
    END-IF

    CALL "CSRDCOVC" END-CALL
    IF RETURN-CODE NOT = 1
        ADD 1 TO WS-FAILS END-ADD
    END-IF

    MOVE "000001" TO WS-PID6
    CALL "CSRDCOVR" USING WS-PID6 END-CALL
    MOVE "000002" TO WS-PID6
    CALL "CSRDCOVR" USING WS-PID6 END-CALL
    MOVE "000003" TO WS-PID6
    CALL "CSRDCOVR" USING WS-PID6 END-CALL
    MOVE "000004" TO WS-PID6
    CALL "CSRDCOVR" USING WS-PID6 END-CALL
    MOVE "000005" TO WS-PID6
    CALL "CSRDCOVR" USING WS-PID6 END-CALL
    MOVE "000006" TO WS-PID6
    CALL "CSRDCOVR" USING WS-PID6 END-CALL
    MOVE "000007" TO WS-PID6
    CALL "CSRDCOVR" USING WS-PID6 END-CALL

    CALL "CSRDCOVB" USING WS-COV-STATS WS-OUT-RC END-CALL
    IF WS-OUT-RC NOT = 0
        ADD 1 TO WS-FAILS END-ADD
    END-IF
    CALL "CSRDCOVC" END-CALL
    IF RETURN-CODE NOT = 0
        ADD 1 TO WS-FAILS END-ADD
    END-IF

    CALL "remove" USING BY REFERENCE WS-TINY-FIX RETURNING WS-RC END-CALL
    CALL "remove" USING BY REFERENCE WS-TINY-INST RETURNING WS-RC END-CALL
    CALL "remove" USING BY REFERENCE WS-TINY-MAN RETURNING WS-RC END-CALL
    CALL "remove" USING BY REFERENCE WS-TINY-PRB RETURNING WS-RC END-CALL
    CALL "remove" USING BY REFERENCE WS-TINY-DAT RETURNING WS-RC END-CALL.
END PROGRAM TTOOLS.

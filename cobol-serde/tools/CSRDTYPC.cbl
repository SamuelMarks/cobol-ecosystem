>>SOURCE FORMAT IS FREE
*> @file CSRDTYPC.cbl
*> @brief Strong-typing static verifier for 8-byte handle magic tags,
*> pointerless Era-I/II copybooks, and unified CSRD-ERROR discipline.
*> @module CSRDTYPC
*> @details Provides CLI entry CSRDTYPC (bin/csrd-type-check) and callable
*> in-memory buffer verifier CSRDTYPB.
IDENTIFICATION DIVISION.
PROGRAM-ID. CSRDTYPC.
DATA DIVISION.
WORKING-STORAGE SECTION.
*> @record WS-RC Return status from csrd_tool_check_type_repo.
01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
*> @record WS-STATS 16-byte csrd_type_stats_t wire counters.
01 WS-STATS.
   *> @field WS-HANDLES Public handle/envelope records verified.
   05 WS-HANDLES                        PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-COPYBOOKS Era-I/Era-II copybooks verified.
   05 WS-COPYBOOKS                      PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-SUBPROGS SDK subprograms verified.
   05 WS-SUBPROGS                       PIC 9(9) COMP-5 VALUE 0.
   *> @field WS-VIOLATIONS Strong-typing violations detected.
   05 WS-VIOLATIONS                     PIC 9(9) COMP-5 VALUE 0.
*> @subprogram CSRDTYPC Verify strong-typing discipline across repository.
*> @return Sets RETURN-CODE = 0 when valid, else RETURN-CODE = 1.
*> @errors Sets RETURN-CODE = 1 on missing tag, Era-I/II pointer, or error arg.
PROCEDURE DIVISION.
*> @paragraph MAIN-ENTRY Run repository strong-typing check.
MAIN-ENTRY.
    CALL "csrd_tool_check_type_repo" USING BY REFERENCE WS-STATS
        RETURNING WS-RC
    END-CALL
    DISPLAY "[COB-TYPE] handles=" WS-HANDLES
        " era12_copybooks=" WS-COPYBOOKS
        " sdk_subprogs=" WS-SUBPROGS
    END-DISPLAY
    IF WS-RC = 0 AND WS-VIOLATIONS = 0
        DISPLAY "[COB-TYPE] PASS: 100% strong-typing verified." END-DISPLAY
        MOVE 0 TO RETURN-CODE
    ELSE
        DISPLAY "[COB-TYPE] FAIL: violations=" WS-VIOLATIONS END-DISPLAY
        MOVE 1 TO RETURN-CODE
    END-IF
    GOBACK.
END PROGRAM CSRDTYPC.

*> @module CSRDTYPB
IDENTIFICATION DIVISION.
PROGRAM-ID. CSRDTYPB.
DATA DIVISION.
WORKING-STORAGE SECTION.
*> @record WS-RC Return status from csrd_tool_check_type_buf.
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
*> @record LS-STATS 16-byte csrd_type_stats_t accumulator.
01 LS-STATS                             PIC X(16).
*> @record LS-OUT-RC Resulting verifier status (0=OK, >0=fail).
01 LS-OUT-RC                            PIC S9(9) COMP-5.
*> @subprogram CSRDTYPB Verify strong-typing on memory slice.
*> @param [in] LS-VPATH Virtual file path string.
*> @param [in] LS-VPATH-LEN Active byte length of LS-VPATH.
*> @param [in] LS-SRC Source text buffer.
*> @param [in] LS-SRC-LEN Active byte length of LS-SRC.
*> @param [inout] LS-STATS 16-byte csrd_type_stats_t accumulator.
*> @param [out] LS-OUT-RC Receives 0 when valid, non-zero cobol_serde_error_t on violation.
*> @return Populates LS-STATS and LS-OUT-RC.
*> @errors Sets non-zero LS-OUT-RC on any strong-typing violation.
PROCEDURE DIVISION USING LS-VPATH LS-VPATH-LEN LS-SRC LS-SRC-LEN
    LS-STATS LS-OUT-RC.
*> @paragraph MAIN-ENTRY Invoke csrd_tool_check_type_buf.
MAIN-ENTRY.
    CALL "csrd_tool_check_type_buf" USING
        BY REFERENCE LS-VPATH
        BY VALUE SIZE 4 LS-VPATH-LEN
        BY REFERENCE LS-SRC
        BY VALUE SIZE 4 LS-SRC-LEN
        BY REFERENCE LS-STATS
        RETURNING WS-RC
    END-CALL
    MOVE WS-RC TO LS-OUT-RC
    GOBACK.
END PROGRAM CSRDTYPB.

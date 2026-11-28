>>SOURCE FORMAT IS FREE
*> @file CSRDCOVR.cbl
*> @brief Runtime COBOL coverage hit recorder invoked by CSRDINST-instrumented
*> function, line, and branch probes.
*> @module CSRDCOVR
*> @details Delegates 6-digit probe hits to csrd_cov_hit_str so hits persist
*> atomically across test processes.
IDENTIFICATION DIVISION.
PROGRAM-ID. CSRDCOVR.
DATA DIVISION.
WORKING-STORAGE SECTION.
*> @record WS-RC Return status from csrd_cov_hit_str.
01 WS-RC                                PIC S9(9) COMP-5 VALUE 0.
LINKAGE SECTION.
*> @record LS-PROBE-ID 6-digit ASCII probe identifier ("000001").
01 LS-PROBE-ID                          PIC X(6).
*> @subprogram CSRDCOVR Record runtime execution of LS-PROBE-ID.
*> @param [in] LS-PROBE-ID 6-digit ASCII decimal probe identifier.
*> @return Persists newly-seen probe ID via csrd_cov_hit_str.
*> @errors Never panics; ignores I/O status to preserve caller semantics.
PROCEDURE DIVISION USING LS-PROBE-ID.
*> @paragraph MAIN-ENTRY Forward LS-PROBE-ID to C89 hit recorder.
MAIN-ENTRY.
    CALL "csrd_cov_hit_str" USING BY REFERENCE LS-PROBE-ID
        RETURNING WS-RC
    END-CALL
    GOBACK.
END PROGRAM CSRDCOVR.

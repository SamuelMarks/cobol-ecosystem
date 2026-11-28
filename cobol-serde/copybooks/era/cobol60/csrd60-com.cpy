000100* @file csrd60-com.cpy
000200* @module cobol_serde_era60
000300* @brief CODASYL COBOL-60 (April 1960) COMMON ledger record and
000400* level-88 status definitions using PICTURE IS and USAGE DISPLAY.
000500* @record CSRD60-REC COBOL-60 16-byte fixed DISPLAY ledger record.
000600 01  CSRD60-REC.
000700* @field CSRD60-ID 4-digit account number.
000800     02 CSRD60-ID                 PICTURE IS 9(4) VALUE 1960.
000900* @field CSRD60-NAME 10-character account holder name.
001000     02 CSRD60-NAME               PICTURE IS X(10)
001100                                  VALUE "GRACE     ".
001200* @field CSRD60-STAT 2-character account status code.
001300     02 CSRD60-STAT               PICTURE IS X(2) VALUE "OK".
001400* @field CSRD60-STAT-OK Active account condition.
001500        88 CSRD60-STAT-OK         VALUE IS "OK".
001600* @field CSRD60-STAT-HOLD Held account condition.
001700        88 CSRD60-STAT-HOLD       VALUE IS "HD".

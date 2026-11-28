      * @file csrd74.cpy
      * @module cobol_serde_era74
      * @brief ANS X3.23-1974 (COBOL-74) Copybook exercising COMP-3
      * financial ledger fields and OCCURS 1 TO 4 DEPENDING ON.
      * @record CSRD74-LEDGER COBOL-74 COMP-3 financial ledger record.
       01  CSRD74-LEDGER.
      * @field CSRD74-ACCT 6-char account code.
           05 CSRD74-ACCT               PIC X(6) VALUE "A-1974".
      * @field CSRD74-AMT Packed BCD COMP-3 signed balance (5 bytes).
           05 CSRD74-AMT                PIC S9(7)V99 COMP-3
                                        VALUE +1250.75.
      * @record CSRD74-ODO-TBL Variable-length ODO tag table.
       01  CSRD74-ODO-TBL.
      * @field CSRD74-CNT Active tag count (1..4).
           05 CSRD74-CNT                PIC 9(2) VALUE 02.
      * @field CSRD74-TAG Variable-length OCCURS DEPENDING ON tags.
           05 CSRD74-TAG                PIC X(4)
              OCCURS 1 TO 4 TIMES DEPENDING ON CSRD74-CNT.

      * @file csrd85.cpy
      * @module cobol_serde_era85
      * @brief ANS X3.23-1985 (COBOL-85) Copybook with level-88 status
      * conditions and OCCURS batch invoice records.
      * @record CSRD85-BATCH COBOL-85 2-row batch invoice table.
       01  CSRD85-BATCH.
      * @field CSRD85-ROW Batch invoice row entry.
           05 CSRD85-ROW OCCURS 2 TIMES.
      * @field CSRD85-INV-ID 4-digit invoice ID.
              10 CSRD85-INV-ID          PIC 9(4).
      * @field CSRD85-STAT 1-char invoice status.
              10 CSRD85-STAT            PIC X(1).
      * @field CSRD85-PAID Paid invoice condition.
                 88 CSRD85-PAID         VALUE "P".
      * @field CSRD85-VOID Voided invoice condition.
                 88 CSRD85-VOID         VALUE "V".

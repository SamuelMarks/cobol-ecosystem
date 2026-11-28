      * @file csrd65-com.cpy
      * @module cobol_serde_era65
      * @brief CODASYL COBOL-65 Copybook exercising OCCURS ... TIMES
      * INDEXED BY for batch JSON & SQL IN (...) / multi-row INSERT.
      * @record CSRD65-BATCH COBOL-65 indexed batch scalar/record table.
       01  CSRD65-BATCH.
      * @field CSRD65-CODES 3-element code table indexed by CSRD65-IDX.
           05 CSRD65-CODES OCCURS 3 TIMES INDEXED BY CSRD65-IDX.
      * @field CSRD65-TAG 4-character scalar tag.
              10 CSRD65-TAG             PIC X(4).

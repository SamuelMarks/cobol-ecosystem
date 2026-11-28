      * @file csrd61-com.cpy
      * @module cobol_serde_era61
      * @brief CODASYL COBOL-61 (1961 Revised) record with REDEFINES
      * overlays for multi-format JSON, Enum, and SQL serde.
      * @record CSRD61-UNION COBOL-61 12-byte REDEFINES union record.
       01  CSRD61-UNION.
      * @field CSRD61-RAW Raw 12-byte character view.
           05 CSRD61-RAW                PIC X(12) VALUE "1961HOPPER A".
      * @field CSRD61-STRUCT Structured overlay via COBOL-61 REDEFINES.
           05 CSRD61-STRUCT REDEFINES CSRD61-RAW.
      * @field CSRD61-YEAR 4-digit revision year.
              10 CSRD61-YEAR            PIC 9(4).
      * @field CSRD61-AUTHOR 7-character author field.
              10 CSRD61-AUTHOR          PIC X(7).
      * @field CSRD61-GRADE 1-character grade enum ('A' or 'B').
              10 CSRD61-GRADE           PIC X(1).
      * @field CSRD61-GRADE-A Grade A condition.
                 88 CSRD61-GRADE-A      VALUE "A".
      * @field CSRD61-GRADE-B Grade B condition.
                 88 CSRD61-GRADE-B      VALUE "B".

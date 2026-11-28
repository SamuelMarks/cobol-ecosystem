      * @file csrd68.cpy
      * @module cobol_serde_era68
      * @brief ANS X3.23-1968 (COBOL-68) Copybook with 77 items and
      * ASCENDING KEY table for SEARCH ALL binary lookup + serde.
      * @record CSRD68-TBL-SIZE Elementary 77 table capacity constant.
       77  CSRD68-TBL-SIZE              PIC 9(2) VALUE 03.
      * @record CSRD68-DICT Sorted status dictionary for SEARCH ALL.
       01  CSRD68-DICT.
      * @field CSRD68-ENTRY Sorted dictionary rows with ASCENDING KEY.
           05 CSRD68-ENTRY OCCURS 3 TIMES
              ASCENDING KEY IS CSRD68-KEY
              INDEXED BY CSRD68-KIDX.
      * @field CSRD68-KEY 2-char sorted status key.
              10 CSRD68-KEY             PIC X(2).
      * @field CSRD68-DESC 8-char status label.
              10 CSRD68-DESC            PIC X(8).

      * @file csrd61x-com.cpy
      * @module cobol_serde_era61x
      * @brief CODASYL COBOL-61 Extended (1962) Copybook exercising
      * level-66 RENAMES ... THRU ... span aliases.
      * @record CSRD61X-ITEM COBOL-61 Extended 14-byte item record.
       01  CSRD61X-ITEM.
      * @field CSRD61X-CODE 4-digit item code.
           05 CSRD61X-CODE              PIC 9(4) VALUE 1962.
      * @field CSRD61X-TAG 8-character item tag.
           05 CSRD61X-TAG               PIC X(8) VALUE "EXTENDED".
      * @field CSRD61X-MODE 2-character item mode.
           05 CSRD61X-MODE              PIC X(2) VALUE "RW".
      * @field CSRD61X-KEY-SPAN Level-66 RENAMES spanning CODE..TAG.
       66  CSRD61X-KEY-SPAN RENAMES CSRD61X-CODE THRU CSRD61X-TAG.

*> @file csrd2023.cpy
*> @module cobol_serde_era2023
*> @brief ISO/IEC 1989:2023 (COBOL-2023) Copybook exercising conditional
*> >>DEFINE / >>IF compilation, PIC U UTF-8 storage, and native JSON records.

>>DEFINE CSRD-ENABLE-2023 AS 1
>>IF CSRD-ENABLE-2023 = 1
>>IF CSRD-NATIVE-PIC-U IS DEFINED
*> @record CSRD2023-UTF8-ITEM COBOL-2023 PIC U native UTF-8 item.
01 CSRD2023-UTF8-ITEM                   PIC U(10) VALUE "COBOL-2023".
>>ELSE
*> @record CSRD2023-UTF8-ITEM COBOL-2023 RFC 3629 validated UTF-8 item.
01 CSRD2023-UTF8-ITEM                   PIC X(10) VALUE "COBOL-2023".
>>END-IF

*> @record CSRD2023-EVENT Record shared between ISO JSON GENERATE & cobol-serde.
01 CSRD2023-EVENT.
   *> @field EVT-ID 4-digit event identifier.
   05 EVT-ID                            PIC 9(4) VALUE 2023.
   *> @field EVT-KIND 6-char event kind with level-88 domain.
   05 EVT-KIND                          PIC X(6) VALUE "COMMIT".
      *> @field EVT-IS-COMMIT Commit event.
      88 EVT-IS-COMMIT                  VALUE "COMMIT".
      *> @field EVT-IS-REVERT Revert event.
      88 EVT-IS-REVERT                  VALUE "REVERT".
>>END-IF

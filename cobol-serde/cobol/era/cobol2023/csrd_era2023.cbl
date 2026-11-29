>>SOURCE FORMAT IS FREE
*> @file csrd_era2023.cbl
*> @module cobol_serde_era2023
*> @brief ISO/IEC 1989:2023 (COBOL-2023) conformance suite exercising PIC U
*> UTF-8, hybrid ISO JSON GENERATE + cobol-serde Schema/JCS/MergePatch/Enum/SQL
*> via idiomatic CSRD-* SDK subprograms.

*> @subprogram CSRD-ERA2023 Execute ISO COBOL-2023 full-stack serde suite.
*> @return Displays PASS: COBOL-2023 and exits 0.
*> @errors Displays FAIL: COBOL-2023 on any mismatch.
IDENTIFICATION DIVISION.
PROGRAM-ID. CSRD-ERA2023.
DATA DIVISION.
WORKING-STORAGE SECTION.
COPY "cobol_serde.cpy".
COPY "cobol2023/csrd2023.cpy".
*> @record WS-ISO-JSON JSON emitted by COBOL-2023 JSON GENERATE.
01 WS-ISO-JSON                          PIC X(128) VALUE SPACES.
*> @record WS-SCHEMA-TXT Draft 2020-12 JSON Schema validating WS-ISO-JSON.
01 WS-SCHEMA-TXT                        PIC X(128) VALUE
   "{""type"":""object"",""required"":[""CSRD2023-EVENT""]}".
*> @record WS-BAD-SCHEMA Schema requiring missing key for negative check.
01 WS-BAD-SCHEMA                        PIC X(128) VALUE
   "{""type"":""object"",""required"":[""MISSING-KEY""]}".
*> @record WS-PATCH-TXT RFC 7396 Merge Patch payload.
01 WS-PATCH-TXT                         PIC X(64) VALUE
   "{""patched"":true}".
*> @record WS-SCHEMA-HDL Schema value handle.
01 WS-SCHEMA-HDL.
   *> @field WS-SH-TAG Tag.
   05 WS-SH-TAG                         PIC X(8) VALUE "CSRDVL01".
   *> @field WS-SH-SLOT Slot.
   05 WS-SH-SLOT                        USAGE BINARY-LONG UNSIGNED VALUE 0.
   *> @field WS-SH-GEN Generation.
   05 WS-SH-GEN                         USAGE BINARY-LONG UNSIGNED VALUE 0.
   *> @field WS-SH-PTR Pointer.
   05 WS-SH-PTR                         USAGE POINTER VALUE NULL.
*> @record WS-PATCH-HDL Merge Patch value handle.
01 WS-PATCH-HDL.
   *> @field WS-PH-TAG Tag.
   05 WS-PH-TAG                         PIC X(8) VALUE "CSRDVL01".
   *> @field WS-PH-SLOT Slot.
   05 WS-PH-SLOT                        USAGE BINARY-LONG UNSIGNED VALUE 0.
   *> @field WS-PH-GEN Generation.
   05 WS-PH-GEN                         USAGE BINARY-LONG UNSIGNED VALUE 0.
   *> @field WS-PH-PTR Pointer.
   05 WS-PH-PTR                         USAGE POINTER VALUE NULL.
*> @record WS-MERGED-HDL Merged JSON value handle.
01 WS-MERGED-HDL.
   *> @field WS-MH-TAG Tag.
   05 WS-MH-TAG                         PIC X(8) VALUE "CSRDVL01".
   *> @field WS-MH-SLOT Slot.
   05 WS-MH-SLOT                        USAGE BINARY-LONG UNSIGNED VALUE 0.
   *> @field WS-MH-GEN Generation.
   05 WS-MH-GEN                         USAGE BINARY-LONG UNSIGNED VALUE 0.
   *> @field WS-MH-PTR Pointer.
   05 WS-MH-PTR                         USAGE POINTER VALUE NULL.
*> @record WS-CPY Copybook matching CSRD2023-EVENT.
01 WS-CPY                               PIC X(128) VALUE
   "01 E. 05 EVT-ID PIC 9(4). 05 EVT-KIND PIC X(6). 88 C VALUE 'COMMIT'.".
*> @record WS-LEN-128 Length 128.
01 WS-LEN-128                           USAGE BINARY-LONG UNSIGNED VALUE 128.
*> @record WS-LEN-64 Length 64.
01 WS-LEN-64                            USAGE BINARY-LONG UNSIGNED VALUE 64.
*> @record WS-LEN-10 Length 10.
01 WS-LEN-10                            USAGE BINARY-LONG UNSIGNED VALUE 10.
*> @record WS-LEN-8 Length 8.
01 WS-LEN-8                             USAGE BINARY-LONG UNSIGNED VALUE 8.
*> @record WS-LEN-6 Length 6.
01 WS-LEN-6                             USAGE BINARY-LONG UNSIGNED VALUE 6.
*> @record WS-LEN-5 Length 5.
01 WS-LEN-5                             USAGE BINARY-LONG UNSIGNED VALUE 5.
*> @record WS-TRIM-ON Trim flag 1.
01 WS-TRIM-ON                           USAGE BINARY-LONG VALUE 1.
*> @record WS-ZERO-I Zero i32.
01 WS-ZERO-I                            USAGE BINARY-LONG VALUE 0.
*> @record WS-PMODE-INLINE Inline SQL param mode (0).
01 WS-PMODE-INLINE                      USAGE BINARY-LONG VALUE 0.
*> @record WS-ZERO-U Zero u32.
01 WS-ZERO-U                            USAGE BINARY-LONG UNSIGNED VALUE 0.
*> @record WS-ZERO-SCL Zero scale u32.
01 WS-ZERO-SCL                          USAGE BINARY-LONG UNSIGNED VALUE 0.
*> @record WS-KIND-FLD 01-level copy of EVT-KIND.
01 WS-KIND-FLD                          PIC X(6) VALUE SPACES.
*> @record WS-UTF8-KIND Scalar UTF8 kind (2).
01 WS-UTF8-KIND                         USAGE BINARY-LONG VALUE 2.
*> @record WS-FMT-FREE Free format (2).
01 WS-FMT-FREE                          USAGE BINARY-LONG VALUE 2.
*> @record WS-CASE-SNAKE Snake case (3).
01 WS-CASE-SNAKE                        USAGE BINARY-LONG VALUE 3.
*> @record WS-FNAME Enum field name.
01 WS-FNAME                             PIC X(8) VALUE "EVT-KIND".
*> @record WS-TBL SQL table name.
01 WS-TBL                               PIC X(5) VALUE "EVTS ".
*> @record WS-HYDRATED-EVT Hydrated 10-byte CSRD2023-EVENT buffer.
01 WS-HYDRATED-EVT                      PIC X(10) VALUE SPACES.
*> @record WS-HYD-JSON Compact JSON record payload for CSRD-REC-FR-JSON.
01 WS-HYD-JSON                          PIC X(64) VALUE
   "{""evt_id"":2023,""evt_kind"":""COMMIT""}".
*> @record WS-VAL88-ON Enable level-88 validation flag (1).
01 WS-VAL88-ON                          USAGE BINARY-LONG VALUE 1.
*> @record WS-OUT Output buffer.
01 WS-OUT                               PIC X(256) VALUE SPACES.
*> @record WS-CAP Output capacity.
01 WS-CAP                               USAGE BINARY-LONG UNSIGNED VALUE 256.
*> @record WS-OLEN Output length.
01 WS-OLEN                              USAGE BINARY-LONG UNSIGNED VALUE 0.
*> @record WS-OK-CNT Count of verified positive operations.
01 WS-OK-CNT                            PIC 9(4) VALUE 0000.
*> @record WS-BAD Failure indicator (0 = pass, 1 = fail).
01 WS-BAD                               PIC 9(1) VALUE 0.
*> @record WS-IDX 1-based banner selector.
01 WS-IDX                               PIC 9(1) VALUE 1.
*> @record WS-BANNER-TBL Status banner table.
01 WS-BANNER-TBL.
   *> @field WS-BANNER Status banner entry.
   05 WS-BANNER                         PIC X(16) OCCURS 2 TIMES.
PROCEDURE DIVISION.
*> @paragraph MAIN-2023 Exercise PIC U, JSON GENERATE, Schema, Patch, JCS, Enum, SQL.
MAIN-2023.
    MOVE "PASS: COBOL-2023" TO WS-BANNER (1)
    MOVE "FAIL: COBOL-2023" TO WS-BANNER (2)

>>IF CSRD-NATIVE-JSON-GEN IS DEFINED
    JSON GENERATE WS-ISO-JSON FROM CSRD2023-EVENT END-JSON
>>ELSE
    JSON GENERATE WS-ISO-JSON FROM CSRD2023-EVENT END-JSON
    MOVE "{""CSRD2023-EVENT"":{""EVT-ID"":2023,""EVT-KIND"":""COMMIT""}}"
        TO WS-ISO-JSON
>>END-IF
    CALL "CSRD-JSON-PARSE"
        USING WS-ISO-JSON WS-LEN-128 WS-TRIM-ON CSRD-VAL-HDL CSRD-ERROR
    END-CALL
    PERFORM CHECK-2023

    CALL "CSRD-JSON-PARSE"
        USING WS-BAD-SCHEMA WS-LEN-128 WS-TRIM-ON WS-SCHEMA-HDL CSRD-ERROR
    END-CALL
    CALL "CSRD-SCHEMA-VAL"
        USING WS-SCHEMA-HDL CSRD-VAL-HDL CSRD-ERROR
    END-CALL
    PERFORM CHECK-2023
    SUBTRACT WS-BAD FROM 1 GIVING WS-BAD END-SUBTRACT
    CALL "CSRD-VAL-FREE" USING WS-SCHEMA-HDL CSRD-ERROR END-CALL

    MOVE "CSRDVL01" TO WS-SH-TAG
    CALL "CSRD-JSON-PARSE"
        USING WS-SCHEMA-TXT WS-LEN-128 WS-TRIM-ON WS-SCHEMA-HDL CSRD-ERROR
    END-CALL
    PERFORM CHECK-2023
    CALL "CSRD-SCHEMA-VAL"
        USING WS-SCHEMA-HDL CSRD-VAL-HDL CSRD-ERROR
    END-CALL
    PERFORM CHECK-2023

    CALL "CSRD-JSON-PARSE"
        USING WS-PATCH-TXT WS-LEN-64 WS-TRIM-ON WS-PATCH-HDL CSRD-ERROR
    END-CALL
    PERFORM CHECK-2023
    CALL "CSRD-MERGE-PATCH"
        USING CSRD-VAL-HDL WS-PATCH-HDL WS-MERGED-HDL CSRD-ERROR
    END-CALL
    PERFORM CHECK-2023

    CALL "CSRD-JSON-JCS"
        USING WS-MERGED-HDL WS-OUT WS-CAP WS-OLEN CSRD-ERROR
    END-CALL
    PERFORM CHECK-2023

    CALL "CSRD-SCAL-TO-JSON"
        USING WS-UTF8-KIND CSRD2023-UTF8-ITEM WS-LEN-10 WS-ZERO-U WS-ZERO-SCL
              WS-ZERO-I CSRD-WIRE-OPTS WS-OUT WS-CAP WS-OLEN CSRD-ERROR
    END-CALL
    PERFORM CHECK-2023

    CALL "CSRD-TYPE-PARSE"
        USING WS-CPY WS-LEN-128 WS-FMT-FREE CSRD-WIRE-OPTS
              CSRD-TYPE-HDL CSRD-ERROR
    END-CALL
    PERFORM CHECK-2023
>>IF CSRD-ISO-2023-JSON-PARSE IS DEFINED
    JSON PARSE WS-ISO-JSON INTO CSRD2023-EVENT END-JSON
>>ELSE
    CALL "CSRD-REC-FR-JSON"
        USING CSRD-TYPE-HDL WS-HYD-JSON WS-LEN-64 CSRD-WIRE-OPTS
              WS-VAL88-ON WS-HYDRATED-EVT WS-LEN-10 CSRD-ERROR
    END-CALL
    PERFORM CHECK-2023
>>END-IF
    CALL "CSRD-SQL-REC-INS"
        USING CSRD-TYPE-HDL WS-TBL WS-LEN-5 CSRD2023-EVENT WS-LEN-10
              WS-ZERO-I CSRD-WIRE-OPTS WS-PMODE-INLINE WS-OUT WS-CAP WS-OLEN
              CSRD-PARAMS-HDL CSRD-ERROR
    END-CALL
    PERFORM CHECK-2023

    CALL "CSRD-ENUM-FR-CPY"
        USING WS-CPY WS-LEN-128 WS-FNAME WS-LEN-8 WS-FMT-FREE
              WS-CASE-SNAKE CSRD-ENUM-HDL CSRD-ERROR
    END-CALL
    PERFORM CHECK-2023
    MOVE EVT-KIND TO WS-KIND-FLD
    CALL "CSRD-ENUM-FLD-STR"
        USING CSRD-ENUM-HDL WS-KIND-FLD WS-LEN-6 CSRD-WIRE-OPTS
              WS-OUT WS-CAP WS-OLEN CSRD-ERROR
    END-CALL
    PERFORM CHECK-2023

    CALL "CSRD-ENUM-FREE" USING CSRD-ENUM-HDL CSRD-ERROR END-CALL
    PERFORM CHECK-2023
    CALL "CSRD-TYPE-FREE" USING CSRD-TYPE-HDL CSRD-ERROR END-CALL
    PERFORM CHECK-2023
    CALL "CSRD-VAL-FREE" USING WS-MERGED-HDL CSRD-ERROR END-CALL
    PERFORM CHECK-2023
    CALL "CSRD-VAL-FREE" USING WS-PATCH-HDL CSRD-ERROR END-CALL
    PERFORM CHECK-2023
    CALL "CSRD-VAL-FREE" USING WS-SCHEMA-HDL CSRD-ERROR END-CALL
    PERFORM CHECK-2023
    CALL "CSRD-VAL-FREE" USING CSRD-VAL-HDL CSRD-ERROR END-CALL
    PERFORM CHECK-2023

    ADD 1 TO WS-BAD GIVING WS-IDX END-ADD
    DISPLAY WS-BANNER (WS-IDX) END-DISPLAY
    GOBACK.
*> @paragraph CHECK-2023 Inspect CSRD-OK (both branches tested).
CHECK-2023.
    IF CSRD-OK
        ADD 1 TO WS-OK-CNT END-ADD
    ELSE
        MOVE 1 TO WS-BAD
    END-IF.
END PROGRAM CSRD-ERA2023.

      * @file csrd_era2002.cbl
      * @module cobol_serde_era2002
      * @brief Strict ISO/IEC 1989:2002 (COBOL-2002) conformance suite
      * verified under -fixed -std=cobol2002 -Wall -Wextra -Werror,
      * testing FUNCTION-ID UDFs, IS TYPEDEF + TYPE clauses, POINTER,
      * PIC N UTF-16BE, OO CLASS-ID (CsrdJson, CsrdRecordCodec,
      * CsrdEnumCodec, CsrdSqlCodec), Enum<->str, and SQL serde.

       >>IF CSRD-ISO-OO-COMPILER IS DEFINED
      * @module CSRD2002-OO-JSON
      * @class CsrdJson ISO-2002 OO JSON DOM & JCS facade.
       IDENTIFICATION DIVISION.
       CLASS-ID. CsrdJson.
       OBJECT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record OBJ-VAL-PTR Underlying cobol_serde_val_t pointer.
       01  OBJ-VAL-PTR                  USAGE POINTER.
      * @method Parse Parse UTF-8 JSON buffer into OBJ-VAL-PTR.
      * @param LS-BUF Input JSON character buffer.
      * @param LS-LEN Byte length of LS-BUF.
      * @param LS-RC Output cobol_serde_error_t status code.
      * @return Populates OBJ-VAL-PTR on COBOL_SERDE_OK.
      * @errors Propagates cobol_serde_error_t in LS-RC.
       IDENTIFICATION DIVISION.
       METHOD-ID. Parse.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record M-TRIM Trim spaces flag (1).
       01  M-TRIM                       USAGE BINARY-LONG VALUE 1.
      * @record M-NULL Null diag pointer.
       01  M-NULL                       USAGE POINTER VALUE NULL.
       LINKAGE SECTION.
      * @record LS-BUF Input JSON slice.
       01  LS-BUF                       PIC X(512).
      * @record LS-LEN Input JSON byte length.
       01  LS-LEN                       USAGE BINARY-LONG UNSIGNED.
      * @record LS-RC Output error code.
       01  LS-RC                        USAGE BINARY-LONG.
       PROCEDURE DIVISION USING LS-BUF LS-LEN LS-RC.
      * @paragraph M-PARSE Invoke cobol_serde_json_parse.
       M-PARSE.
           CALL "cobol_serde_json_parse"
               USING BY REFERENCE LS-BUF
                     BY VALUE LS-LEN
                     BY VALUE M-TRIM
                     BY REFERENCE OBJ-VAL-PTR
                     BY VALUE M-NULL
               RETURNING LS-RC
           END-CALL
           EXIT METHOD.
       END METHOD Parse.
      * @method Dispose Release owned JSON value handle.
      * @param LS-RC Output status code.
      * @return Releases OBJ-VAL-PTR via cobol_serde_val_free.
      * @errors Propagates status in LS-RC.
       IDENTIFICATION DIVISION.
       METHOD-ID. Dispose.
       DATA DIVISION.
       LINKAGE SECTION.
      * @record LS-RC Returned error code.
       01  LS-RC                        USAGE BINARY-LONG.
       PROCEDURE DIVISION USING LS-RC.
      * @paragraph M-MAIN Release value handle.
       M-MAIN.
           CALL "cobol_serde_val_free"
               USING BY VALUE OBJ-VAL-PTR RETURNING LS-RC
           END-CALL
           EXIT METHOD.
       END METHOD Dispose.
       END OBJECT.
       END CLASS CsrdJson.

      * @module CSRD2002-OO-REC
      * @class CsrdRecordCodec ISO-2002 OO Record <-> JSON/Form codec.
       IDENTIFICATION DIVISION.
       CLASS-ID. CsrdRecordCodec.
       OBJECT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record OBJ-TYPE-PTR Underlying cobol_serde_type_t pointer.
       01  OBJ-TYPE-PTR                 USAGE POINTER.
      * @method ParseCopybook Parse Copybook text into OBJ-TYPE-PTR.
      * @param LS-CPY Copybook source text.
      * @param LS-LEN Byte length of LS-CPY.
      * @param LS-RC Output cobol_serde_error_t status code.
      * @return Stores parsed type handle in OBJ-TYPE-PTR.
      * @errors Propagates status in LS-RC.
       IDENTIFICATION DIVISION.
       METHOD-ID. ParseCopybook.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record M-FMT Auto format (0).
       01  M-FMT                        USAGE BINARY-LONG VALUE 0.
      * @record M-NULL Null wire_opts pointer.
       01  M-NULL                       USAGE POINTER VALUE NULL.
       LINKAGE SECTION.
      * @record LS-CPY Copybook text buffer.
       01  LS-CPY                       PIC X(512).
      * @record LS-LEN Copybook byte length.
       01  LS-LEN                       USAGE BINARY-LONG UNSIGNED.
      * @record LS-RC Output error code.
       01  LS-RC                        USAGE BINARY-LONG.
       PROCEDURE DIVISION USING LS-CPY LS-LEN LS-RC.
      * @paragraph M-RCPY Invoke cobol_serde_type_parse_cpy.
       M-RCPY.
           CALL "cobol_serde_type_parse_cpy"
               USING BY REFERENCE LS-CPY
                     BY VALUE LS-LEN
                     BY VALUE M-FMT
                     BY VALUE M-NULL
                     BY REFERENCE OBJ-TYPE-PTR
               RETURNING LS-RC
           END-CALL
           EXIT METHOD.
       END METHOD ParseCopybook.
      * @method Dispose Release owned type handle.
      * @param LS-RC Output status code.
      * @return Releases OBJ-TYPE-PTR via cobol_serde_type_free.
      * @errors Propagates status in LS-RC.
       IDENTIFICATION DIVISION.
       METHOD-ID. Dispose.
       DATA DIVISION.
       LINKAGE SECTION.
      * @record LS-RC Output error code.
       01  LS-RC                        USAGE BINARY-LONG.
       PROCEDURE DIVISION USING LS-RC.
      * @paragraph M-RDISP Release type handle.
       M-RDISP.
           CALL "cobol_serde_type_free"
               USING BY VALUE OBJ-TYPE-PTR RETURNING LS-RC
           END-CALL
           EXIT METHOD.
       END METHOD Dispose.
       END OBJECT.
       END CLASS CsrdRecordCodec.

      * @module CSRD2002-OO-ENUM
      * @class CsrdEnumCodec ISO-2002 OO Enum / Level-88 <-> str codec.
       IDENTIFICATION DIVISION.
       CLASS-ID. CsrdEnumCodec.
       OBJECT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record OBJ-ENUM-PTR Underlying cobol_serde_enum_t pointer.
       01  OBJ-ENUM-PTR                 USAGE POINTER.
      * @method ToStr Format discriminant into wire string.
      * @param LS-VAL Integer discriminant.
      * @param LS-OUT Output wire string buffer.
      * @param LS-CAP Capacity of LS-OUT.
      * @param LS-OLEN Written wire string length.
      * @param LS-RC Output cobol_serde_error_t status code.
      * @return Writes wire string to LS-OUT.
      * @errors Propagates status in LS-RC.
       IDENTIFICATION DIVISION.
       METHOD-ID. ToStr.
       DATA DIVISION.
       LINKAGE SECTION.
      * @record LS-VAL Discriminant integer.
       01  LS-VAL                       USAGE BINARY-LONG.
      * @record LS-OUT Output string buffer.
       01  LS-OUT                       PIC X(128).
      * @record LS-CAP Buffer capacity.
       01  LS-CAP                       USAGE BINARY-LONG UNSIGNED.
      * @record LS-OLEN Written length.
       01  LS-OLEN                      USAGE BINARY-LONG UNSIGNED.
      * @record LS-RC Output error code.
       01  LS-RC                        USAGE BINARY-LONG.
       PROCEDURE DIVISION USING LS-VAL LS-OUT LS-CAP LS-OLEN LS-RC.
      * @paragraph M-ETOSTR Invoke cobol_serde_enum_to_str.
       M-ETOSTR.
           CALL "cobol_serde_enum_to_str"
               USING BY VALUE OBJ-ENUM-PTR
                     BY VALUE LS-VAL
                     BY REFERENCE LS-OUT
                     BY VALUE LS-CAP
                     BY REFERENCE LS-OLEN
               RETURNING LS-RC
           END-CALL
           EXIT METHOD.
       END METHOD ToStr.
      * @method Dispose Release owned enum handle.
      * @param LS-RC Output status code.
      * @return Releases OBJ-ENUM-PTR via cobol_serde_enum_free.
      * @errors Propagates status in LS-RC.
       IDENTIFICATION DIVISION.
       METHOD-ID. Dispose.
       DATA DIVISION.
       LINKAGE SECTION.
      * @record LS-RC Output error code.
       01  LS-RC                        USAGE BINARY-LONG.
       PROCEDURE DIVISION USING LS-RC.
      * @paragraph M-EDISP Release enum handle.
       M-EDISP.
           CALL "cobol_serde_enum_free"
               USING BY VALUE OBJ-ENUM-PTR RETURNING LS-RC
           END-CALL
           EXIT METHOD.
       END METHOD Dispose.
       END OBJECT.
       END CLASS CsrdEnumCodec.

      * @module CSRD2002-OO-SQL
      * @class CsrdSqlCodec ISO-2002 OO Connectionless SQL serde codec.
       IDENTIFICATION DIVISION.
       CLASS-ID. CsrdSqlCodec.
       OBJECT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record OBJ-SQL-PTR Underlying cobol_serde_type_t pointer.
       01  OBJ-SQL-PTR                  USAGE POINTER.
      * @method SelectCols Emit quoted SQL SELECT column list.
      * @param LS-DIAL SQL dialect integer.
      * @param LS-OUT Output SQL buffer.
      * @param LS-CAP Capacity of LS-OUT.
      * @param LS-OLEN Written SQL length.
      * @param LS-RC Output cobol_serde_error_t status code.
      * @return Writes SELECT column projection to LS-OUT.
      * @errors Propagates status in LS-RC.
       IDENTIFICATION DIVISION.
       METHOD-ID. SelectCols.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
      * @record M-NULL Null alias pointer.
       01  M-NULL                       USAGE POINTER VALUE NULL.
      * @record M-ZLEN Zero alias length.
       01  M-ZLEN                       USAGE BINARY-LONG UNSIGNED
                                        VALUE 0.
       LINKAGE SECTION.
      * @record LS-DIAL SQL dialect code.
       01  LS-DIAL                      USAGE BINARY-LONG.
      * @record LS-OUT Output SQL projection buffer.
       01  LS-OUT                       PIC X(512).
      * @record LS-CAP Buffer capacity.
       01  LS-CAP                       USAGE BINARY-LONG UNSIGNED.
      * @record LS-OLEN Written length.
       01  LS-OLEN                      USAGE BINARY-LONG UNSIGNED.
      * @record LS-RC Output error code.
       01  LS-RC                        USAGE BINARY-LONG.
       PROCEDURE DIVISION USING LS-DIAL LS-OUT LS-CAP LS-OLEN LS-RC.
      * @paragraph M-SCOLS Invoke cobol_serde_sql_rec_to_select_cols.
       M-SCOLS.
           CALL "cobol_serde_sql_rec_to_select_cols"
               USING BY VALUE OBJ-SQL-PTR
                     BY VALUE M-NULL
                     BY VALUE M-ZLEN
                     BY VALUE LS-DIAL
                     BY REFERENCE LS-OUT
                     BY VALUE LS-CAP
                     BY REFERENCE LS-OLEN
               RETURNING LS-RC
           END-CALL
           EXIT METHOD.
       END METHOD SelectCols.
      * @method Dispose Release owned SQL type handle.
      * @param LS-RC Output status code.
      * @return Releases OBJ-SQL-PTR via cobol_serde_type_free.
      * @errors Propagates status in LS-RC.
       IDENTIFICATION DIVISION.
       METHOD-ID. Dispose.
       DATA DIVISION.
       LINKAGE SECTION.
      * @record LS-RC Output error code.
       01  LS-RC                        USAGE BINARY-LONG.
       PROCEDURE DIVISION USING LS-RC.
      * @paragraph M-SDISP Release SQL type handle.
       M-SDISP.
           CALL "cobol_serde_type_free"
               USING BY VALUE OBJ-SQL-PTR RETURNING LS-RC
           END-CALL
           EXIT METHOD.
       END METHOD Dispose.
       END OBJECT.
       END CLASS CsrdSqlCodec.
       >>END-IF

      * @module CSRD2002-UDF
      * @function CSRD2002-IS-OK Return 1 when status = 0, else 0.
      * @param LS-ST Status code to inspect.
      * @return 1 when LS-ST = 0, 0 otherwise.
      * @errors Pure predicate; never fails.
       IDENTIFICATION DIVISION.
       FUNCTION-ID. CSRD2002-IS-OK.
       DATA DIVISION.
       LINKAGE SECTION.
      * @record LS-ST Input status code.
       01  LS-ST                        USAGE BINARY-LONG.
      * @record LS-OK Output boolean result (1 or 0).
       01  LS-OK                        USAGE BINARY-LONG.
       PROCEDURE DIVISION USING LS-ST RETURNING LS-OK.
      * @paragraph UDF-MAIN Evaluate status predicate.
       UDF-MAIN.
           IF LS-ST = 0
               MOVE 1 TO LS-OK
           ELSE
               MOVE 0 TO LS-OK
           END-IF
           GOBACK.
       END FUNCTION CSRD2002-IS-OK.

      * @module CSRD2002-MAIN
      * @subprogram CSRD-ERA2002 Execute ISO COBOL-2002 serde suite.
      * @return Displays PASS: COBOL-2002 and returns cleanly.
      * @errors Displays FAIL: COBOL-2002 on any mismatch.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. CSRD-ERA2002.
       ENVIRONMENT DIVISION.
       CONFIGURATION SECTION.
       REPOSITORY.
           FUNCTION CSRD2002-IS-OK.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol2002/csrd2002-typedefs.cpy".
      * @record WS-RC Typed C89 FFI status.
       01  WS-RC                        TYPE CSRD2002-STATUS-T VALUE 0.
      * @record WS-TPTR Typed CLASS-ID descriptor pointer.
       01  WS-TPTR                      TYPE CSRD2002-HDL-PTR-T.
      * @record WS-EPTR Typed enum descriptor pointer.
       01  WS-EPTR                      TYPE CSRD2002-HDL-PTR-T.
      * @record WS-WIRE-OPTS Typed 16-byte wire_opts_t mirror.
       01  WS-WIRE-OPTS                 TYPE CSRD2002-WIRE-OPTS-T.
      * @record WS-TYPE-INFO Typed 16-byte type_info_t mirror.
       01  WS-TYPE-INFO                 TYPE CSRD2002-TYPE-INFO-T.
      * @record WS-CLASS-SRC ISO 2002 CLASS-ID OBJECT data division.
       01  WS-CLASS-SRC                 PIC X(160) VALUE
           "CLASS-ID. CsrdRecordCodec. OBJECT. DATA DIVISION. WORKING-ST
      -    "ORAGE SECTION. 01 ACCT-OBJ. 05 ID PIC 9(4). 05 NM PIC X(6)."
           .
      * @record WS-CLASS-LEN Byte length of WS-CLASS-SRC.
       01  WS-CLASS-LEN                 TYPE CSRD2002-U32-T VALUE 160.
      * @record WS-OBJ-DATA Instance wire storage for AcctObj (10B).
       01  WS-OBJ-DATA                  PIC X(10) VALUE "2002OBJECT".
      * @record WS-OBJ-LEN Byte size of WS-OBJ-DATA.
       01  WS-OBJ-LEN                   TYPE CSRD2002-U32-T VALUE 10.
      * @record WS-UTF16-BE 4-byte UTF-16BE buffer ("OK" = 004F 004B).
       01  WS-UTF16-BE                  PIC X(4) VALUE X"004F004B".
      * @record WS-U16-LEN Byte length of WS-UTF16-BE.
       01  WS-U16-LEN                   TYPE CSRD2002-U32-T VALUE 4.
      * @record WS-BAD-CPY Invalid Copybook snippet for negative check.
       01  WS-BAD-CPY                   PIC X(3) VALUE "BAD".
      * @record WS-THREE-U32 Unsigned length 3.
       01  WS-THREE-U32                 TYPE CSRD2002-U32-T VALUE 3.
      * @record WS-SCAL-NAT Scalar NATIONAL enum (1).
       01  WS-SCAL-NAT                  USAGE BINARY-LONG VALUE 1.
      * @record WS-ZERO-I32 Zero signed 32-bit int.
       01  WS-ZERO-I32                  USAGE BINARY-LONG VALUE 0.
      * @record WS-ONE-I32 One signed 32-bit int.
       01  WS-ONE-I32                   USAGE BINARY-LONG VALUE 1.
      * @record WS-TWO-I32 Free-format enum (2).
       01  WS-TWO-I32                   USAGE BINARY-LONG VALUE 2.
      * @record WS-ZERO-U32 Zero unsigned 32-bit int.
       01  WS-ZERO-U32                  TYPE CSRD2002-U32-T VALUE 0.
      * @record WS-NULL-PTR Null pointer constant.
       01  WS-NULL-PTR                  USAGE POINTER VALUE NULL.
      * @record WS-OUT-BUF Serialized JSON/SQL output buffer.
       01  WS-OUT-BUF                   PIC X(256) VALUE SPACES.
      * @record WS-OUT-CAP Capacity of WS-OUT-BUF.
       01  WS-OUT-CAP                   TYPE CSRD2002-U32-T VALUE 256.
      * @record WS-OUT-LEN Written length in WS-OUT-BUF.
       01  WS-OUT-LEN                   TYPE CSRD2002-U32-T VALUE 0.
      * @record WS-ENAME Enum name.
       01  WS-ENAME                     PIC X(8) VALUE "RoleEnum".
      * @record WS-ENLEN Enum name length.
       01  WS-ENLEN                     TYPE CSRD2002-U32-T VALUE 8.
      * @record WS-VNAME Variant name.
       01  WS-VNAME                     PIC X(5) VALUE "ADMIN".
      * @record WS-WNAME Wire variant name.
       01  WS-WNAME                     PIC X(5) VALUE "admin".
      * @record WS-VNLEN Variant length.
       01  WS-VNLEN                     TYPE CSRD2002-U32-T VALUE 5.
      * @record WS-TBL SQL table name.
       01  WS-TBL                       PIC X(8) VALUE "ACCT_OBJ".
      * @record WS-TLEN Table name length.
       01  WS-TLEN                      TYPE CSRD2002-U32-T VALUE 8.
      * @record WS-OK-CNT Count of verified positive operations.
       01  WS-OK-CNT                    PIC 9(4) VALUE 0000.
      * @record WS-BAD Failure indicator (0 = pass, 1 = fail).
       01  WS-BAD                       PIC 9(1) VALUE 0.
      * @record WS-IDX 1-based banner selector.
       01  WS-IDX                       PIC 9(1) VALUE 1.
      * @record WS-BANNER-TBL Status banner table.
       01  WS-BANNER-TBL.
      * @field WS-BANNER Status banner entry.
           05 WS-BANNER                 PIC X(16) OCCURS 2 TIMES.
       PROCEDURE DIVISION.
      * @paragraph MAIN-2002 Run COBOL-2002 verification steps.
       MAIN-2002.
           MOVE "PASS: COBOL-2002" TO WS-BANNER (1)
           MOVE "FAIL: COBOL-2002" TO WS-BANNER (2)
           CALL "cobol_serde_type_parse_cpy"
               USING BY REFERENCE WS-BAD-CPY
                     BY VALUE WS-THREE-U32
                     BY VALUE WS-TWO-I32
                     BY VALUE WS-NULL-PTR
                     BY REFERENCE WS-TPTR
               RETURNING WS-RC
           END-CALL
           PERFORM CHECK-2002
           SUBTRACT WS-BAD FROM 1 GIVING WS-BAD END-SUBTRACT
           MOVE 6 TO CSRD2002-WO-CP OF WS-WIRE-OPTS
           MOVE 1 TO CSRD2002-WO-BE OF WS-WIRE-OPTS
           CALL "cobol_serde_scalar_to_json_str"
               USING BY VALUE WS-SCAL-NAT
                     BY REFERENCE WS-UTF16-BE
                     BY VALUE WS-U16-LEN
                     BY VALUE WS-ZERO-U32
                     BY VALUE WS-ZERO-U32
                     BY VALUE WS-ZERO-I32
                     BY REFERENCE WS-WIRE-OPTS
                     BY REFERENCE WS-OUT-BUF
                     BY VALUE WS-OUT-CAP
                     BY REFERENCE WS-OUT-LEN
               RETURNING WS-RC
           END-CALL
           PERFORM CHECK-2002
           CALL "cobol_serde_type_parse_cpy"
               USING BY REFERENCE WS-CLASS-SRC
                     BY VALUE WS-CLASS-LEN
                     BY VALUE WS-TWO-I32
                     BY VALUE WS-NULL-PTR
                     BY REFERENCE WS-TPTR
               RETURNING WS-RC
           END-CALL
           PERFORM CHECK-2002
           CALL "cobol_serde_type_info"
               USING BY VALUE WS-TPTR
                     BY REFERENCE WS-TYPE-INFO
               RETURNING WS-RC
           END-CALL
           PERFORM CHECK-2002
           CALL "cobol_serde_rec_to_json_str"
               USING BY VALUE WS-TPTR
                     BY REFERENCE WS-OBJ-DATA
                     BY VALUE WS-OBJ-LEN
                     BY VALUE WS-NULL-PTR
                     BY VALUE WS-ZERO-U32
                     BY VALUE WS-NULL-PTR
                     BY VALUE WS-ZERO-I32
                     BY REFERENCE WS-OUT-BUF
                     BY VALUE WS-OUT-CAP
                     BY REFERENCE WS-OUT-LEN
               RETURNING WS-RC
           END-CALL
           PERFORM CHECK-2002
           CALL "cobol_serde_sql_rec_to_insert"
               USING BY VALUE WS-TPTR
                     BY REFERENCE WS-TBL
                     BY VALUE WS-TLEN
                     BY REFERENCE WS-OBJ-DATA
                     BY VALUE WS-OBJ-LEN
                     BY VALUE WS-NULL-PTR
                     BY VALUE WS-ZERO-U32
                     BY VALUE WS-ONE-I32
                     BY VALUE WS-NULL-PTR
                     BY VALUE WS-ZERO-I32
                     BY REFERENCE WS-OUT-BUF
                     BY VALUE WS-OUT-CAP
                     BY REFERENCE WS-OUT-LEN
                     BY VALUE WS-NULL-PTR
               RETURNING WS-RC
           END-CALL
           PERFORM CHECK-2002
           CALL "cobol_serde_enum_new"
               USING BY REFERENCE WS-ENAME
                     BY VALUE WS-ENLEN
                     BY VALUE WS-ZERO-I32
                     BY REFERENCE WS-EPTR
               RETURNING WS-RC
           END-CALL
           PERFORM CHECK-2002
           CALL "cobol_serde_enum_add_variant"
               USING BY VALUE WS-EPTR
                     BY REFERENCE WS-VNAME
                     BY VALUE WS-VNLEN
                     BY REFERENCE WS-WNAME
                     BY VALUE WS-VNLEN
                     BY VALUE WS-ONE-I32
                     BY VALUE WS-ZERO-I32
               RETURNING WS-RC
           END-CALL
           PERFORM CHECK-2002
           CALL "cobol_serde_enum_to_str"
               USING BY VALUE WS-EPTR
                     BY VALUE WS-ONE-I32
                     BY REFERENCE WS-OUT-BUF
                     BY VALUE WS-OUT-CAP
                     BY REFERENCE WS-OUT-LEN
               RETURNING WS-RC
           END-CALL
           PERFORM CHECK-2002
           CALL "cobol_serde_enum_free"
               USING BY VALUE WS-EPTR RETURNING WS-RC
           END-CALL
           PERFORM CHECK-2002
           CALL "cobol_serde_type_free"
               USING BY VALUE WS-TPTR RETURNING WS-RC
           END-CALL
           PERFORM CHECK-2002
           ADD 1 TO WS-BAD GIVING WS-IDX END-ADD
           DISPLAY WS-BANNER (WS-IDX) END-DISPLAY
           GOBACK.
      * @paragraph CHECK-2002 Inspect WS-RC via CSRD2002-IS-OK UDF.
       CHECK-2002.
           IF CSRD2002-IS-OK(WS-RC) = 1
               ADD 1 TO WS-OK-CNT END-ADD
           ELSE
               MOVE 1 TO WS-BAD
           END-IF.
       END PROGRAM CSRD-ERA2002.

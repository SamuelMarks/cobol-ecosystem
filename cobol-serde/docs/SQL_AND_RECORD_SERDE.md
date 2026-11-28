# Record, Wire-Encoding & Connectionless SQL Serde Guide

This guide covers **Module J** ([`src/cobol_serde_record.c`](../src/cobol_serde_record.c)) and **Module K** ([`src/cobol_serde_sql.c`](../src/cobol_serde_sql.c)): Copybook/`TYPEDEF`/`CLASS-ID`/`DCLGEN` reflection, mainframe numeric & character wire codecs, Record/Array/Form serialization, and connectionless 6-dialect SQL serialization across all 4 data shapes.

---

## 1. Copybook, `TYPEDEF`, `CLASS-ID` & `DCLGEN` Reflection

`cobol_serde_type_parse_cpy` / `CSRD-TYPE-PARSE` parses both **Strict Fixed-80** (`COBOL_SERDE_CPY_FIXED`) and **Free-Format** (`COBOL_SERDE_CPY_FREE`, or `COBOL_SERDE_CPY_AUTO`) COBOL data definitions into an immutable `cobol_serde_type_t` (`CSRD-TYPE-HDL`) descriptor backed by `cdd_type_info`:

- **Standard `01` Records & Nested Groups**: Flattens hierarchical `02`..`49` group and elementary items with exact byte offsets and `OCCURS` strides.
- **ISO-2002 `IS TYPEDEF [STRONG]`**: Recognizes user-defined strong record types (`CSRD-TI-FLAGS` bit `2`).
- **ISO-2002 OO `CLASS-ID ... OBJECT`**: Extracts `OBJECT` instance `WORKING-STORAGE SECTION` fields (`CSRD-TI-FLAGS` bit `4`).
- **IBM Db2 `DCLGEN`**: Parses `EXEC SQL DECLARE <table> TABLE (...) END-EXEC` headers (`CSRD-TI-FLAGS` bit `1`), `49`-level `VARCHAR`/`VARGRAPHIC` (`2`-byte length prefix + data bytes), and optional `cobol_serde_i16_t` (`PIC S9(4) COMP-5`) null-indicator arrays (`-1` = SQL/JSON `NULL`, `0` = non-null).
- **Overlays & Arrays**: Supports `REDEFINES` (preserving primary wire layout without double-counting byte size), `66 ... RENAMES ... THRU ...`, fixed `OCCURS N TIMES`, `OCCURS M TO N TIMES DEPENDING ON`, and attached level-`88` `VALUE` & `THRU` domain rules.

---

## 2. Mainframe Numeric & Character Wire Encodings

All wire conversions are governed by `cobol_serde_wire_opts_t` (`01 CSRD-WIRE-OPTS`):

| Wire Type | COBOL Clause Examples | Wire Representation & Precision Guarantee |
| :--- | :--- | :--- |
| **Packed BCD (`COMP-3`)** | `PIC S9(7)V99 COMP-3`, `PACKED-DECIMAL` | `(digits // 2) + 1` bytes; sign nibbles `0x0C` (`+`), `0x0D` (`-`), `0x0F` (unsigned). Decoded into 38-digit `cobol_serde_decimal_t` and emitted in JSON via `raw_num_str` with **zero IEEE-754 precision loss**. |
| **Zoned Decimal (`DISPLAY`)** | `PIC 9(4)V99`, `PIC S9(5)V99 SIGN LEADING SEPARATE` | 1 byte per digit (`0x30..0x39` in ASCII, `0xF0..0xF9` in EBCDIC) with trailing/leading overpunch (`0xC0`/`0xD0` EBCDIC or `{`/`A..I`/`}`/`J..R` ASCII) or separate `+`/`-` sign byte. |
| **Binary Integer (`COMP`/`COMP-5`)** | `PIC S9(4) COMP`, `PIC S9(9) COMP-5`, `PIC S9(18) COMP-5` | 2, 4, or 8 bytes; big-endian (`COMP` / `big_endian = 1`) or host-native (`COMP-5` / `big_endian = 0`), including scaled binary (`PIC S9(7)V99 COMP`). |
| **Floating-Point (`COMP-1`/`COMP-2`)** | `USAGE COMP-1`, `USAGE COMP-2` | 4-byte float or 8-byte IEEE-754 double. |
| **EBCDIC (`PIC X`)** | `PIC X(n)` with `CSRD-CP-IBM037` / `1047` / `500` / `1140` | Bidirectional transcoding between UTF-8 JSON/SQL and US/Canada (`IBM037`), USS Open Systems (`IBM1047`), International (`IBM500`), and Euro `U+20AC` (`IBM1140`) EBCDIC, trimming trailing `0x40` EBCDIC spaces on read and padding with `0x40` on write. |
| **National UTF-16 (`PIC N`)** | `PIC N(n)`, `USAGE NATIONAL` | Surrogate-validated UTF-16BE (`CSRD-CP-UTF16BE`, z/OS default) or UTF-16LE (`CSRD-CP-UTF16LE`), padded with `U+0020` spaces. |
| **UTF-8 (`PIC U`)** | `PIC U(n)` (COBOL-2023) | Strict RFC 3629 UTF-8 validation (`COBOL_SERDE_ERR_CODEPAGE` on overlongs, surrogates, or `> U+10FFFF`). |

---

## 3. Record, Array, Scalar & Form-Urlencoded Serde

| Shape | JSON / NDJSON APIs | Form / Patch / Schema APIs |
| :--- | :--- | :--- |
| **Single `01` Record / Class** | `cobol_serde_rec_to_json_{val,str}` (`CSRD-REC-TO-JSON`, `CSRD-REC-TO-JVAL`)<br>`cobol_serde_rec_from_json_{val,str}` (`CSRD-REC-FR-JSON`, `CSRD-REC-FR-JVAL`) | `cobol_serde_rec_to_form` (`CSRD-REC-TO-FORM`)<br>`cobol_serde_rec_from_form` (`CSRD-REC-FR-FORM`)<br>`cobol_serde_rec_apply_{merge,json}_patch` (`CSRD-REC-PATCH`)<br>`cobol_serde_type_to_json_schema` |
| **`OCCURS` Array of Records** | `cobol_serde_rec_arr_to_json_{val,str}` (`CSRD-RARR-TO-JSON`)<br>`cobol_serde_rec_arr_from_json_{val,str}` (`CSRD-RARR-FR-JSON`)<br>`cobol_serde_rec_arr_to_ndjson` (`CSRD-RARR-TO-NDJ`)<br>`cobol_serde_rec_arr_from_ndjson` (`CSRD-RARR-FR-NDJ`) | Level-`88` validation enforced across every hydrated row when `validate_88 != 0`. |
| **Standalone Scalar** | `cobol_serde_scalar_to_json_str` (`CSRD-SCAL-TO-JSON`)<br>`cobol_serde_scalar_from_json_str` (`CSRD-SCAL-FR-JSON`) | Supports all 11 `cobol_serde_scalar_kind_t` storage kinds. |
| **`OCCURS` Array of Scalars** | `cobol_serde_scalar_arr_to_json_str` (`CSRD-SARR-TO-JSON`)<br>`cobol_serde_scalar_arr_from_json_str` (`CSRD-SARR-FR-JSON`) | Converts contiguous `elem_stride * elem_count` tables <-> JSON `[...]` arrays. |

---

## 4. Connectionless SQL Serde Across 6 Dialects & 4 Shapes

### 4.1 Dialect Matrix

| Dialect Constant | Identifier Quote | Binary / Hex BLOB | Parameter Styles | Native `UPSERT` Syntax |
| :--- | :---: | :---: | :---: | :--- |
| `COBOL_SERDE_SQL_SQLITE` (`0`) | `"col"` | `X'deadbeef'` | `?`, `:1..:N` | `INSERT INTO ... ON CONFLICT ("pk") DO UPDATE SET ...` |
| `COBOL_SERDE_SQL_POSTGRES` (`1`) | `"col"` | `'\xdeadbeef'` | `$1..$N` | `INSERT INTO ... ON CONFLICT ("pk") DO UPDATE SET ...` |
| `COBOL_SERDE_SQL_MYSQL` (`2`) | `` `col` `` | `X'deadbeef'` | `?` | `INSERT INTO ... ON DUPLICATE KEY UPDATE ...` |
| `COBOL_SERDE_SQL_DB2` (`3`) | `"col"` | `BX'deadbeef'` | `?`, `:1..:N` | `MERGE INTO "tbl" AS T USING (VALUES (...)) ...` |
| `COBOL_SERDE_SQL_ODBC` (`4`) | `[col]` | `0xdeadbeef` | `?` | `MERGE INTO [tbl] AS T USING (VALUES (...)) ...` |
| `COBOL_SERDE_SQL_ANSI` (`5`) | `"col"` | `X'deadbeef'` | `?` | `MERGE INTO "tbl" AS T USING (VALUES (...)) ...` |

### 4.2 Four SQL Data Shapes

1. **Shape 1 — Scalar <-> SQL**:
   - `cobol_serde_sql_scalar_to_literal` (`CSRD-SQL-SCAL-LIT`): Emits SQL-injection-safe single-quote-doubled `'O''Reilly'`, `N'...'`, dialect BLOB hex, exact `COMP-3` decimal `-987.65`, `TRUE`/`FALSE`/`1`/`0`, or `NULL`.
   - `cobol_serde_sql_scalar_from_literal` (`CSRD-SQL-LIT-SCAL`) & `cobol_serde_sql_scalar_from_row` (`CSRD-SQL-ROW-SCAL`): Hydrates SQL literals or `sql_row_t` cells directly into COBOL wire bytes (`*out_is_null = 1` on `NULL`).
2. **Shape 2 — `OCCURS` Scalar Array <-> SQL**:
   - `cobol_serde_sql_scalar_arr_to_in_list` (`CSRD-SQL-SARR-IN`): Emits `('USD', 'EUR', 'JPY')` in inline mode or `($1, $2, $3)` + `cobol_serde_sql_params_t` in parameterized mode.
   - `cobol_serde_sql_scalar_arr_to_pg_array` (`CSRD-SQL-SARR-PGA`) & `from_pg_array` (`CSRD-SQL-PGA-SARR`): Bidirectional `ARRAY['USD', 'EUR']` and PostgreSQL `'{"USD","EUR"}'` (`brace_style = 1`) codecs.
   - `cobol_serde_sql_scalar_arr_from_rowset` (`CSRD-SQL-RSET-SAR`): Extracts a single column across `N` rows of a `sql_rowset_t` into a contiguous `OCCURS` scalar array.
3. **Shape 3 — Single `01` Record <-> SQL**:
   - `cobol_serde_sql_type_to_ddl` (`CSRD-SQL-TO-DDL`) & `cobol_serde_sql_ddl_to_cpy` (`CSRD-SQL-DDL-CPY`): Bidirectional `CREATE TABLE` <-> Copybook / `DCLGEN` synthesis (`CHAR(n)`, `VARCHAR(n)`, `DECIMAL(p,s)`, `SMALLINT`/`INTEGER`/`BIGINT`, `DOUBLE PRECISION`, `BLOB`/`BYTEA`).
   - `cobol_serde_sql_rec_to_{insert,upsert,update,select_cols}` (`CSRD-SQL-REC-INS`, `UPS`, `UPD`, `SEL`).
   - `cobol_serde_sql_rec_to_row` / `from_row` (`CSRD-SQL-REC-ROW` / `CSRD-SQL-ROW-REC`) and `cobol_serde_sql_rec_from_insert_sql` (`CSRD-SQL-INS-REC`).
4. **Shape 4 — `OCCURS` Array of `01` Records <-> SQL**:
   - `cobol_serde_sql_rec_arr_to_insert` (`CSRD-SQL-RARR-INS`): Emits multi-row batch `INSERT INTO "tbl" (...) VALUES (...), (...)` and/or batch `sql_params_t`.
   - `cobol_serde_sql_rec_arr_to_rowset` / `from_rowset` (`CSRD-SQL-RARR-RST` / `CSRD-SQL-RST-RARR`) and `cobol_serde_sql_rec_arr_from_values_sql` (`CSRD-SQL-VALS-RAR`).

---

## 5. Interop Workflow with `../cobol-orm`

Because `cobol_serde_sql_row_t`, `cobol_serde_sql_rowset_t`, and `cobol_serde_sql_params_t` carry zero database-driver headers:

1. **Outbound Write (`COBOL 01 Record -> cobol-orm Prepared Statement`)**:
   Call `cobol_serde_sql_rec_to_insert(..., COBOL_SERDE_SQL_PARAM_QMARK, sql_buf, cap, &sql_len, &params)` -> prepare `sql_buf` in `cobol-orm` -> bind each typed parameter via `cobol_serde_sql_params_get_{type,is_null,i64,f64,decimal,str,blob}` -> execute -> `cobol_serde_sql_params_free(params)`.
2. **Inbound Read (`cobol-orm Result Set -> COBOL OCCURS Table`)**:
   Step rows in `cobol-orm`, populate a `cobol_serde_sql_rowset_t` (`sql_row_set_*` + `sql_rowset_append`), and call `cobol_serde_sql_rec_arr_from_rowset` (`CSRD-SQL-RST-RARR`) to hydrate the entire `OCCURS` Working-Storage table in one call with automatic `COMP-3`, EBCDIC, and level-`88` validation.

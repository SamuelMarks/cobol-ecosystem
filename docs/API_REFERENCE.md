# `cobol-serde` API Reference

This document catalogs 100% of the public **ISO C89 FFI Facade** ([`include/cobol_serde_error.h`](../include/cobol_serde_error.h), [`include/cobol_serde_types.h`](../include/cobol_serde_types.h), [`include/cobol_serde_ffi.h`](../include/cobol_serde_ffi.h)) and the **Idiomatic COBOL SDK** ([`cobol/free/cobol_serde_lib.cbl`](../cobol/free/cobol_serde_lib.cbl), [`cobol/fixed/cobol_serde_lib.cbl`](../cobol/fixed/cobol_serde_lib.cbl)), including the **z/OS `<= 8`-Character External Symbol Alias Table** for all 86 public `CSRD-*` SDK subprograms.

Every C89 function carries `COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD` and returns `cobol_serde_error_t`.

---

## 1. Error, Allocator, String, Codepage & Decimal Primitives

### Error & Allocator Helpers
| C89 Function | Parameters | Summary |
| :--- | :--- | :--- |
| `cobol_serde_keep_err` | `(primary, cleanup)` | Returns `primary` if non-OK, else `cleanup`. |
| `cobol_serde_strerror` | `(err, out_buf, buf_cap, out_len)` | Formats `err` description into space-padded `PIC X` buffer. |
| `cobol_serde_test_set_alloc_fail_after` | `(fail_after)` | Arms deterministic OOM fault-injection countdown (`>= 0`). |
| `cobol_serde_cstr_free` | `(cstr)` | Frees heap C string returned by `cobol_serde_picx_to_cstr`. |

### `PIC X`, UTF-8, UTF-16 & EBCDIC Primitives (`src/cobol_serde_str.c`)
| C89 Function | Parameters | Summary |
| :--- | :--- | :--- |
| `cobol_serde_picx_to_cstr` | `(picx_buf, picx_len, trim_spaces, out_cstr)` | Converts arbitrary-length `PIC X` slice to NUL-terminated heap C string. |
| `cobol_serde_bytes_to_picx` | `(src_bytes, src_len, out_buf, buf_cap, out_len)` | Copies NUL-safe raw bytes into space-padded `PIC X` (`ERR_TRUNCATION` sets `*out_len`). |
| `cobol_serde_cstr_to_picx` | `(src_cstr, out_buf, buf_cap, out_len)` | Copies C string into space-padded `PIC X` buffer. |
| `cobol_serde_utf8_validate` | `(buf, len)` | Validates strict RFC 3629 UTF-8 (`PIC U`) byte sequence. |
| `cobol_serde_transcode_to_utf8` | `(in_bytes, in_len, src_cp, trim_spaces, out_utf8, out_cap, out_len)` | Transcodes `UTF8`/`ASCII`/`IBM037`/`1047`/`500`/`1140`/`UTF16BE`/`UTF16LE` -> UTF-8. |
| `cobol_serde_transcode_from_utf8` | `(in_utf8, in_len, dst_cp, out_bytes, out_cap, out_len)` | Transcodes UTF-8 -> target ASCII/EBCDIC/UTF-16 wire buffer. |
| `cobol_serde_convert_case` | `(in_ident, in_len, style, out_buf, buf_cap, out_len)` | Converts identifier across `camelCase`, `PascalCase`, `snake_case`, `SCREAMING_SNAKE_CASE`, `kebab-case`, `COBOL-HYPHEN-CASE`. |

### 38-Digit Fixed-Point Decimal & Binary Wire Codecs (`src/cobol_serde_decimal.c`)
| C89 Function | Parameters | Summary |
| :--- | :--- | :--- |
| `cobol_serde_decimal_from_str` | `(str, len, out_dec)` | Parses exact decimal string into 44-byte `cobol_serde_decimal_t`. |
| `cobol_serde_decimal_to_str` | `(dec, out_buf, buf_cap, out_len)` | Formats 38-digit decimal to canonical ASCII numeric string. |
| `cobol_serde_decimal_from_i64` | `(val, scale, out_dec)` | Initializes `cobol_serde_decimal_t` from signed 64-bit integer + scale. |
| `cobol_serde_decimal_to_i64` | `(dec, rmode, out_val)` | Rescales to integer and converts to `int64_t` under `rmode`. |
| `cobol_serde_decimal_cmp` | `(a, b, out_cmp)` | Exact mathematical comparison (`-1`, `0`, `+1`) across arbitrary scales. |
| `cobol_serde_decimal_rescale` | `(in_dec, new_scale, rmode, out_dec)` | Rescales decimal using `TRUNCATE`, `HALF_UP`, `HALF_EVEN`, or `ERROR_IF_INEXACT`. |
| `cobol_serde_comp3_pack` | `(dec, total_digits, scale, is_signed, rmode, out_bcd, bcd_cap, out_bytes)` | Packs decimal into `COMP-3` BCD (`0x0C`/`0x0D`/`0x0F` sign nibble). |
| `cobol_serde_comp3_unpack` | `(bcd, bcd_len, scale, out_dec)` | Unpacks `COMP-3` BCD bytes into `cobol_serde_decimal_t`. |
| `cobol_serde_zoned_pack` | `(dec, total_digits, scale, is_signed, sign_mode, cp, rmode, out_zoned, zoned_cap, out_bytes)` | Packs Zoned Decimal (`DISPLAY`) in ASCII or EBCDIC (overpunch/separate, leading/trailing). |
| `cobol_serde_zoned_unpack` | `(zoned, zoned_len, scale, is_signed, sign_mode, cp, out_dec)` | Unpacks ASCII/EBCDIC Zoned Decimal into `cobol_serde_decimal_t`. |
| `cobol_serde_comp_pack_i64` | `(val, byte_width, is_signed, big_endian, out_bytes)` | Packs 2/4/8-byte `COMP` (big-endian) or `COMP-5` (host-native) integer. |
| `cobol_serde_comp_unpack_i64` | `(bytes, byte_width, is_signed, big_endian, out_val)` | Unpacks 2/4/8-byte `COMP` or `COMP-5` integer to `int64_t`. |

---

## 2. C89 FFI Modules A–M (`include/cobol_serde_ffi.h`)

### Module A — JSON Parsing, Diagnostics & Options (`src/cobol_serde_parse.c`)
- `cobol_serde_version(out_buf, buf_cap, out_len)`
- `cobol_serde_json_opts_default(out_opts)`
- `cobol_serde_wire_opts_default(out_opts)`
- `cobol_serde_json_parse(json_buf, json_len, trim_spaces, out_val, out_diag)`
- `cobol_serde_json_parse_opts(json_buf, json_len, trim_spaces, opts, out_val, out_diag)`
- `cobol_serde_json_parse_file(path_buf, path_len, out_val, out_diag)`

### Module B — `JSON_Value` Constructors, Lifecycle & Scalars (`src/cobol_serde_value.c`)
- **Constructors**: `cobol_serde_val_new_{object,array,null,bool,f64,i64,u64,i128,u128,decimal,str,bytes_str}`
- **Lifecycle & Introspection**: `cobol_serde_val_free`, `cobol_serde_obj_free`, `cobol_serde_arr_free`, `cobol_serde_val_deep_copy`, `cobol_serde_val_equals`, `cobol_serde_val_get_type`, `cobol_serde_val_get_location`
- **Extractors & Views**: `cobol_serde_val_get_{bool,f64,i64,u64,i128,u128,decimal,raw_num_str,str,str_len}`, `cobol_serde_val_as_object`, `cobol_serde_val_as_array`, `cobol_serde_obj_to_val`, `cobol_serde_arr_to_val`

### Module C — `JSON_Object` Key-Value & Dot-Path Operations (`src/cobol_serde_object.c`)
- **Inspection**: `cobol_serde_obj_count`, `cobol_serde_obj_name_at`, `cobol_serde_obj_val_at`, `cobol_serde_obj_has`, `cobol_serde_obj_has_type`, `cobol_serde_obj_dothas`
- **Direct Key Accessors**: `cobol_serde_obj_get_{val,obj,arr,str,bool,f64,i64,u64,i128,u128,decimal}` and `cobol_serde_obj_set_{val,null,bool,str,str_raw,f64,i64,u64,i128,u128,decimal}`
- **Dot-Path (`"a.b.c"`) Accessors**: `cobol_serde_obj_dotget_{val,str,i64,f64,bool,decimal}` and `cobol_serde_obj_dotset_{val,null,bool,str,f64,i64,decimal}`
- **Mutation**: `cobol_serde_obj_remove`, `cobol_serde_obj_dotremove`, `cobol_serde_obj_clear`

### Module D — `JSON_Array` Dynamic Collection Operations (`src/cobol_serde_array.c`)
- `cobol_serde_arr_count`
- `cobol_serde_arr_get_{val,obj,arr,str,bool,f64,i64,u64,i128,u128,decimal}`
- `cobol_serde_arr_append_{val,null,bool,str,f64,i64,u64,i128,u128,decimal}`
- `cobol_serde_arr_insert_val`
- `cobol_serde_arr_replace_{val,null,bool,str,f64,i64,decimal}`
- `cobol_serde_arr_remove`, `cobol_serde_arr_clear`

### Module E — JSON Serialization (Compact, Pretty, RFC 8785 JCS) & NDJSON (`src/cobol_serde_json_ser.c`)
- `cobol_serde_json_serialized_size(val, mode, out_bytes)`
- `cobol_serde_json_serialize(val, mode, out_buf, buf_cap, out_len)`
- `cobol_serde_json_serialize_file(val, pretty, path_buf, path_len)`
- `cobol_serde_ndjson_parse_line(line_buf, line_len, out_val)`
- `cobol_serde_ndjson_parse_str(ndjson_buf, ndjson_len, out_arr_val)`
- `cobol_serde_ndjson_serialize(arr, out_buf, buf_cap, out_len)`

### Module F — RFC 6901 Pointer, RFC 9535 JSONPath & RFC 6902 / 7396 Patch (`src/cobol_serde_query_patch.c`)
- `cobol_serde_ptr_escape`, `cobol_serde_ptr_unescape`, `cobol_serde_ptr_get`, `cobol_serde_ptr_set`, `cobol_serde_ptr_remove`
- `cobol_serde_path_get`, `cobol_serde_path_query`
- `cobol_serde_merge_patch`, `cobol_serde_apply_patch`, `cobol_serde_diff_patch`

### Module G — Draft 2020-12 / OpenAPI 3.2 JSON Schema (`src/cobol_serde_schema.c`)
- `cobol_serde_schema_validate(schema_val, instance_val)`
- `cobol_serde_schema_validate_str(schema_json, schema_len, instance_json, instance_len)`
- `cobol_serde_type_to_json_schema(type_hdl, out_buf, buf_cap, out_len)`

### Module H — Non-Blocking Incremental Push Parser (`src/cobol_serde_stream.c`)
- `cobol_serde_push_new`, `cobol_serde_push_feed`, `cobol_serde_push_state`, `cobol_serde_push_finish`, `cobol_serde_push_free`

### Module I — Enum & Level-`88` Condition Serde (`src/cobol_serde_enum.c`)
- `cobol_serde_enum_new`, `cobol_serde_enum_add_variant`, `cobol_serde_enum_add_alias`, `cobol_serde_enum_from_copybook`, `cobol_serde_enum_free`
- `cobol_serde_enum_to_str`, `cobol_serde_enum_from_str`, `cobol_serde_enum_field_to_str`, `cobol_serde_enum_field_from_str`, `cobol_serde_enum_validate_field`
- `cobol_serde_enum_arr_to_json`, `cobol_serde_enum_arr_from_json`

### Module J — Copybook / `01` Record / `TYPEDEF` / `CLASS-ID` <-> JSON, NDJSON & Form (`src/cobol_serde_record.c`)
- `cobol_serde_type_parse_cpy`, `cobol_serde_type_parse_file`, `cobol_serde_type_info`, `cobol_serde_type_validate_88`, `cobol_serde_type_free`
- `cobol_serde_rec_to_json_val`, `cobol_serde_rec_from_json_val`, `cobol_serde_rec_to_json_str`, `cobol_serde_rec_from_json_str`, `cobol_serde_rec_apply_merge_patch`, `cobol_serde_rec_apply_json_patch`
- `cobol_serde_rec_arr_to_json_val`, `cobol_serde_rec_arr_from_json_val`, `cobol_serde_rec_arr_to_json_str`, `cobol_serde_rec_arr_from_json_str`, `cobol_serde_rec_arr_to_ndjson`, `cobol_serde_rec_arr_from_ndjson`
- `cobol_serde_scalar_to_json_str`, `cobol_serde_scalar_from_json_str`, `cobol_serde_scalar_arr_to_json_str`, `cobol_serde_scalar_arr_from_json_str`
- `cobol_serde_rec_to_form`, `cobol_serde_rec_from_form`

### Module K — Connectionless Multi-Dialect SQL Serde (`src/cobol_serde_sql.c`)
- **Scalar & Identifier**: `cobol_serde_sql_quote_ident`, `cobol_serde_sql_scalar_to_literal`, `cobol_serde_sql_scalar_from_literal`, `cobol_serde_sql_scalar_from_row`
- **Array of Scalar**: `cobol_serde_sql_scalar_arr_to_in_list`, `cobol_serde_sql_scalar_arr_to_pg_array`, `cobol_serde_sql_scalar_arr_from_pg_array`, `cobol_serde_sql_scalar_arr_from_rowset`
- **Single Record & DDL**: `cobol_serde_sql_type_to_ddl`, `cobol_serde_sql_ddl_to_cpy`, `cobol_serde_sql_rec_to_insert`, `cobol_serde_sql_rec_to_upsert`, `cobol_serde_sql_rec_to_update`, `cobol_serde_sql_rec_to_select_cols`, `cobol_serde_sql_rec_to_row`, `cobol_serde_sql_rec_from_row`, `cobol_serde_sql_rec_from_insert_sql`
- **Array of Records**: `cobol_serde_sql_rec_arr_to_insert`, `cobol_serde_sql_rec_arr_to_rowset`, `cobol_serde_sql_rec_arr_from_rowset`, `cobol_serde_sql_rec_arr_from_values_sql`
- **`sql_row_t` / `sql_rowset_t` / `sql_params_t`**: `cobol_serde_sql_row_{new,col_count,col_name,set_null,set_i64,set_f64,set_decimal,set_str,set_blob,get_type,get_is_null,get_i64,get_f64,get_decimal,get_str,get_blob,to_json_val,from_json_val,free}`, `cobol_serde_sql_rowset_{new,count,append,at,to_json_val,from_json_val,free}`, `cobol_serde_sql_params_{count,get_type,get_is_null,get_i64,get_f64,get_decimal,get_str,get_blob,free}`

### Module L — Zero-Copy C89 Interop Bridge (`src/cobol_serde_interop.c`)
- `cobol_serde_wrap_raw_json`, `cobol_serde_borrow_raw_json`, `cobol_serde_take_raw_json`
- `cobol_serde_borrow_cdd_type_info`, `cobol_serde_borrow_cdd_enum_info`
- `cobol_serde_slot_from_handle`, `cobol_serde_handle_from_slot`

### Module M — 256-Slot Legacy Registry & `COMMAREA` / `DISPLAY` / `COMMON` Dispatchers (`src/cobol_serde_legacy.c`)
- `cobol_serde_commarea_dispatch(commarea)`
- `cobol_serde_display_dispatch(display_buf)`
- `cobol_serde_comm60_bind(buf, cap)`, `cobol_serde_comm60_exec(void)`
- `cobol_serde_legacy_reset(void)`

---

## 3. COBOL SDK Reference & z/OS `<= 8`-Character External Symbol Alias Table

On z/OS MVS traditional PDS load libraries (`PGMNAME(COMPAT)` without GOFF/PDSE extended names), external CSECT names are restricted to `<= 8` uppercase characters. Use IBM Binder `ALIAS` control statements (or compile-time `ENTRY` / name-map directives) with the canonical 1:1 table below covering **all 86 public `CSRD-*` SDK subprograms**:

| # | COBOL SDK `PROGRAM-ID` | z/OS `<= 8`-Char Alias | `USING` Parameters | Underlying C89 Function |
| :---: | :--- | :---: | :--- | :--- |
| 1 | `CSRD-JSON-PARSE` | `CSJPARSE` | `LS-JSON LS-LEN LS-TRIM LS-VAL-HDL LS-ERR` | `cobol_serde_json_parse` |
| 2 | `CSRD-JSON-PARSE-O` | `CSJPARSO` | `LS-JSON LS-LEN LS-TRIM LS-OPTS LS-VAL-HDL LS-ERR` | `cobol_serde_json_parse_opts` |
| 3 | `CSRD-JSON-SER` | `CSJNSER` | `LS-VAL-HDL LS-MODE LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_json_serialize` |
| 4 | `CSRD-JSON-JCS` | `CSJNJCS` | `LS-VAL-HDL LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_json_serialize` (`JCS`) |
| 5 | `CSRD-NDJ-PARSE` | `CSNDJPRS` | `LS-NDJ LS-LEN LS-ARR-VAL-HDL LS-ERR` | `cobol_serde_ndjson_parse_str` |
| 6 | `CSRD-NDJ-SER` | `CSNDJSER` | `LS-ARR-VAL-HDL LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_ndjson_serialize` |
| 7 | `CSRD-VAL-TYPE` | `CSVLTYPE` | `LS-VAL-HDL LS-OUT-KIND LS-ERR` | `cobol_serde_val_get_type` |
| 8 | `CSRD-VAL-NEW-OBJ` | `CSVLNOBJ` | `LS-VAL-HDL LS-ERR` | `cobol_serde_val_new_object` |
| 9 | `CSRD-VAL-NEW-STR` | `CSVLNSTR` | `LS-STR LS-LEN LS-TRIM LS-VAL-HDL LS-ERR` | `cobol_serde_val_new_str` |
| 10 | `CSRD-VAL-GET-STR` | `CSVLGSTR` | `LS-VAL-HDL LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_val_get_str` |
| 11 | `CSRD-VAL-GET-I64` | `CSVLGI64` | `LS-VAL-HDL LS-OUT-I64 LS-ERR` | `cobol_serde_val_get_i64` |
| 12 | `CSRD-VAL-AS-OBJ` | `CSVLAOBJ` | `LS-VAL-HDL LS-OBJ-HDL LS-ERR` | `cobol_serde_val_as_object` |
| 13 | `CSRD-VAL-AS-ARR` | `CSVLAARR` | `LS-VAL-HDL LS-ARR-HDL LS-ERR` | `cobol_serde_val_as_array` |
| 14 | `CSRD-VAL-FREE` | `CSVLFREE` | `LS-VAL-HDL LS-ERR` | `cobol_serde_val_free` |
| 15 | `CSRD-OBJ-GET-STR` | `CSOBGSTR` | `LS-OBJ-HDL LS-KEY LS-KEY-LEN LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_obj_get_str` |
| 16 | `CSRD-OBJ-SET-STR` | `CSOBSSTR` | `LS-OBJ-HDL LS-KEY LS-KEY-LEN LS-VAL LS-VAL-LEN LS-TRIM LS-ERR` | `cobol_serde_obj_set_str` |
| 17 | `CSRD-OBJ-FREE` | `CSOBFREE` | `LS-OBJ-HDL LS-ERR` | `cobol_serde_obj_free` |
| 18 | `CSRD-ARR-COUNT` | `CSARCNT` | `LS-ARR-HDL LS-OUT-CNT LS-ERR` | `cobol_serde_arr_count` |
| 19 | `CSRD-ARR-FREE` | `CSARFREE` | `LS-ARR-HDL LS-ERR` | `cobol_serde_arr_free` |
| 20 | `CSRD-PTR-GET` | `CSPTRGET` | `LS-ROOT-HDL LS-PTR-STR LS-PTR-LEN LS-OUT-VAL-HDL LS-ERR` | `cobol_serde_ptr_get` |
| 21 | `CSRD-PATH-GET` | `CSPTHGET` | `LS-ROOT-HDL LS-EXPR LS-EXPR-LEN LS-OUT-VAL-HDL LS-ERR` | `cobol_serde_path_get` |
| 22 | `CSRD-PATH-QUERY` | `CSPTHQRY` | `LS-ROOT-HDL LS-EXPR LS-EXPR-LEN LS-OUT-ARR-VAL LS-ERR` | `cobol_serde_path_query` |
| 23 | `CSRD-MERGE-PATCH` | `CSMRGPAT` | `LS-TARGET-HDL LS-PATCH-HDL LS-OUT-VAL-HDL LS-ERR` | `cobol_serde_merge_patch` |
| 24 | `CSRD-APPLY-PATCH` | `CSAPLPAT` | `LS-TARGET-HDL LS-PATCH-HDL LS-OUT-VAL-HDL LS-ERR` | `cobol_serde_apply_patch` |
| 25 | `CSRD-DIFF-PATCH` | `CSDIFPAT` | `LS-SRC-HDL LS-DST-HDL LS-OUT-PATCH-HDL LS-ERR` | `cobol_serde_diff_patch` |
| 26 | `CSRD-SCHEMA-VAL` | `CSSCHVAL` | `LS-SCHEMA-HDL LS-INST-HDL LS-ERR` | `cobol_serde_schema_validate` |
| 27 | `CSRD-PUSH-NEW` | `CSPSHNEW` | `LS-PUSH-HDL LS-ERR` | `cobol_serde_push_new` |
| 28 | `CSRD-PUSH-FEED` | `CSPSHFED` | `LS-PUSH-HDL LS-CHUNK LS-CHUNK-LEN LS-ERR` | `cobol_serde_push_feed` |
| 29 | `CSRD-PUSH-FINISH` | `CSPSHFIN` | `LS-PUSH-HDL LS-OUT-VAL-HDL LS-ERR` | `cobol_serde_push_finish` |
| 30 | `CSRD-PUSH-FREE` | `CSPSHFRE` | `LS-PUSH-HDL LS-ERR` | `cobol_serde_push_free` |
| 31 | `CSRD-ENUM-NEW` | `CSENMNEW` | `LS-NAME LS-NLEN LS-CASE-SENS LS-ENUM-HDL LS-ERR` | `cobol_serde_enum_new` |
| 32 | `CSRD-ENUM-ADD` | `CSENMADD` | `LS-ENUM-HDL LS-CNAME LS-CLEN LS-WSTR LS-WLEN LS-IVAL LS-OTHER LS-ERR` | `cobol_serde_enum_add_variant` |
| 33 | `CSRD-ENUM-ALIAS` | `CSENMALS` | `LS-ENUM-HDL LS-VIDX LS-ALIAS LS-ALEN LS-ERR` | `cobol_serde_enum_add_alias` |
| 34 | `CSRD-ENUM-FR-CPY` | `CSENMCPY` | `LS-CPY LS-CPY-LEN LS-FNAME LS-FLEN LS-FMT LS-WCASE LS-ENUM-HDL LS-ERR` | `cobol_serde_enum_from_copybook` |
| 35 | `CSRD-ENUM-TO-STR` | `CSENTSTR` | `LS-ENUM-HDL LS-IVAL LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_enum_to_str` |
| 36 | `CSRD-ENUM-FR-STR` | `CSENFSTR` | `LS-ENUM-HDL LS-STR LS-LEN LS-TRIM LS-OUT-IVAL LS-ERR` | `cobol_serde_enum_from_str` |
| 37 | `CSRD-ENUM-FLD-STR` | `CSENFLDS` | `LS-ENUM-HDL LS-FLD LS-FLEN LS-WOPTS LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_enum_field_to_str` |
| 38 | `CSRD-ENUM-STR-FLD` | `CSENSFLD` | `LS-ENUM-HDL LS-STR LS-SLEN LS-WOPTS LS-OUT-FLD LS-FCAP LS-ERR` | `cobol_serde_enum_field_from_str` |
| 39 | `CSRD-ENUM-VAL-FLD` | `CSENVFLD` | `LS-ENUM-HDL LS-FLD LS-FLEN LS-WOPTS LS-ERR` | `cobol_serde_enum_validate_field` |
| 40 | `CSRD-ENUM-ARR-JSN` | `CSENAJSN` | `LS-ENUM-HDL LS-IARR LS-CNT LS-OUT-ARR-VAL LS-ERR` | `cobol_serde_enum_arr_to_json` |
| 41 | `CSRD-ENUM-JSN-ARR` | `CSENJARR` | `LS-ENUM-HDL LS-ARR-VAL-HDL LS-OUT-IARR LS-MAX LS-OUT-CNT LS-ERR` | `cobol_serde_enum_arr_from_json` |
| 42 | `CSRD-ENUM-FREE` | `CSENMFRE` | `LS-ENUM-HDL LS-ERR` | `cobol_serde_enum_free` |
| 43 | `CSRD-TYPE-PARSE` | `CSTYPPRS` | `LS-CPY LS-LEN LS-FMT LS-WOPTS LS-TYPE-HDL LS-ERR` | `cobol_serde_type_parse_cpy` |
| 44 | `CSRD-TYPE-VAL88` | `CSTYPV88` | `LS-TYPE-HDL LS-REC LS-RLEN LS-WOPTS LS-ERR` | `cobol_serde_type_validate_88` |
| 45 | `CSRD-REC-TO-JSON` | `CSRCTJSN` | `LS-TYPE-HDL LS-REC LS-RLEN LS-WOPTS LS-MODE LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_rec_to_json_str` |
| 46 | `CSRD-REC-FR-JSON` | `CSRCFJSN` | `LS-TYPE-HDL LS-JSON LS-JLEN LS-WOPTS LS-VAL88 LS-OUT-REC LS-RCAP LS-ERR` | `cobol_serde_rec_from_json_str` |
| 47 | `CSRD-REC-TO-JVAL` | `CSRCTJVL` | `LS-TYPE-HDL LS-REC LS-RLEN LS-WOPTS LS-OUT-VAL-HDL LS-ERR` | `cobol_serde_rec_to_json_val` |
| 48 | `CSRD-REC-FR-JVAL` | `CSRCFJVL` | `LS-TYPE-HDL LS-VAL-HDL LS-WOPTS LS-VAL88 LS-OUT-REC LS-RCAP LS-ERR` | `cobol_serde_rec_from_json_val` |
| 49 | `CSRD-REC-PATCH` | `CSRCPATC` | `LS-TYPE-HDL LS-REC LS-RLEN LS-PATCH-JSON LS-PLEN LS-WOPTS LS-VAL88 LS-ERR` | `cobol_serde_rec_apply_merge_patch` |
| 50 | `CSRD-RARR-TO-JSON` | `CSRATJSN` | `LS-TYPE-HDL LS-RARR LS-ROWS LS-WOPTS LS-MODE LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_rec_arr_to_json_str` |
| 51 | `CSRD-RARR-FR-JSON` | `CSRAFJSN` | `LS-TYPE-HDL LS-JSON LS-JLEN LS-WOPTS LS-VAL88 LS-OUT-RARR LS-MAX-ROWS LS-OUT-ROWS LS-ERR` | `cobol_serde_rec_arr_from_json_str` |
| 52 | `CSRD-RARR-TO-NDJ` | `CSRATNDJ` | `LS-TYPE-HDL LS-RARR LS-ROWS LS-WOPTS LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_rec_arr_to_ndjson` |
| 53 | `CSRD-RARR-FR-NDJ` | `CSRAFNDJ` | `LS-TYPE-HDL LS-NDJ LS-NLEN LS-WOPTS LS-VAL88 LS-OUT-RARR LS-MAX-ROWS LS-OUT-ROWS LS-ERR` | `cobol_serde_rec_arr_from_ndjson` |
| 54 | `CSRD-SCAL-TO-JSON` | `CSSCTJSN` | `LS-KIND LS-BYTES LS-BLEN LS-DIG LS-SCL LS-SGN LS-WOPTS LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_scalar_to_json_str` |
| 55 | `CSRD-SCAL-FR-JSON` | `CSSCFJSN` | `LS-JSON LS-JLEN LS-KIND LS-DIG LS-SCL LS-SGN LS-WOPTS LS-OUT-BYTES LS-BCAP LS-ERR` | `cobol_serde_scalar_from_json_str` |
| 56 | `CSRD-SARR-TO-JSON` | `CSSATJSN` | `LS-KIND LS-EARR LS-STRIDE LS-CNT LS-DIG LS-SCL LS-SGN LS-WOPTS LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_scalar_arr_to_json_str` |
| 57 | `CSRD-SARR-FR-JSON` | `CSSAFJSN` | `LS-JSON LS-JLEN LS-KIND LS-STRIDE LS-DIG LS-SCL LS-SGN LS-WOPTS LS-OUT-EARR LS-MAX-ELEMS LS-OUT-CNT LS-ERR` | `cobol_serde_scalar_arr_from_json_str` |
| 58 | `CSRD-REC-TO-FORM` | `CSRCTFRM` | `LS-TYPE-HDL LS-REC LS-RLEN LS-WOPTS LS-OUT-BUF LS-BUF-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_rec_to_form` |
| 59 | `CSRD-REC-FR-FORM` | `CSRCFFRM` | `LS-TYPE-HDL LS-FORM LS-FLEN LS-WOPTS LS-VAL88 LS-OUT-REC LS-RCAP LS-ERR` | `cobol_serde_rec_from_form` |
| 60 | `CSRD-TYPE-FREE` | `CSTYPFRE` | `LS-TYPE-HDL LS-ERR` | `cobol_serde_type_free` |
| 61 | `CSRD-SQL-SCAL-LIT` | `CSQSCALT` | `LS-KIND LS-BYTES LS-BLEN LS-DIG LS-SCL LS-SGN LS-NULL LS-DIALECT LS-WOPTS LS-OUT-SQL LS-SQL-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_sql_scalar_to_literal` |
| 62 | `CSRD-SQL-LIT-SCAL` | `CSQLTSCL` | `LS-LIT LS-LLEN LS-KIND LS-DIG LS-SCL LS-SGN LS-WOPTS LS-OUT-BYTES LS-BCAP LS-OUT-NULL LS-ERR` | `cobol_serde_sql_scalar_from_literal` |
| 63 | `CSRD-SQL-ROW-SCAL` | `CSQRWSCL` | `LS-ROW-HDL LS-COL-IDX LS-KIND LS-DIG LS-SCL LS-SGN LS-WOPTS LS-OUT-BYTES LS-BCAP LS-OUT-NULL LS-ERR` | `cobol_serde_sql_scalar_from_row` |
| 64 | `CSRD-SQL-SARR-IN` | `CSQSARIN` | `LS-KIND LS-EARR LS-STRIDE LS-CNT LS-DIG LS-SCL LS-SGN LS-DIALECT LS-WOPTS LS-PMODE LS-OUT-SQL LS-SQL-CAP LS-OUT-LEN LS-PRM-HDL LS-ERR` | `cobol_serde_sql_scalar_arr_to_in_list` |
| 65 | `CSRD-SQL-SARR-PGA` | `CSQSAPGA` | `LS-KIND LS-EARR LS-STRIDE LS-CNT LS-DIG LS-SCL LS-SGN LS-BRACE LS-WOPTS LS-OUT-SQL LS-SQL-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_sql_scalar_arr_to_pg_array` |
| 66 | `CSRD-SQL-PGA-SARR` | `CSQPGASA` | `LS-PGARR LS-PLEN LS-KIND LS-STRIDE LS-DIG LS-SCL LS-SGN LS-WOPTS LS-OUT-EARR LS-MAX-ELEMS LS-OUT-CNT LS-ERR` | `cobol_serde_sql_scalar_arr_from_pg_array` |
| 67 | `CSRD-SQL-RSET-SAR` | `CSQRSSAR` | `LS-RSET-HDL LS-COL-IDX LS-KIND LS-STRIDE LS-DIG LS-SCL LS-SGN LS-WOPTS LS-OUT-EARR LS-MAX-ELEMS LS-OUT-CNT LS-ERR` | `cobol_serde_sql_scalar_arr_from_rowset` |
| 68 | `CSRD-SQL-TO-DDL` | `CSQTODDL` | `LS-TYPE-HDL LS-TBL LS-TLEN LS-DIALECT LS-OUT-SQL LS-SQL-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_sql_type_to_ddl` |
| 69 | `CSRD-SQL-DDL-CPY` | `CSQDLCPY` | `LS-DDL LS-DLEN LS-FMT LS-DCLGEN LS-OUT-CPY LS-CPY-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_sql_ddl_to_cpy` |
| 70 | `CSRD-SQL-REC-INS` | `CSQRCINS` | `LS-TYPE-HDL LS-TBL LS-TLEN LS-REC LS-RLEN LS-DIALECT LS-WOPTS LS-PMODE LS-OUT-SQL LS-SQL-CAP LS-OUT-LEN LS-PRM-HDL LS-ERR` | `cobol_serde_sql_rec_to_insert` |
| 71 | `CSRD-SQL-REC-UPS` | `CSQRCUPS` | `LS-TYPE-HDL LS-TBL LS-TLEN LS-PK LS-PK-LEN LS-REC LS-RLEN LS-DIALECT LS-WOPTS LS-PMODE LS-OUT-SQL LS-SQL-CAP LS-OUT-LEN LS-PRM-HDL LS-ERR` | `cobol_serde_sql_rec_to_upsert` |
| 72 | `CSRD-SQL-REC-UPD` | `CSQRCUPD` | `LS-TYPE-HDL LS-TBL LS-TLEN LS-PK LS-PK-LEN LS-REC LS-RLEN LS-DIALECT LS-WOPTS LS-PMODE LS-OUT-SQL LS-SQL-CAP LS-OUT-LEN LS-PRM-HDL LS-ERR` | `cobol_serde_sql_rec_to_update` |
| 73 | `CSRD-SQL-REC-SEL` | `CSQRCSEL` | `LS-TYPE-HDL LS-ALIAS LS-ALEN LS-DIALECT LS-OUT-SQL LS-SQL-CAP LS-OUT-LEN LS-ERR` | `cobol_serde_sql_rec_to_select_cols` |
| 74 | `CSRD-SQL-REC-ROW` | `CSQRCROW` | `LS-TYPE-HDL LS-REC LS-RLEN LS-WOPTS LS-OUT-ROW-HDL LS-ERR` | `cobol_serde_sql_rec_to_row` |
| 75 | `CSRD-SQL-ROW-REC` | `CSQRWREC` | `LS-TYPE-HDL LS-ROW-HDL LS-WOPTS LS-VAL88 LS-OUT-REC LS-RCAP LS-ERR` | `cobol_serde_sql_rec_from_row` |
| 76 | `CSRD-SQL-INS-REC` | `CSQINREC` | `LS-TYPE-HDL LS-SQL LS-SLEN LS-WOPTS LS-VAL88 LS-OUT-REC LS-RCAP LS-ERR` | `cobol_serde_sql_rec_from_insert_sql` |
| 77 | `CSRD-SQL-RARR-INS` | `CSQRAINS` | `LS-TYPE-HDL LS-TBL LS-TLEN LS-RARR LS-ROWS LS-DIALECT LS-WOPTS LS-PMODE LS-OUT-SQL LS-SQL-CAP LS-OUT-LEN LS-PRM-HDL LS-ERR` | `cobol_serde_sql_rec_arr_to_insert` |
| 78 | `CSRD-SQL-RARR-RST` | `CSQRARST` | `LS-TYPE-HDL LS-RARR LS-ROWS LS-WOPTS LS-OUT-RSET-HDL LS-ERR` | `cobol_serde_sql_rec_arr_to_rowset` |
| 79 | `CSRD-SQL-RST-RARR` | `CSQRSRAR` | `LS-TYPE-HDL LS-RSET-HDL LS-WOPTS LS-VAL88 LS-OUT-RARR LS-MAX-ROWS LS-OUT-ROWS LS-ERR` | `cobol_serde_sql_rec_arr_from_rowset` |
| 80 | `CSRD-SQL-VALS-RAR` | `CSQVLRAR` | `LS-TYPE-HDL LS-SQL LS-SLEN LS-WOPTS LS-VAL88 LS-OUT-RARR LS-MAX-ROWS LS-OUT-ROWS LS-ERR` | `cobol_serde_sql_rec_arr_from_values_sql` |
| 81 | `CSRD-SQL-ROW-NEW` | `CSQRWNEW` | `LS-ROW-HDL LS-ERR` | `cobol_serde_sql_row_new` |
| 82 | `CSRD-SQL-ROW-FREE` | `CSQRWFRE` | `LS-ROW-HDL LS-ERR` | `cobol_serde_sql_row_free` |
| 83 | `CSRD-SQL-RSET-NEW` | `CSQRSNEW` | `LS-RSET-HDL LS-ERR` | `cobol_serde_sql_rowset_new` |
| 84 | `CSRD-SQL-RSET-FRE` | `CSQRSFRE` | `LS-RSET-HDL LS-ERR` | `cobol_serde_sql_rowset_free` |
| 85 | `CSRD-SQL-PRM-CNT` | `CSQPMCNT` | `LS-PRM-HDL LS-OUT-CNT LS-ERR` | `cobol_serde_sql_params_count` |
| 86 | `CSRD-SQL-PRM-FREE` | `CSQPMFRE` | `LS-PRM-HDL LS-ERR` | `cobol_serde_sql_params_free` |

### Internal SDK Envelope Helpers (`cobol_serde_lib.cbl`)
| Internal `PROGRAM-ID` | z/OS `<= 8`-Char Alias | Purpose |
| :--- | :---: | :--- |
| `CSRD-FILL-ERR` | `CSFILERR` | Populates `01 CSRD-ERROR` code, operation tag, and `cobol_serde_strerror` text. |
| `CSRD-SYNC-PTR` | `CSSYNPTR` | Validates 8-byte handle magic tag and resolves legacy slot `(SLOT, GEN)` to `USAGE POINTER`. |
| `CSRD-INIT-HDL` | `CSINTHDL` | Stamps newly allocated `USAGE POINTER` into `01 CSRD-*-HDL` envelope. |
| `CSRD-SCRUB-HDL` | `CSSCRHDL` | Scrubs `CSRD-*-PTR`, `SLOT`, and `GEN` to zero/`NULL` upon successful free. |

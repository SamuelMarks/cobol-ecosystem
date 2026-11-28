/**
 * @file cobol_serde_types.h
 * @brief Distinct magic-tagged opaque handle types, domain enumerations, and
 * ABI-locked POD structures crossing the C89 <-> COBOL boundary.
 * @defgroup cobol_serde_types Strong Handles, Domain Enums & POD Structs
 * @{
 */

#ifndef COBOL_SERDE_TYPES_H
/** @brief Header guard for cobol_serde_types.h. */
#define COBOL_SERDE_TYPES_H

/* clang-format off */
#include "cobol_serde_error.h"
#include "cobol_serde_export.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/** @brief Maximum base-10 digits representable in `cobol_serde_decimal_t`. */
#define COBOL_SERDE_DECIMAL_MAX_DIGITS 38

/** @brief Fixed payload slice capacity inside `cobol_serde_commarea_t`. */
#define COBOL_SERDE_COMMAREA_BUF_CAP 512

/** @brief Exact byte size of `cobol_serde_commarea_t` (64 + 512 + 512). */
#define COBOL_SERDE_COMMAREA_BYTE_SIZE 1088

/** @brief Exact byte size of pure ASCII `USAGE DISPLAY` communication area. */
#define COBOL_SERDE_DISPLAY_CA_BYTE_SIZE 1152

/** @brief Maximum concurrent slots per handle kind in the legacy registry. */
#define COBOL_SERDE_LEGACY_MAX_SLOTS 256

/** @brief Magic tag `'CSVL'` (`0x4353564C`) for `cobol_serde_val_t`. */
#define COBOL_SERDE_MAGIC_VAL 0x4353564Cu
/** @brief Magic tag `'CSOB'` (`0x43534F42`) for `cobol_serde_obj_t`. */
#define COBOL_SERDE_MAGIC_OBJ 0x43534F42u
/** @brief Magic tag `'CSAR'` (`0x43534152`) for `cobol_serde_arr_t`. */
#define COBOL_SERDE_MAGIC_ARR 0x43534152u
/** @brief Magic tag `'CSPS'` (`0x43535053`) for `cobol_serde_push_t`. */
#define COBOL_SERDE_MAGIC_PUSH 0x43535053u
/** @brief Magic tag `'CSTY'` (`0x43535459`) for `cobol_serde_type_t`. */
#define COBOL_SERDE_MAGIC_TYPE 0x43535459u
/** @brief Magic tag `'CSEN'` (`0x4353454E`) for `cobol_serde_enum_t`. */
#define COBOL_SERDE_MAGIC_ENUM 0x4353454Eu
/** @brief Magic tag `'CSRW'` (`0x43535257`) for `cobol_serde_sql_row_t`. */
#define COBOL_SERDE_MAGIC_SQL_ROW 0x43535257u
/** @brief Magic tag `'CSRS'` (`0x43535253`) for `cobol_serde_sql_rowset_t`. */
#define COBOL_SERDE_MAGIC_SQL_ROWSET 0x43535253u
/** @brief Magic tag `'CSPM'` (`0x4353504D`) for `cobol_serde_sql_params_t`. */
#define COBOL_SERDE_MAGIC_SQL_PARAMS 0x4353504Du

/* ========================================================================= *
 * 9 Distinct Strongly-Typed Incomplete Opaque Handle Declarations           *
 * ========================================================================= */

/** @brief Opaque JSON DOM value handle (`magic = 'CSVL'`). */
typedef struct cobol_serde_val cobol_serde_val_t;

/** @brief Opaque JSON DOM object handle (`magic = 'CSOB'`). */
typedef struct cobol_serde_obj cobol_serde_obj_t;

/** @brief Opaque JSON DOM array handle (`magic = 'CSAR'`). */
typedef struct cobol_serde_arr cobol_serde_arr_t;

/** @brief Opaque non-blocking push JSON parser handle (`magic = 'CSPS'`). */
typedef struct cobol_serde_push cobol_serde_push_t;

/** @brief Opaque Copybook / `01` Record / `TYPEDEF` / `CLASS-ID` handle
 * (`'CSTY'`). */
typedef struct cobol_serde_type cobol_serde_type_t;

/** @brief Opaque Enum / Level-`88` condition descriptor handle (`'CSEN'`). */
typedef struct cobol_serde_enum cobol_serde_enum_t;

/** @brief Opaque driver-agnostic typed SQL row map handle (`'CSRW'`). */
typedef struct cobol_serde_sql_row cobol_serde_sql_row_t;

/** @brief Opaque ordered dynamic SQL rowset handle (`'CSRS'`). */
typedef struct cobol_serde_sql_rowset cobol_serde_sql_rowset_t;

/** @brief Opaque ordered typed SQL bind-parameter vector handle (`'CSPM'`). */
typedef struct cobol_serde_sql_params cobol_serde_sql_params_t;

/* ========================================================================= *
 * Strongly-Typed Domain Enumerations                                        *
 * ========================================================================= */

/**
 * @brief JSON DOM value kind enumeration (1:1 with `JSON_Value_Type`).
 */
typedef enum cobol_serde_json_type {
  /** @brief Invalid / uninitialized JSON value. */
  COBOL_SERDE_JSON_ERROR = -1,
  /** @brief JSON `null` literal. */
  COBOL_SERDE_JSON_NULL = 1,
  /** @brief JSON UTF-8 string value. */
  COBOL_SERDE_JSON_STRING = 2,
  /** @brief JSON numeric value (`f64`/`i64`/`u64`/`i128`/`u128`/`decimal`). */
  COBOL_SERDE_JSON_NUMBER = 3,
  /** @brief JSON key-value object container. */
  COBOL_SERDE_JSON_OBJECT = 4,
  /** @brief JSON ordered array container. */
  COBOL_SERDE_JSON_ARRAY = 5,
  /** @brief JSON `true` or `false` boolean value. */
  COBOL_SERDE_JSON_BOOLEAN = 6
} cobol_serde_json_type_t;

/**
 * @brief JSON output formatting modes.
 */
typedef enum cobol_serde_ser_mode {
  /** @brief Compact single-line RFC 8259 JSON without whitespace. */
  COBOL_SERDE_SER_COMPACT = 0,
  /** @brief Pretty-printed human-readable indented JSON. */
  COBOL_SERDE_SER_PRETTY = 1,
  /** @brief RFC 8785 JSON Canonicalization Scheme (JCS) sorted-key output. */
  COBOL_SERDE_SER_CANONICAL_JCS = 2
} cobol_serde_ser_mode_t;

/**
 * @brief Character encoding / IBM EBCDIC CCSID profiles.
 */
typedef enum cobol_serde_codepage {
  /** @brief UTF-8 (`PIC U`, CCSID 1208). */
  COBOL_SERDE_CP_UTF8 = 0,
  /** @brief 7-bit ASCII / ISO-8859-1 (`PIC X`, CCSID 367/819). */
  COBOL_SERDE_CP_ASCII = 1,
  /** @brief US/Canada z/OS MVS & Db2 EBCDIC (CCSID 37). */
  COBOL_SERDE_CP_IBM037 = 2,
  /** @brief z/OS USS C/COBOL Open Systems EBCDIC (CCSID 1047). */
  COBOL_SERDE_CP_IBM1047 = 3,
  /** @brief International Multinational EBCDIC (CCSID 500). */
  COBOL_SERDE_CP_IBM500 = 4,
  /** @brief US/Canada EBCDIC with Euro `U+20AC` at `0x9F` (CCSID 1140). */
  COBOL_SERDE_CP_IBM1140 = 5,
  /** @brief Big-endian UTF-16 (`PIC N` / `USAGE NATIONAL` z/OS default). */
  COBOL_SERDE_CP_UTF16BE = 6,
  /** @brief Little-endian UTF-16 (`PIC N` on x86/ARM little-endian hosts). */
  COBOL_SERDE_CP_UTF16LE = 7
} cobol_serde_codepage_t;

/**
 * @brief Rounding modes for 38-digit fixed-point decimal rescaling.
 */
typedef enum cobol_serde_round_mode {
  /** @brief Truncate toward zero (standard COBOL default without `ROUNDED`). */
  COBOL_SERDE_ROUND_TRUNCATE = 0,
  /** @brief Round half away from zero (standard COBOL `ROUNDED`). */
  COBOL_SERDE_ROUND_HALF_UP = 1,
  /** @brief Round half to nearest even digit (Banker's / IEEE 754-2008). */
  COBOL_SERDE_ROUND_HALF_EVEN = 2,
  /** @brief Fail with `COBOL_SERDE_ERR_DECIMAL_INEXACT` on non-zero loss. */
  COBOL_SERDE_ROUND_ERROR_IF_INEXACT = 3
} cobol_serde_round_mode_t;

/**
 * @brief Identifier and enum wire naming case conventions.
 */
typedef enum cobol_serde_case_style {
  /** @brief Preserve exact identifier spelling. */
  COBOL_SERDE_CASE_PRESERVE = 0,
  /** @brief `camelCase` (`ACCT-BAL-AMT` -> `"acctBalAmt"`). */
  COBOL_SERDE_CASE_CAMEL = 1,
  /** @brief `PascalCase` (`ACCT-BAL-AMT` -> `"AcctBalAmt"`). */
  COBOL_SERDE_CASE_PASCAL = 2,
  /** @brief `snake_case` (`ACCT-BAL-AMT` -> `"acct_bal_amt"`). */
  COBOL_SERDE_CASE_SNAKE = 3,
  /** @brief `SCREAMING_SNAKE_CASE` (`ACCT-BAL-AMT` -> `"ACCT_BAL_AMT"`). */
  COBOL_SERDE_CASE_SCREAMING_SNAKE = 4,
  /** @brief `kebab-case` (`ACCT-BAL-AMT` -> `"acct-bal-amt"`). */
  COBOL_SERDE_CASE_KEBAB = 5,
  /** @brief `COBOL-HYPHEN-CASE` (`acct_bal_amt` -> `"ACCT-BAL-AMT"`). */
  COBOL_SERDE_CASE_COBOL_HYPHEN = 6
} cobol_serde_case_style_t;

/**
 * @brief COBOL Copybook source column layout format.
 */
typedef enum cobol_serde_cpy_format {
  /** @brief Auto-detect fixed 80-column vs. free format. */
  COBOL_SERDE_CPY_AUTO = 0,
  /** @brief Strict 80-column fixed format (cols 7..72). */
  COBOL_SERDE_CPY_FIXED = 1,
  /** @brief Free-format COBOL source. */
  COBOL_SERDE_CPY_FREE = 2
} cobol_serde_cpy_format_t;

/**
 * @brief Standalone COBOL wire scalar storage kinds for JSON and SQL codecs.
 */
typedef enum cobol_serde_scalar_kind {
  /** @brief Alphanumeric `PIC X(n)` (ASCII or EBCDIC per `wire_opts`). */
  COBOL_SERDE_SCALAR_STR = 0,
  /** @brief National UTF-16 `PIC N(n)` (`UTF16BE` or `UTF16LE`). */
  COBOL_SERDE_SCALAR_NATIONAL = 1,
  /** @brief Strict RFC 3629 UTF-8 `PIC U(n)` (COBOL-2023). */
  COBOL_SERDE_SCALAR_UTF8 = 2,
  /** @brief Raw binary byte sequence (`BLOB` / hex). */
  COBOL_SERDE_SCALAR_BLOB = 3,
  /** @brief Native 32-bit integer (`COMP-5` / `BINARY-LONG`). */
  COBOL_SERDE_SCALAR_I32 = 4,
  /** @brief Native 64-bit integer (`COMP-5` / `BINARY-DOUBLE`). */
  COBOL_SERDE_SCALAR_I64 = 5,
  /** @brief IEEE-754 64-bit double (`COMP-2` / `FLOAT-LONG`). */
  COBOL_SERDE_SCALAR_F64 = 6,
  /** @brief Packed BCD decimal `COMP-3` / `PACKED-DECIMAL`. */
  COBOL_SERDE_SCALAR_COMP3 = 7,
  /** @brief Zoned decimal `USAGE DISPLAY` (`PIC 9(p)V9(s)` / `PIC S9`). */
  COBOL_SERDE_SCALAR_ZONED = 8,
  /** @brief Boolean flag (`0` / non-zero or `'0'`/`'1'`). */
  COBOL_SERDE_SCALAR_BOOL = 9,
  /** @brief Big-endian binary integer `USAGE COMP` / `COMP-4` (2/4/8 bytes). */
  COBOL_SERDE_SCALAR_COMP = 10
} cobol_serde_scalar_kind_t;

/**
 * @brief Connectionless SQL dialect targets for DDL, literals, and DML text.
 */
typedef enum cobol_serde_sql_dialect {
  /** @brief SQLite 3 (`?` / `:N` placeholders, `"ident"`, `ON CONFLICT`). */
  COBOL_SERDE_SQL_SQLITE = 0,
  /** @brief PostgreSQL (`$1..$N`, `"ident"`, `'\x..'`, `ARRAY[...]`). */
  COBOL_SERDE_SQL_POSTGRES = 1,
  /** @brief MySQL / MariaDB (`?`, backtick `` `ident` ``, `ON DUPLICATE KEY`).
   */
  COBOL_SERDE_SQL_MYSQL = 2,
  /** @brief IBM Db2 for z/OS & LUW (`?`, `"ident"`, `BX'..'`, `MERGE INTO`). */
  COBOL_SERDE_SQL_DB2 = 3,
  /** @brief Generic ODBC 3.8 / T-SQL (`?`, `[ident]`, `0x..`). */
  COBOL_SERDE_SQL_ODBC = 4,
  /** @brief Strict ISO/IEC 9075 ANSI SQL (`?`, `"ident"`, `X'..'`). */
  COBOL_SERDE_SQL_ANSI = 5
} cobol_serde_sql_dialect_t;

/**
 * @brief SQL value emission mode (inline escaped literals vs. bind params).
 */
typedef enum cobol_serde_sql_param_mode {
  /** @brief Emit inline SQL-injection-safe escaped literals (`params` unused).
   */
  COBOL_SERDE_SQL_PARAM_INLINE = 0,
  /** @brief Emit `?` positional placeholders and populate `sql_params_t`. */
  COBOL_SERDE_SQL_PARAM_QMARK = 1,
  /** @brief Emit `$1, $2, ...` numbered placeholders and populate `params`. */
  COBOL_SERDE_SQL_PARAM_DOLLAR = 2,
  /** @brief Emit `:1, :2, ...` host-variable placeholders and populate
     `params`. */
  COBOL_SERDE_SQL_PARAM_COLON = 3
} cobol_serde_sql_param_mode_t;

/**
 * @brief Typed SQL cell value discriminants inside `sql_row_t` &
 * `sql_params_t`.
 */
typedef enum cobol_serde_sql_val_kind {
  /** @brief SQL `NULL` value. */
  COBOL_SERDE_SQL_VAL_NULL = 0,
  /** @brief 64-bit signed integer value. */
  COBOL_SERDE_SQL_VAL_I64 = 1,
  /** @brief 64-bit IEEE double floating-point value. */
  COBOL_SERDE_SQL_VAL_F64 = 2,
  /** @brief Lossless 38-digit fixed-point decimal value. */
  COBOL_SERDE_SQL_VAL_DECIMAL = 3,
  /** @brief UTF-8 character string value. */
  COBOL_SERDE_SQL_VAL_STR = 4,
  /** @brief Raw binary BLOB byte array. */
  COBOL_SERDE_SQL_VAL_BLOB = 5
} cobol_serde_sql_val_kind_t;

/**
 * @brief Handle kind tags for the 256-slot generation-counted legacy registry.
 */
typedef enum cobol_serde_handle_kind {
  /** @brief `cobol_serde_val_t` slot table. */
  COBOL_SERDE_HDL_VAL = 1,
  /** @brief `cobol_serde_obj_t` slot table. */
  COBOL_SERDE_HDL_OBJ = 2,
  /** @brief `cobol_serde_arr_t` slot table. */
  COBOL_SERDE_HDL_ARR = 3,
  /** @brief `cobol_serde_push_t` slot table. */
  COBOL_SERDE_HDL_PUSH = 4,
  /** @brief `cobol_serde_type_t` slot table. */
  COBOL_SERDE_HDL_TYPE = 5,
  /** @brief `cobol_serde_enum_t` slot table. */
  COBOL_SERDE_HDL_ENUM = 6,
  /** @brief `cobol_serde_sql_row_t` slot table. */
  COBOL_SERDE_HDL_SQL_ROW = 7,
  /** @brief `cobol_serde_sql_rowset_t` slot table. */
  COBOL_SERDE_HDL_SQL_ROWSET = 8,
  /** @brief `cobol_serde_sql_params_t` slot table. */
  COBOL_SERDE_HDL_SQL_PARAMS = 9
} cobol_serde_handle_kind_t;

/**
 * @brief Operation codes for `cobol_serde_commarea_dispatch`,
 * `cobol_serde_display_dispatch`, and `cobol_serde_comm60_exec`.
 */
typedef enum cobol_serde_legacy_op {
  /** @brief Return library version string in `out_buf`. */
  COBOL_SERDE_OP_VERSION = 1,
  /** @brief Parse JSON in `in_buf` into a new `HDL_VAL` (`out_slot`/`out_gen`).
   */
  COBOL_SERDE_OP_JSON_PARSE = 2,
  /** @brief Serialize `HDL_VAL` (`handle_slot`/`handle_gen`) to `out_buf`. */
  COBOL_SERDE_OP_JSON_SERIALIZE = 3,
  /** @brief Free any registered handle (`arg_i32` = kind, `handle_slot`/`gen`).
   */
  COBOL_SERDE_OP_HANDLE_FREE = 4,
  /** @brief Evaluate RFC 9535 JSONPath (`in_buf`) on `HDL_VAL` -> `out_buf`. */
  COBOL_SERDE_OP_JSONPATH_GET_STR = 5,
  /** @brief Evaluate RFC 6901 Pointer (`in_buf`) on `HDL_VAL` -> `out_buf`. */
  COBOL_SERDE_OP_PTR_GET_STR = 6,
  /** @brief Parse Copybook in `in_buf` into a new `HDL_TYPE`
     (`out_slot`/`gen`). */
  COBOL_SERDE_OP_TYPE_PARSE = 7,
  /** @brief Serialize wire record (`in_buf`) via `HDL_TYPE` to JSON `out_buf`.
   */
  COBOL_SERDE_OP_REC_TO_JSON = 8,
  /** @brief Hydrate wire record (`out_buf`) via `HDL_TYPE` from JSON `in_buf`.
   */
  COBOL_SERDE_OP_REC_FROM_JSON = 9,
  /** @brief Parse level-88 enum from Copybook (`in_buf`, `out_buf` = field). */
  COBOL_SERDE_OP_ENUM_FROM_CPY = 10,
  /** @brief Convert enum integer `arg_i32` via `HDL_ENUM` to wire `out_buf`. */
  COBOL_SERDE_OP_ENUM_TO_STR = 11,
  /** @brief Parse enum wire string `in_buf` via `HDL_ENUM` -> `arg_i32`. */
  COBOL_SERDE_OP_ENUM_FROM_STR = 12,
  /** @brief Format scalar (`in_buf`, `arg_i32`=kind) to SQL literal `out_buf`.
   */
  COBOL_SERDE_OP_SQL_SCALAR_TO_LIT = 13,
  /** @brief Parse SQL literal (`in_buf`, `arg_i32`=kind) to scalar `out_buf`.
   */
  COBOL_SERDE_OP_SQL_SCALAR_FROM_LIT = 14,
  /** @brief Emit SQL `INSERT` (`out_buf` = table->SQL, `in_buf` = record). */
  COBOL_SERDE_OP_SQL_REC_TO_INSERT = 15,
  /** @brief Parse SQL `INSERT ... VALUES` (`in_buf`) into wire record
     `out_buf`. */
  COBOL_SERDE_OP_SQL_REC_FROM_INSERT = 16,
  /** @brief Emit SQL `IN (...)` list (`out_buf`) from scalar array (`in_buf`).
   */
  COBOL_SERDE_OP_SQL_SARR_TO_IN = 17,
  /** @brief Emit multi-row batch `INSERT` (`out_buf`) from record array. */
  COBOL_SERDE_OP_SQL_RARR_TO_INSERT = 18,
  /** @brief Append chunk (`in_buf`) to legacy staging buffer for >512B inputs.
   */
  COBOL_SERDE_OP_SLICE_APPEND = 19,
  /** @brief Read slice at `slice_offset` from staged output into `out_buf`. */
  COBOL_SERDE_OP_SLICE_READ = 20,
  /** @brief Reset all legacy slots and staging buffers. */
  COBOL_SERDE_OP_RESET = 21,
  /** @brief Apply RFC 7396 Merge Patch (`in_buf`) to `HDL_VAL` -> `out_slot`.
   */
  COBOL_SERDE_OP_MERGE_PATCH = 22,
  /** @brief Validate `HDL_VAL` (`handle_slot`) against Schema (`aux_slot`). */
  COBOL_SERDE_OP_SCHEMA_VALIDATE = 23,
  /** @brief Round-trip `OCCURS` records (`in_buf`) via `sql_rowset` ->
     `out_buf`. */
  COBOL_SERDE_OP_SQL_RARR_ROWSET = 24
} cobol_serde_legacy_op_t;

/* ========================================================================= *
 * 7 Layout-Locked, Alignment-Verified POD Structures                        *
 * ========================================================================= */

/**
 * @brief Configurable JSON parser options (`16` bytes exact, align `4`).
 */
typedef struct cobol_serde_parse_opts {
  /** @brief Non-zero to permit `//` and block comments. */
  cobol_serde_i32_t allow_comments;
  /** @brief Non-zero to permit trailing commas in objects and arrays. */
  cobol_serde_i32_t allow_trailing_commas;
  /** @brief Non-zero to fail with `COBOL_SERDE_ERR_DUP_KEY` on duplicate keys.
   */
  cobol_serde_i32_t reject_duplicate_keys;
  /** @brief Maximum container nesting depth (`0` uses default `2048`). */
  cobol_serde_u32_t max_depth;
} cobol_serde_parse_opts_t;

/**
 * @brief Structured JSON/Copybook/SQL parse diagnostics (`24` bytes, align
 * `4`).
 */
typedef struct cobol_serde_diag {
  /** @brief Error status code (`cobol_serde_error_t`). */
  cobol_serde_i32_t err_code;
  /** @brief 1-based line number where failure occurred (`0` if N/A). */
  cobol_serde_u32_t line;
  /** @brief 1-based column number where failure occurred (`0` if N/A). */
  cobol_serde_u32_t column;
  /** @brief 0-based byte offset from start of input (`0` if N/A). */
  cobol_serde_u32_t byte_offset;
  /** @brief Optional detail length or offending token length. */
  cobol_serde_u32_t detail_len;
  /** @brief Reserved alignment/extension field (always `0`). */
  cobol_serde_u32_t reserved;
} cobol_serde_diag_t;

/**
 * @brief Portable 128-bit integer value (`16` bytes exact, align `8`).
 *
 * Binary-compatible 1:1 with `cdd_int128_t` and `cdd_uint128_t`.
 */
typedef struct cobol_serde_i128 {
  /** @brief Lower 64 bits. */
  cobol_serde_u64_t low;
  /** @brief Upper 64 bits (signed for `i128`, reinterpret as `u64` for `u128`).
   */
  cobol_serde_i64_t high;
} cobol_serde_i128_t;

/**
 * @brief Lossless 38-digit base-10 fixed-point decimal (`44` bytes, align `1`).
 *
 * Represents `(-1)^sign * sum(digits[i] * 10^i) * 10^(-scale)` with zero
 * IEEE-754 binary floating-point rounding error.
 */
typedef struct cobol_serde_decimal {
  /** @brief `0` for non-negative, `1` for negative. */
  cobol_serde_u8_t sign;
  /** @brief Total active base-10 digits (`1..38`). */
  cobol_serde_u8_t precision;
  /** @brief Fractional digits after decimal point (`0..38`). */
  cobol_serde_u8_t scale;
  /** @brief Special state flags (`0` = normal finite decimal). */
  cobol_serde_u8_t flags;
  /** @brief Little-endian base-10 digits (`0..9`), `digits[0]` = `10^-scale`.
   */
  cobol_serde_u8_t digits[COBOL_SERDE_DECIMAL_MAX_DIGITS];
  /** @brief Explicit padding bytes locking struct size to `44` bytes. */
  cobol_serde_u8_t reserved[2];
} cobol_serde_decimal_t;

/**
 * @brief Wire-encoding options for COBOL records, scalars, and enums (`16` B).
 */
typedef struct cobol_serde_wire_opts {
  /** @brief Character codepage (`cobol_serde_codepage_t`). */
  cobol_serde_i32_t codepage;
  /** @brief Non-zero for big-endian `COMP`, `0` for host-native `COMP-5`. */
  cobol_serde_i32_t big_endian;
  /** @brief Decimal rounding mode (`cobol_serde_round_mode_t`). */
  cobol_serde_i32_t round_mode;
  /** @brief Wire naming case transform (`cobol_serde_case_style_t`). */
  cobol_serde_i32_t naming_case;
} cobol_serde_wire_opts_t;

/**
 * @brief Summary metadata for a parsed COBOL `01` record / `TYPEDEF` (`16` B).
 */
typedef struct cobol_serde_type_info {
  /** @brief Static wire byte length of one record instance. */
  cobol_serde_u32_t record_byte_size;
  /** @brief Number of serialized elementary/array fields. */
  cobol_serde_u32_t field_count;
  /** @brief Maximum `OCCURS` cardinality (`1` if non-array). */
  cobol_serde_u32_t occurs_max;
  /** @brief Bit-flags (`1`=has DCLGEN, `2`=is TYPEDEF, `4`=is CLASS-ID). */
  cobol_serde_u32_t flags;
} cobol_serde_type_info_t;

/**
 * @brief Native-binary single-argument `COMMAREA` block (`1088` bytes, align
 * `8`).
 *
 * Layout is identical across LP64, LLP64, and ILP32 with zero implicit padding:
 * `12 * 4` (`48` B) + `8` B (`val_i64`) + `2 * 4` (`8` B) + `512` B + `512` B.
 */
typedef struct cobol_serde_commarea {
  /** @brief Dispatcher operation code (`cobol_serde_legacy_op_t`). */
  cobol_serde_i32_t opcode;
  /** @brief Output error status (`cobol_serde_error_t`). */
  cobol_serde_i32_t status;
  /** @brief Primary handle slot index (`1..256`, or `0`). */
  cobol_serde_u32_t handle_slot;
  /** @brief Primary handle generation counter. */
  cobol_serde_u32_t handle_gen;
  /** @brief Auxiliary handle slot index (`1..256`, or `0`). */
  cobol_serde_u32_t aux_slot;
  /** @brief Auxiliary handle generation counter. */
  cobol_serde_u32_t aux_gen;
  /** @brief Primary 32-bit integer argument/result (mode, dialect, enum val).
   */
  cobol_serde_i32_t arg_i32;
  /** @brief Secondary 32-bit integer argument (precision/scale/stride/count).
   */
  cobol_serde_i32_t arg2_i32;
  /** @brief Newly allocated output handle slot (`1..256`). */
  cobol_serde_u32_t out_slot;
  /** @brief Newly allocated output handle generation counter. */
  cobol_serde_u32_t out_gen;
  /** @brief Active byte length in `in_buf` (`0` = trim trailing spaces). */
  cobol_serde_u32_t in_len;
  /** @brief Active byte length written to `out_buf`. */
  cobol_serde_u32_t out_len;
  /** @brief 64-bit signed integer value (aligned at byte offset `48`). */
  cobol_serde_i64_t val_i64;
  /** @brief 0-based byte offset for multi-slice `OP_SLICE_READ`. */
  cobol_serde_u32_t slice_offset;
  /** @brief Total unpadded payload length available across slices. */
  cobol_serde_u32_t total_len;
  /** @brief Input payload slice buffer (`512` bytes). */
  char in_buf[COBOL_SERDE_COMMAREA_BUF_CAP];
  /** @brief Output payload slice buffer (`512` bytes). */
  char out_buf[COBOL_SERDE_COMMAREA_BUF_CAP];
} cobol_serde_commarea_t;

#ifdef __cplusplus
}
#endif /* __cplusplus */

/** @} */

#endif /* COBOL_SERDE_TYPES_H */

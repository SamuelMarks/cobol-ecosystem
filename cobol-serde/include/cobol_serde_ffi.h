/**
 * @file cobol_serde_ffi.h
 * @brief Complete strongly-typed ISO C89 FFI umbrella surface for exporting
 * cobol-serde over cdd-c across COBOL-60 through COBOL-2023.
 * @defgroup cobol_serde_ffi Public C89 FFI Surface (Modules A-M)
 * @{
 */

#ifndef COBOL_SERDE_FFI_H
/** @brief Header guard for cobol_serde_ffi.h. */
#define COBOL_SERDE_FFI_H

/* clang-format off */
#include "cobol_serde_error.h"
#include "cobol_serde_export.h"
#include "cobol_serde_types.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* ========================================================================= *
 * Primitives: Allocator Fault Injection, PIC X, Codepages & Fixed Decimal   *
 * ========================================================================= */

/**
 * @brief Configures deterministic OOM fault injection after `fail_after` calls.
 * @param[in] fail_after Countdown (`0` disables fault injection, `>=1` arms).
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_INVALID_ARG`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_test_set_alloc_fail_after(cobol_serde_i32_t fail_after);

/**
 * @brief Frees a heap C string returned by `cobol_serde_picx_to_cstr`.
 * @param[in] cstr Heap C string to release (safe if `NULL`).
 * @return `COBOL_SERDE_OK`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_cstr_free(char *cstr);

/**
 * @brief Copies a COBOL `PIC X` buffer into a newly allocated C string.
 * @param[in] picx_buf Source character buffer.
 * @param[in] picx_len Byte length of `picx_buf`.
 * @param[in] trim_spaces Non-zero to strip trailing spaces and NULs.
 * @param[out] out_cstr Receives newly allocated NUL-terminated string.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_picx_to_cstr(const char *picx_buf, cobol_serde_u32_t picx_len,
                         cobol_serde_i32_t trim_spaces, char **out_cstr);

/**
 * @brief Copies explicit-length bytes into a space-padded COBOL `PIC X` buffer.
 * @param[in] src_bytes Source byte buffer.
 * @param[in] src_len Number of bytes in `src_bytes`.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf` in bytes.
 * @param[out] out_len Receives exact unpadded byte length (`src_len`).
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_TRUNCATION`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_bytes_to_picx(const char *src_bytes, cobol_serde_u32_t src_len,
                          char *out_buf, cobol_serde_u32_t buf_cap,
                          cobol_serde_u32_t *out_len);

/**
 * @brief Copies a NUL-terminated C string into a space-padded `PIC X` buffer.
 * @param[in] src_cstr Source NUL-terminated string (may be `NULL`).
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf` in bytes.
 * @param[out] out_len Receives exact unpadded string length.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_TRUNCATION`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_cstr_to_picx(const char *src_cstr, char *out_buf,
                         cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len);

/**
 * @brief Validates strict RFC 3629 UTF-8 bytes (`PIC U`).
 * @param[in] buf Input byte sequence.
 * @param[in] len Byte length of `buf`.
 * @return `COBOL_SERDE_OK` if valid UTF-8, else `COBOL_SERDE_ERR_CODEPAGE`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_utf8_validate(const char *buf, cobol_serde_u32_t len);

/**
 * @brief Transcodes `in_bytes` from `src_cp`
 * (`EBCDIC`/`UTF-16`/`ASCII`/`UTF-8`) into UTF-8.
 * @param[in] in_bytes Input wire bytes.
 * @param[in] in_len Byte length of `in_bytes`.
 * @param[in] src_cp Source codepage.
 * @param[in] trim_spaces Non-zero to strip trailing codepage spaces.
 * @param[out] out_utf8 Destination UTF-8 buffer (space-padded).
 * @param[in] out_cap Capacity of `out_utf8`.
 * @param[out] out_len Receives exact UTF-8 byte length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_transcode_to_utf8(const char *in_bytes, cobol_serde_u32_t in_len,
                              cobol_serde_codepage_t src_cp,
                              cobol_serde_i32_t trim_spaces, char *out_utf8,
                              cobol_serde_u32_t out_cap,
                              cobol_serde_u32_t *out_len);

/**
 * @brief Transcodes UTF-8 `in_utf8` into target codepage `dst_cp`
 * (space-padded).
 * @param[in] in_utf8 Source UTF-8 bytes.
 * @param[in] in_len Byte length of `in_utf8`.
 * @param[in] dst_cp Destination codepage.
 * @param[out] out_bytes Destination wire buffer.
 * @param[in] out_cap Capacity of `out_bytes`.
 * @param[out] out_len Receives exact unpadded wire byte count.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_transcode_from_utf8(const char *in_utf8, cobol_serde_u32_t in_len,
                                cobol_serde_codepage_t dst_cp, char *out_bytes,
                                cobol_serde_u32_t out_cap,
                                cobol_serde_u32_t *out_len);

/**
 * @brief Converts identifier casing (`camelCase`, `snake_case`, `COBOL-HYPHEN`,
 * etc.).
 * @param[in] in_ident Source identifier buffer.
 * @param[in] in_len Byte length of `in_ident`.
 * @param[in] style Target case convention.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact transformed identifier length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_convert_case(const char *in_ident, cobol_serde_u32_t in_len,
                         cobol_serde_case_style_t style, char *out_buf,
                         cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len);

/**
 * @brief Parses an exact base-10 decimal string into `cobol_serde_decimal_t`.
 * @param[in] str Decimal literal buffer.
 * @param[in] len Byte length of `str`.
 * @param[out] out_dec Receives parsed 38-digit decimal.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_decimal_from_str(const char *str, cobol_serde_u32_t len,
                             cobol_serde_decimal_t *out_dec);

/**
 * @brief Formats a `cobol_serde_decimal_t` into a canonical base-10 string.
 * @param[in] dec Source decimal structure.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact decimal string length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_decimal_to_str(const cobol_serde_decimal_t *dec, char *out_buf,
                           cobol_serde_u32_t buf_cap,
                           cobol_serde_u32_t *out_len);

/**
 * @brief Initializes a `cobol_serde_decimal_t` from a 64-bit signed integer.
 * @param[in] val Signed 64-bit integer value.
 * @param[in] scale Target fractional digits (`0..37`).
 * @param[out] out_dec Receives initialized decimal.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_decimal_from_i64(cobol_serde_i64_t val, cobol_serde_u32_t scale,
                             cobol_serde_decimal_t *out_dec);

/**
 * @brief Rounds and converts a `cobol_serde_decimal_t` to a 64-bit signed int.
 * @param[in] dec Source decimal value.
 * @param[in] rmode Rounding mode applied if `dec->scale > 0`.
 * @param[out] out_val Receives rounded 64-bit signed integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_decimal_to_i64(const cobol_serde_decimal_t *dec,
                           cobol_serde_round_mode_t rmode,
                           cobol_serde_i64_t *out_val);

/**
 * @brief Compares two `cobol_serde_decimal_t` values numerically (`-1`, `0`,
 * `1`).
 * @param[in] a First decimal value.
 * @param[in] b Second decimal value.
 * @param[out] out_cmp Receives `-1` if `a < b`, `0` if equal, `1` if `a > b`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_decimal_cmp(const cobol_serde_decimal_t *a,
                        const cobol_serde_decimal_t *b,
                        cobol_serde_i32_t *out_cmp);

/**
 * @brief Rescales `in_dec` to `new_scale` applying rounding mode `rmode`.
 * @param[in] in_dec Source decimal value.
 * @param[in] new_scale Target fractional digits (`0..38`).
 * @param[in] rmode Rounding discipline.
 * @param[out] out_dec Receives rescaled decimal.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_decimal_rescale(const cobol_serde_decimal_t *in_dec,
                            cobol_serde_u32_t new_scale,
                            cobol_serde_round_mode_t rmode,
                            cobol_serde_decimal_t *out_dec);

/**
 * @brief Packs `dec` into COBOL `COMP-3` BCD (`0x0C`/`0x0D`/`0x0F`).
 * @param[in] dec Source decimal value.
 * @param[in] total_digits Total `PIC 9` digits (`1..38`).
 * @param[in] scale Implied fractional digits after `V`.
 * @param[in] is_signed Non-zero for signed `PIC S9`.
 * @param[in] rmode Rounding mode.
 * @param[out] out_bcd Destination packed BCD buffer.
 * @param[in] bcd_cap Capacity of `out_bcd` in bytes.
 * @param[out] out_bytes Receives exact packed byte length (`(digits/2)+1`).
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_comp3_pack(const cobol_serde_decimal_t *dec,
                       cobol_serde_u32_t total_digits, cobol_serde_u32_t scale,
                       cobol_serde_i32_t is_signed,
                       cobol_serde_round_mode_t rmode,
                       cobol_serde_u8_t *out_bcd, cobol_serde_u32_t bcd_cap,
                       cobol_serde_u32_t *out_bytes);

/**
 * @brief Unpacks COBOL `COMP-3` BCD bytes into `cobol_serde_decimal_t`.
 * @param[in] bcd Source packed BCD buffer.
 * @param[in] bcd_len Byte length of `bcd`.
 * @param[in] scale Implied fractional digits after `V`.
 * @param[out] out_dec Receives unpacked decimal value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_comp3_unpack(const cobol_serde_u8_t *bcd, cobol_serde_u32_t bcd_len,
                         cobol_serde_u32_t scale,
                         cobol_serde_decimal_t *out_dec);

/**
 * @brief Packs `dec` into Zoned Decimal (`DISPLAY`, ASCII or EBCDIC).
 * @param[in] dec Source decimal value.
 * @param[in] total_digits Total `PIC 9` digits (`1..38`).
 * @param[in] scale Implied fractional digits after `V`.
 * @param[in] is_signed Non-zero if signed `PIC S9`.
 * @param[in] sign_mode `0`=trail overpunch, `1`=lead, `2`=trail sep, `3`=lead
 * sep.
 * @param[in] cp Codepage (`ASCII`/`UTF8` or `IBM037`..`IBM1140`).
 * @param[in] rmode Rounding mode.
 * @param[out] out_zoned Destination zoned buffer.
 * @param[in] zoned_cap Capacity of `out_zoned`.
 * @param[out] out_bytes Receives exact byte length written.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_zoned_pack(const cobol_serde_decimal_t *dec,
                       cobol_serde_u32_t total_digits, cobol_serde_u32_t scale,
                       cobol_serde_i32_t is_signed, cobol_serde_i32_t sign_mode,
                       cobol_serde_codepage_t cp,
                       cobol_serde_round_mode_t rmode,
                       cobol_serde_u8_t *out_zoned, cobol_serde_u32_t zoned_cap,
                       cobol_serde_u32_t *out_bytes);

/**
 * @brief Unpacks Zoned Decimal (`DISPLAY`, ASCII or EBCDIC) into `out_dec`.
 * @param[in] zoned Source zoned decimal bytes.
 * @param[in] zoned_len Byte length of `zoned`.
 * @param[in] scale Implied fractional digits after `V`.
 * @param[in] is_signed Non-zero if signed `PIC S9`.
 * @param[in] sign_mode `0`=trail overpunch, `1`=lead, `2`=trail sep, `3`=lead
 * sep.
 * @param[in] cp Codepage (`ASCII`/`UTF8` or `IBM037`..`IBM1140`).
 * @param[out] out_dec Receives unpacked decimal value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_zoned_unpack(const cobol_serde_u8_t *zoned,
                         cobol_serde_u32_t zoned_len, cobol_serde_u32_t scale,
                         cobol_serde_i32_t is_signed,
                         cobol_serde_i32_t sign_mode, cobol_serde_codepage_t cp,
                         cobol_serde_decimal_t *out_dec);

/**
 * @brief Packs `val` into 1/2/4/8-byte `COMP` (big-endian) or `COMP-5`
 * (native).
 * @param[in] val Integer value to pack.
 * @param[in] byte_width Storage byte width (`1`, `2`, `4`, or `8`).
 * @param[in] is_signed Non-zero if signed two's complement.
 * @param[in] big_endian Non-zero for big-endian `COMP`, `0` for native
 * `COMP-5`.
 * @param[out] out_bytes Destination buffer of `byte_width` bytes.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_comp_pack_i64(cobol_serde_i64_t val, cobol_serde_u32_t byte_width,
                          cobol_serde_i32_t is_signed,
                          cobol_serde_i32_t big_endian,
                          cobol_serde_u8_t *out_bytes);

/**
 * @brief Unpacks 1/2/4/8-byte `COMP` or `COMP-5` integer bytes into `out_val`.
 * @param[in] bytes Source integer buffer of `byte_width` bytes.
 * @param[in] byte_width Storage byte width (`1`, `2`, `4`, or `8`).
 * @param[in] is_signed Non-zero if signed two's complement.
 * @param[in] big_endian Non-zero for big-endian `COMP`, `0` for native
 * `COMP-5`.
 * @param[out] out_val Receives unpacked 64-bit signed integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_comp_unpack_i64(const cobol_serde_u8_t *bytes,
                            cobol_serde_u32_t byte_width,
                            cobol_serde_i32_t is_signed,
                            cobol_serde_i32_t big_endian,
                            cobol_serde_i64_t *out_val);

/* ========================================================================= *
 * Module A: JSON Parsing, Diagnostics & Options                             *
 * ========================================================================= */

/**
 * @brief Writes the `cobol-serde` semantic version string into `out_buf`.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf` in bytes.
 * @param[out] out_len Receives exact version string length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_version(char *out_buf, cobol_serde_u32_t buf_cap,
                    cobol_serde_u32_t *out_len);

/**
 * @brief Populates strict RFC 8259 default JSON parser options.
 * @param[out] out_opts Receives initialized `cobol_serde_parse_opts_t`.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_NULL_POINTER`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_json_opts_default(cobol_serde_parse_opts_t *out_opts);

/**
 * @brief Populates default wire options (`UTF-8`, native endian, `HALF_UP`).
 * @param[out] out_opts Receives initialized `cobol_serde_wire_opts_t`.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_NULL_POINTER`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_wire_opts_default(cobol_serde_wire_opts_t *out_opts);

/**
 * @brief Parses UTF-8 JSON bytes into a strongly-typed `cobol_serde_val_t`.
 * @param[in] json_buf Input UTF-8 JSON buffer.
 * @param[in] json_len Byte length of `json_buf`.
 * @param[in] trim_spaces Non-zero to strip trailing COBOL `PIC X` spaces.
 * @param[out] out_val Receives root JSON value handle on success.
 * @param[out] out_diag Optional parse diagnostic output (may be `NULL`).
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_json_parse(const char *json_buf, cobol_serde_u32_t json_len,
                       cobol_serde_i32_t trim_spaces,
                       cobol_serde_val_t **out_val,
                       cobol_serde_diag_t *out_diag);

/**
 * @brief Parses UTF-8 JSON bytes with configurable options (comments, dup keys,
 * depth).
 * @param[in] json_buf Input UTF-8 JSON buffer.
 * @param[in] json_len Byte length of `json_buf`.
 * @param[in] trim_spaces Non-zero to strip trailing spaces.
 * @param[in] opts Optional parser options (`NULL` uses strict defaults).
 * @param[out] out_val Receives root JSON value handle on success.
 * @param[out] out_diag Optional parse diagnostic output (may be `NULL`).
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_json_parse_opts(const char *json_buf, cobol_serde_u32_t json_len,
                            cobol_serde_i32_t trim_spaces,
                            const cobol_serde_parse_opts_t *opts,
                            cobol_serde_val_t **out_val,
                            cobol_serde_diag_t *out_diag);

/**
 * @brief Reads a file from disk and parses its JSON content.
 * @param[in] path_buf File path buffer (`PIC X` space-trimmed).
 * @param[in] path_len Byte length of `path_buf`.
 * @param[out] out_val Receives root JSON value handle on success.
 * @param[out] out_diag Optional parse diagnostic output (may be `NULL`).
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_json_parse_file(const char *path_buf, cobol_serde_u32_t path_len,
                            cobol_serde_val_t **out_val,
                            cobol_serde_diag_t *out_diag);

/* ========================================================================= *
 * Module B: JSON_Value Constructors, Lifecycle, Introspection & Scalars     *
 * ========================================================================= */

/**
 * @brief Allocates a new empty JSON object value handle.
 * @param[out] out_val Receives new `cobol_serde_val_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_object(cobol_serde_val_t **out_val);

/**
 * @brief Allocates a new empty JSON array value handle.
 * @param[out] out_val Receives new `cobol_serde_val_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_array(cobol_serde_val_t **out_val);

/**
 * @brief Allocates a new JSON `null` value handle.
 * @param[out] out_val Receives new `cobol_serde_val_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_null(cobol_serde_val_t **out_val);

/**
 * @brief Allocates a new JSON boolean value handle.
 * @param[in] flag Boolean value (`0` = false, non-zero = true).
 * @param[out] out_val Receives new `cobol_serde_val_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_bool(cobol_serde_i32_t flag, cobol_serde_val_t **out_val);

/**
 * @brief Allocates a new JSON `double` number value handle.
 * @param[in] num IEEE-754 double numeric value.
 * @param[out] out_val Receives new `cobol_serde_val_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_f64(double num, cobol_serde_val_t **out_val);

/**
 * @brief Allocates a new JSON signed 64-bit integer value handle.
 * @param[in] num Signed 64-bit integer value.
 * @param[out] out_val Receives new `cobol_serde_val_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_i64(cobol_serde_i64_t num, cobol_serde_val_t **out_val);

/**
 * @brief Allocates a new JSON unsigned 64-bit integer value handle.
 * @param[in] num Unsigned 64-bit integer value.
 * @param[out] out_val Receives new `cobol_serde_val_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_u64(cobol_serde_u64_t num, cobol_serde_val_t **out_val);

/**
 * @brief Allocates a new JSON signed 128-bit integer value handle.
 * @param[in] num Pointer to signed 128-bit integer value.
 * @param[out] out_val Receives new `cobol_serde_val_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_i128(const cobol_serde_i128_t *num,
                         cobol_serde_val_t **out_val);

/**
 * @brief Allocates a new JSON unsigned 128-bit integer value handle.
 * @param[in] num Pointer to unsigned 128-bit integer value.
 * @param[out] out_val Receives new `cobol_serde_val_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_u128(const cobol_serde_i128_t *num,
                         cobol_serde_val_t **out_val);

/**
 * @brief Allocates a lossless JSON decimal number handle preserving
 * `raw_num_str`.
 * @param[in] dec Exact 38-digit decimal structure.
 * @param[out] out_val Receives new `cobol_serde_val_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_decimal(const cobol_serde_decimal_t *dec,
                            cobol_serde_val_t **out_val);

/**
 * @brief Allocates a new JSON string value handle from a `PIC X` buffer.
 * @param[in] str_buf Input UTF-8 string buffer.
 * @param[in] str_len Byte length of `str_buf`.
 * @param[in] trim_spaces Non-zero to strip trailing spaces.
 * @param[out] out_val Receives new `cobol_serde_val_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_str(const char *str_buf, cobol_serde_u32_t str_len,
                        cobol_serde_i32_t trim_spaces,
                        cobol_serde_val_t **out_val);

/**
 * @brief Allocates a NUL-preserving JSON string value handle of exact length.
 * @param[in] raw_bytes Source bytes (may contain embedded NULs).
 * @param[in] byte_len Exact byte length to copy.
 * @param[out] out_val Receives new `cobol_serde_val_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_new_bytes_str(const char *raw_bytes, cobol_serde_u32_t byte_len,
                              cobol_serde_val_t **out_val);

/**
 * @brief Frees a `cobol_serde_val_t` handle (and owned `JSON_Value` if
 * `is_owned`).
 * @param[in] val Handle to release.
 * @return `COBOL_SERDE_OK` or handle error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_free(cobol_serde_val_t *val);

/**
 * @brief Frees a `cobol_serde_obj_t` view wrapper handle (does not free DOM).
 * @param[in] obj Object view handle to release.
 * @return `COBOL_SERDE_OK` or handle error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_free(cobol_serde_obj_t *obj);

/**
 * @brief Frees a `cobol_serde_arr_t` view wrapper handle (does not free DOM).
 * @param[in] arr Array view handle to release.
 * @return `COBOL_SERDE_OK` or handle error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_free(cobol_serde_arr_t *arr);

/**
 * @brief Deep-clones a JSON value tree into an owned `cobol_serde_val_t`.
 * @param[in] val Source JSON value handle.
 * @param[out] out_copy Receives newly allocated deep copy handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_deep_copy(const cobol_serde_val_t *val,
                          cobol_serde_val_t **out_copy);

/**
 * @brief Tests structural equality of two JSON value trees.
 * @param[in] a First JSON value handle.
 * @param[in] b Second JSON value handle.
 * @param[out] out_eq Receives `1` if structurally equal, `0` otherwise.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_equals(const cobol_serde_val_t *a, const cobol_serde_val_t *b,
                       cobol_serde_i32_t *out_eq);

/**
 * @brief Inspects the value kind of `val`.
 * @param[in] val JSON value handle.
 * @param[out] out_type Receives `cobol_serde_json_type_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_type(const cobol_serde_val_t *val,
                         cobol_serde_json_type_t *out_type);

/**
 * @brief Retrieves parsed 1-based line, column, and 0-based byte offset of
 * `val`.
 * @param[in] val JSON value handle.
 * @param[out] out_line Receives 1-based source line (or `NULL`).
 * @param[out] out_col Receives 1-based source column (or `NULL`).
 * @param[out] out_offset Receives 0-based byte offset (or `NULL`).
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_location(const cobol_serde_val_t *val,
                             cobol_serde_u32_t *out_line,
                             cobol_serde_u32_t *out_col,
                             cobol_serde_u32_t *out_offset);

/**
 * @brief Extracts a boolean (`0` or `1`) from `val`.
 * @param[in] val JSON boolean handle.
 * @param[out] out_bool Receives `0` or `1`.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_TYPE_MISMATCH`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_bool(const cobol_serde_val_t *val,
                         cobol_serde_i32_t *out_bool);

/**
 * @brief Extracts a `double` from a JSON number handle.
 * @param[in] val JSON number handle.
 * @param[out] out_num Receives IEEE-754 `double`.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_TYPE_MISMATCH`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_f64(const cobol_serde_val_t *val, double *out_num);

/**
 * @brief Extracts a lossless signed 64-bit integer from a JSON number handle.
 * @param[in] val JSON number handle.
 * @param[out] out_num Receives signed 64-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_i64(const cobol_serde_val_t *val,
                        cobol_serde_i64_t *out_num);

/**
 * @brief Extracts a lossless unsigned 64-bit integer from a JSON number handle.
 * @param[in] val JSON number handle.
 * @param[out] out_num Receives unsigned 64-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_u64(const cobol_serde_val_t *val,
                        cobol_serde_u64_t *out_num);

/**
 * @brief Extracts a signed 128-bit integer from a JSON number handle.
 * @param[in] val JSON number handle.
 * @param[out] out_num Receives signed 128-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_i128(const cobol_serde_val_t *val,
                         cobol_serde_i128_t *out_num);

/**
 * @brief Extracts an unsigned 128-bit integer from a JSON number handle.
 * @param[in] val JSON number handle.
 * @param[out] out_num Receives unsigned 128-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_u128(const cobol_serde_val_t *val,
                         cobol_serde_i128_t *out_num);

/**
 * @brief Extracts a lossless 38-digit decimal from a JSON number or numeric
 * string.
 * @param[in] val JSON number handle.
 * @param[out] out_dec Receives exact `cobol_serde_decimal_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_decimal(const cobol_serde_val_t *val,
                            cobol_serde_decimal_t *out_dec);

/**
 * @brief Copies the exact raw numeric token string of a JSON number into
 * `out_buf`.
 * @param[in] val JSON number handle.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact numeric literal length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_raw_num_str(const cobol_serde_val_t *val, char *out_buf,
                                cobol_serde_u32_t buf_cap,
                                cobol_serde_u32_t *out_len);

/**
 * @brief Copies a JSON string value (preserving embedded NULs) into `out_buf`.
 * @param[in] val JSON string handle.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact string byte length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_str(const cobol_serde_val_t *val, char *out_buf,
                        cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len);

/**
 * @brief Retrieves the exact byte length of a JSON string value.
 * @param[in] val JSON string handle.
 * @param[out] out_len Receives explicit byte length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_get_str_len(const cobol_serde_val_t *val,
                            cobol_serde_u32_t *out_len);

/**
 * @brief Borrows a `cobol_serde_obj_t` view handle from a JSON object value.
 * @param[in] val JSON object value handle.
 * @param[out] out_obj Receives view handle (free with `cobol_serde_obj_free`).
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_TYPE_MISMATCH`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_as_object(const cobol_serde_val_t *val,
                          cobol_serde_obj_t **out_obj);

/**
 * @brief Borrows a `cobol_serde_arr_t` view handle from a JSON array value.
 * @param[in] val JSON array value handle.
 * @param[out] out_arr Receives view handle (free with `cobol_serde_arr_free`).
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_TYPE_MISMATCH`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_val_as_array(const cobol_serde_val_t *val,
                         cobol_serde_arr_t **out_arr);

/**
 * @brief Borrows the wrapping `cobol_serde_val_t` of a `cobol_serde_obj_t`.
 * @param[in] obj JSON object view handle.
 * @param[out] out_val Receives borrowed `cobol_serde_val_t` (`is_owned == 0`).
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_to_val(const cobol_serde_obj_t *obj,
                       cobol_serde_val_t **out_val);

/**
 * @brief Borrows the wrapping `cobol_serde_val_t` of a `cobol_serde_arr_t`.
 * @param[in] arr JSON array view handle.
 * @param[out] out_val Receives borrowed `cobol_serde_val_t` (`is_owned == 0`).
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_to_val(const cobol_serde_arr_t *arr,
                       cobol_serde_val_t **out_val);

/* ========================================================================= *
 * Module C: JSON_Object Key-Value & Dot-Path Operations                     *
 * ========================================================================= */

/**
 * @brief Returns the number of key-value pairs in `obj`.
 * @param[in] obj JSON object handle.
 * @param[out] out_count Receives member count.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_count(const cobol_serde_obj_t *obj,
                      cobol_serde_u32_t *out_count);

/**
 * @brief Copies the member key name at 0-based index `idx` into `out_buf`.
 * @param[in] obj JSON object handle.
 * @param[in] idx 0-based entry index.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact key length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_name_at(const cobol_serde_obj_t *obj, cobol_serde_u32_t idx,
                        char *out_buf, cobol_serde_u32_t buf_cap,
                        cobol_serde_u32_t *out_len);

/**
 * @brief Borrows the member value at 0-based index `idx` in `obj`.
 * @param[in] obj JSON object handle.
 * @param[in] idx 0-based entry index.
 * @param[out] out_val Receives borrowed `cobol_serde_val_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_val_at(const cobol_serde_obj_t *obj, cobol_serde_u32_t idx,
                       cobol_serde_val_t **out_val);

/**
 * @brief Checks whether `key` exists in `obj`.
 * @param[in] obj JSON object handle.
 * @param[in] key Key buffer (trailing spaces trimmed).
 * @param[in] key_len Byte length of `key`.
 * @param[out] out_has Receives `1` if present, `0` otherwise.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_has(const cobol_serde_obj_t *obj, const char *key,
                    cobol_serde_u32_t key_len, cobol_serde_i32_t *out_has);

/**
 * @brief Checks whether `key` exists in `obj` with `expected_type`.
 * @param[in] obj JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[in] expected_type Expected `cobol_serde_json_type_t`.
 * @param[out] out_has Receives `1` if matched, `0` otherwise.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_has_type(const cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len,
                         cobol_serde_json_type_t expected_type,
                         cobol_serde_i32_t *out_has);

/**
 * @brief Checks whether dot-separated `path` exists in `obj`.
 * @param[in] obj JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @param[out] out_has Receives `1` if present, `0` otherwise.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dothas(const cobol_serde_obj_t *obj, const char *path,
                       cobol_serde_u32_t path_len, cobol_serde_i32_t *out_has);

/**
 * @brief Borrows child value for `key` in `obj`.
 * @param[in] obj JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[out] out_val Receives borrowed `cobol_serde_val_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_val(const cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, cobol_serde_val_t **out_val);

/**
 * @brief Borrows child object for `key` in `obj`.
 * @param[in] obj JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[out] out_child Receives borrowed `cobol_serde_obj_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_obj(const cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len,
                        cobol_serde_obj_t **out_child);

/**
 * @brief Borrows child array for `key` in `obj`.
 * @param[in] obj JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[out] out_arr Receives borrowed `cobol_serde_arr_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_arr(const cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, cobol_serde_arr_t **out_arr);

/**
 * @brief Reads string member `key` from `obj` into `out_buf`.
 * @param[in] obj JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact string length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_str(const cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, char *out_buf,
                        cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len);

/**
 * @brief Reads boolean member `key` from `obj`.
 * @param[in] obj JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[out] out_bool Receives `0` or `1`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_bool(const cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len,
                         cobol_serde_i32_t *out_bool);

/**
 * @brief Reads `double` member `key` from `obj`.
 * @param[in] obj JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[out] out_num Receives `double` value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_f64(const cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, double *out_num);

/**
 * @brief Reads signed 64-bit integer member `key` from `obj`.
 * @param[in] obj JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[out] out_num Receives signed 64-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_i64(const cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, cobol_serde_i64_t *out_num);

/**
 * @brief Reads unsigned 64-bit integer member `key` from `obj`.
 * @param[in] obj JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[out] out_num Receives unsigned 64-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_u64(const cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, cobol_serde_u64_t *out_num);

/**
 * @brief Reads signed 128-bit integer member `key` from `obj`.
 * @param[in] obj JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[out] out_num Receives signed 128-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_i128(const cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len,
                         cobol_serde_i128_t *out_num);

/**
 * @brief Reads unsigned 128-bit integer member `key` from `obj`.
 * @param[in] obj JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[out] out_num Receives unsigned 128-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_u128(const cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len,
                         cobol_serde_i128_t *out_num);

/**
 * @brief Reads lossless 38-digit decimal member `key` from `obj`.
 * @param[in] obj JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[out] out_dec Receives exact decimal value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_get_decimal(const cobol_serde_obj_t *obj, const char *key,
                            cobol_serde_u32_t key_len,
                            cobol_serde_decimal_t *out_dec);

/**
 * @brief Sets deep-copied `val` at `key` in `obj`.
 * @param[in,out] obj Target JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[in] val Source JSON value handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_val(cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len,
                        const cobol_serde_val_t *val);

/**
 * @brief Sets `null` at `key` in `obj`.
 * @param[in,out] obj Target JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_null(cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len);

/**
 * @brief Sets boolean `flag` at `key` in `obj`.
 * @param[in,out] obj Target JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[in] flag Boolean value (`0` or non-zero).
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_bool(cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len, cobol_serde_i32_t flag);

/**
 * @brief Sets space-trimmed string `val_buf` at `key` in `obj`.
 * @param[in,out] obj Target JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[in] val_buf String value buffer.
 * @param[in] val_len Byte length of `val_buf`.
 * @param[in] trim_spaces Non-zero to strip trailing spaces.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_str(cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, const char *val_buf,
                        cobol_serde_u32_t val_len,
                        cobol_serde_i32_t trim_spaces);

/**
 * @brief Sets NUL-preserving raw string bytes at `key` in `obj`.
 * @param[in,out] obj Target JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[in] raw_bytes Raw string bytes.
 * @param[in] byte_len Exact byte length of `raw_bytes`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_str_raw(cobol_serde_obj_t *obj, const char *key,
                            cobol_serde_u32_t key_len, const char *raw_bytes,
                            cobol_serde_u32_t byte_len);

/**
 * @brief Sets `double` `num` at `key` in `obj`.
 * @param[in,out] obj Target JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[in] num Numeric value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_f64(cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, double num);

/**
 * @brief Sets signed 64-bit integer `num` at `key` in `obj`.
 * @param[in,out] obj Target JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[in] num Signed 64-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_i64(cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, cobol_serde_i64_t num);

/**
 * @brief Sets unsigned 64-bit integer `num` at `key` in `obj`.
 * @param[in,out] obj Target JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[in] num Unsigned 64-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_u64(cobol_serde_obj_t *obj, const char *key,
                        cobol_serde_u32_t key_len, cobol_serde_u64_t num);

/**
 * @brief Sets signed 128-bit integer `num` at `key` in `obj`.
 * @param[in,out] obj Target JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[in] num Signed 128-bit integer pointer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_i128(cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len,
                         const cobol_serde_i128_t *num);

/**
 * @brief Sets unsigned 128-bit integer `num` at `key` in `obj`.
 * @param[in,out] obj Target JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[in] num Unsigned 128-bit integer pointer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_u128(cobol_serde_obj_t *obj, const char *key,
                         cobol_serde_u32_t key_len,
                         const cobol_serde_i128_t *num);

/**
 * @brief Sets lossless 38-digit decimal `dec` at `key` in `obj`.
 * @param[in,out] obj Target JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @param[in] dec Exact decimal value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_set_decimal(cobol_serde_obj_t *obj, const char *key,
                            cobol_serde_u32_t key_len,
                            const cobol_serde_decimal_t *dec);

/**
 * @brief Borrows value along dot-separated `path` in `obj`.
 * @param[in] obj Root JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @param[out] out_val Receives borrowed `cobol_serde_val_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotget_val(const cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len,
                           cobol_serde_val_t **out_val);

/**
 * @brief Reads string along dot-separated `path` in `obj`.
 * @param[in] obj Root JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact string length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotget_str(const cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len, char *out_buf,
                           cobol_serde_u32_t buf_cap,
                           cobol_serde_u32_t *out_len);

/**
 * @brief Reads signed 64-bit integer along dot-separated `path` in `obj`.
 * @param[in] obj Root JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @param[out] out_num Receives signed 64-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotget_i64(const cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len,
                           cobol_serde_i64_t *out_num);

/**
 * @brief Reads `double` along dot-separated `path` in `obj`.
 * @param[in] obj Root JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @param[out] out_num Receives `double`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotget_f64(const cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len, double *out_num);

/**
 * @brief Reads boolean along dot-separated `path` in `obj`.
 * @param[in] obj Root JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @param[out] out_bool Receives `0` or `1`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotget_bool(const cobol_serde_obj_t *obj, const char *path,
                            cobol_serde_u32_t path_len,
                            cobol_serde_i32_t *out_bool);

/**
 * @brief Reads lossless 38-digit decimal along dot-separated `path` in `obj`.
 * @param[in] obj Root JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @param[out] out_dec Receives exact decimal value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotget_decimal(const cobol_serde_obj_t *obj, const char *path,
                               cobol_serde_u32_t path_len,
                               cobol_serde_decimal_t *out_dec);

/**
 * @brief Sets deep-copied `val` along dot-separated `path` in `obj`.
 * @param[in,out] obj Root JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @param[in] val Source JSON value handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotset_val(cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len,
                           const cobol_serde_val_t *val);

/**
 * @brief Sets `null` along dot-separated `path` in `obj`.
 * @param[in,out] obj Root JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotset_null(cobol_serde_obj_t *obj, const char *path,
                            cobol_serde_u32_t path_len);

/**
 * @brief Sets boolean `flag` along dot-separated `path` in `obj`.
 * @param[in,out] obj Root JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @param[in] flag Boolean value (`0` or non-zero).
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotset_bool(cobol_serde_obj_t *obj, const char *path,
                            cobol_serde_u32_t path_len, cobol_serde_i32_t flag);

/**
 * @brief Sets string `val_buf` along dot-separated `path` in `obj`.
 * @param[in,out] obj Root JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @param[in] val_buf String value buffer.
 * @param[in] val_len Byte length of `val_buf`.
 * @param[in] trim_spaces Non-zero to strip trailing spaces.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotset_str(cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len, const char *val_buf,
                           cobol_serde_u32_t val_len,
                           cobol_serde_i32_t trim_spaces);

/**
 * @brief Sets `double` `num` along dot-separated `path` in `obj`.
 * @param[in,out] obj Root JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @param[in] num Numeric value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotset_f64(cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len, double num);

/**
 * @brief Sets signed 64-bit integer `num` along dot-separated `path` in `obj`.
 * @param[in,out] obj Root JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @param[in] num Signed 64-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotset_i64(cobol_serde_obj_t *obj, const char *path,
                           cobol_serde_u32_t path_len, cobol_serde_i64_t num);

/**
 * @brief Sets lossless 38-digit decimal `dec` along dot-separated `path` in
 * `obj`.
 * @param[in,out] obj Root JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @param[in] dec Exact decimal value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotset_decimal(cobol_serde_obj_t *obj, const char *path,
                               cobol_serde_u32_t path_len,
                               const cobol_serde_decimal_t *dec);

/**
 * @brief Removes member `key` from `obj`.
 * @param[in,out] obj Target JSON object handle.
 * @param[in] key Key buffer.
 * @param[in] key_len Byte length of `key`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_remove(cobol_serde_obj_t *obj, const char *key,
                       cobol_serde_u32_t key_len);

/**
 * @brief Removes member along dot-separated `path` from `obj`.
 * @param[in,out] obj Target JSON object handle.
 * @param[in] path Dot-separated path buffer.
 * @param[in] path_len Byte length of `path`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_dotremove(cobol_serde_obj_t *obj, const char *path,
                          cobol_serde_u32_t path_len);

/**
 * @brief Removes all members from `obj`.
 * @param[in,out] obj Target JSON object handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_obj_clear(cobol_serde_obj_t *obj);

/* ========================================================================= *
 * Module D: JSON_Array Ordered Dynamic Collection Operations                *
 * ========================================================================= */

/**
 * @brief Returns the number of elements in `arr`.
 * @param[in] arr JSON array handle.
 * @param[out] out_count Receives element count.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_count(const cobol_serde_arr_t *arr,
                      cobol_serde_u32_t *out_count);

/**
 * @brief Borrows element at 0-based index `idx` in `arr`.
 * @param[in] arr JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[out] out_val Receives borrowed `cobol_serde_val_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_val(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                        cobol_serde_val_t **out_val);

/**
 * @brief Borrows object element at 0-based index `idx` in `arr`.
 * @param[in] arr JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[out] out_obj Receives borrowed `cobol_serde_obj_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_obj(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                        cobol_serde_obj_t **out_obj);

/**
 * @brief Borrows nested array element at 0-based index `idx` in `arr`.
 * @param[in] arr JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[out] out_child Receives borrowed `cobol_serde_arr_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_arr(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                        cobol_serde_arr_t **out_child);

/**
 * @brief Copies string element at 0-based index `idx` in `arr` into `out_buf`.
 * @param[in] arr JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact string length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_str(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                        char *out_buf, cobol_serde_u32_t buf_cap,
                        cobol_serde_u32_t *out_len);

/**
 * @brief Reads boolean element at 0-based index `idx` in `arr`.
 * @param[in] arr JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[out] out_bool Receives `0` or `1`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_bool(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                         cobol_serde_i32_t *out_bool);

/**
 * @brief Reads `double` element at 0-based index `idx` in `arr`.
 * @param[in] arr JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[out] out_num Receives `double`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_f64(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                        double *out_num);

/**
 * @brief Reads signed 64-bit integer element at 0-based index `idx` in `arr`.
 * @param[in] arr JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[out] out_num Receives signed 64-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_i64(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                        cobol_serde_i64_t *out_num);

/**
 * @brief Reads unsigned 64-bit integer element at 0-based index `idx` in `arr`.
 * @param[in] arr JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[out] out_num Receives unsigned 64-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_u64(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                        cobol_serde_u64_t *out_num);

/**
 * @brief Reads signed 128-bit integer element at 0-based index `idx` in `arr`.
 * @param[in] arr JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[out] out_num Receives signed 128-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_i128(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                         cobol_serde_i128_t *out_num);

/**
 * @brief Reads unsigned 128-bit integer element at 0-based index `idx` in
 * `arr`.
 * @param[in] arr JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[out] out_num Receives unsigned 128-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_u128(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                         cobol_serde_i128_t *out_num);

/**
 * @brief Reads lossless 38-digit decimal element at 0-based index `idx` in
 * `arr`.
 * @param[in] arr JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[out] out_dec Receives exact decimal value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_get_decimal(const cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                            cobol_serde_decimal_t *out_dec);

/**
 * @brief Appends deep-copied `val` to `arr`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] val Source JSON value handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_val(cobol_serde_arr_t *arr,
                           const cobol_serde_val_t *val);

/**
 * @brief Appends `null` to `arr`.
 * @param[in,out] arr Target JSON array handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_null(cobol_serde_arr_t *arr);

/**
 * @brief Appends boolean `flag` to `arr`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] flag Boolean value (`0` or non-zero).
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_bool(cobol_serde_arr_t *arr, cobol_serde_i32_t flag);

/**
 * @brief Appends string `str_buf` to `arr`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] str_buf String value buffer.
 * @param[in] str_len Byte length of `str_buf`.
 * @param[in] trim_spaces Non-zero to strip trailing spaces.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_str(cobol_serde_arr_t *arr, const char *str_buf,
                           cobol_serde_u32_t str_len,
                           cobol_serde_i32_t trim_spaces);

/**
 * @brief Appends `double` `num` to `arr`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] num Numeric value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_f64(cobol_serde_arr_t *arr, double num);

/**
 * @brief Appends signed 64-bit integer `num` to `arr`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] num Signed 64-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_i64(cobol_serde_arr_t *arr, cobol_serde_i64_t num);

/**
 * @brief Appends unsigned 64-bit integer `num` to `arr`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] num Unsigned 64-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_u64(cobol_serde_arr_t *arr, cobol_serde_u64_t num);

/**
 * @brief Appends signed 128-bit integer `num` to `arr`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] num Signed 128-bit integer pointer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_i128(cobol_serde_arr_t *arr,
                            const cobol_serde_i128_t *num);

/**
 * @brief Appends unsigned 128-bit integer `num` to `arr`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] num Unsigned 128-bit integer pointer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_u128(cobol_serde_arr_t *arr,
                            const cobol_serde_i128_t *num);

/**
 * @brief Appends lossless 38-digit decimal `dec` to `arr`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] dec Exact decimal value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_append_decimal(cobol_serde_arr_t *arr,
                               const cobol_serde_decimal_t *dec);

/**
 * @brief Inserts deep-copied `val` at 0-based `idx` in `arr`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] idx 0-based insertion index (`0 <= idx <= count`).
 * @param[in] val Source JSON value handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_insert_val(cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                           const cobol_serde_val_t *val);

/**
 * @brief Replaces element at 0-based `idx` in `arr` with deep-copied `val`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[in] val Replacement JSON value handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_replace_val(cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                            const cobol_serde_val_t *val);

/**
 * @brief Replaces element at 0-based `idx` in `arr` with `null`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] idx 0-based element index.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_replace_null(cobol_serde_arr_t *arr, cobol_serde_u32_t idx);

/**
 * @brief Replaces element at 0-based `idx` in `arr` with boolean `flag`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[in] flag Boolean value (`0` or non-zero).
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_replace_bool(cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                             cobol_serde_i32_t flag);

/**
 * @brief Replaces element at 0-based `idx` in `arr` with string `str_buf`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[in] str_buf String value buffer.
 * @param[in] str_len Byte length of `str_buf`.
 * @param[in] trim_spaces Non-zero to strip trailing spaces.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_replace_str(cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                            const char *str_buf, cobol_serde_u32_t str_len,
                            cobol_serde_i32_t trim_spaces);

/**
 * @brief Replaces element at 0-based `idx` in `arr` with `double` `num`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[in] num Numeric value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_replace_f64(cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                            double num);

/**
 * @brief Replaces element at 0-based `idx` in `arr` with signed 64-bit `num`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[in] num Signed 64-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_replace_i64(cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                            cobol_serde_i64_t num);

/**
 * @brief Replaces element at 0-based `idx` in `arr` with lossless decimal
 * `dec`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] idx 0-based element index.
 * @param[in] dec Exact decimal value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_replace_decimal(cobol_serde_arr_t *arr, cobol_serde_u32_t idx,
                                const cobol_serde_decimal_t *dec);

/**
 * @brief Removes element at 0-based `idx` from `arr`.
 * @param[in,out] arr Target JSON array handle.
 * @param[in] idx 0-based element index.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_remove(cobol_serde_arr_t *arr, cobol_serde_u32_t idx);

/**
 * @brief Removes all elements from `arr`.
 * @param[in,out] arr Target JSON array handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_arr_clear(cobol_serde_arr_t *arr);

/* ========================================================================= *
 * Module E: JSON Serialization (Compact, Pretty, RFC 8785 JCS) & NDJSON     *
 * ========================================================================= */

/**
 * @brief Computes exact serialized JSON byte length (excluding NUL terminator).
 * @param[in] val Root JSON value handle.
 * @param[in] mode Formatting mode (`COMPACT`, `PRETTY`, `CANONICAL_JCS`).
 * @param[out] out_bytes Receives required character byte count.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_json_serialized_size(const cobol_serde_val_t *val,
                                 cobol_serde_ser_mode_t mode,
                                 cobol_serde_u32_t *out_bytes);

/**
 * @brief Serializes `val` into a space-padded `PIC X` buffer.
 * @param[in] val Root JSON value handle.
 * @param[in] mode Formatting mode (`COMPACT`, `PRETTY`, `CANONICAL_JCS`).
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact serialized JSON length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_json_serialize(const cobol_serde_val_t *val,
                           cobol_serde_ser_mode_t mode, char *out_buf,
                           cobol_serde_u32_t buf_cap,
                           cobol_serde_u32_t *out_len);

/**
 * @brief Serializes `val` directly to disk at `path_buf`.
 * @param[in] val Root JSON value handle.
 * @param[in] pretty Non-zero for pretty-printed JSON, `0` for compact.
 * @param[in] path_buf Destination file path buffer.
 * @param[in] path_len Byte length of `path_buf`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_json_serialize_file(const cobol_serde_val_t *val,
                                cobol_serde_i32_t pretty, const char *path_buf,
                                cobol_serde_u32_t path_len);

/**
 * @brief Parses a single NDJSON (JSON Lines) line into a `cobol_serde_val_t`.
 * @param[in] line_buf NDJSON line buffer.
 * @param[in] line_len Byte length of `line_buf`.
 * @param[out] out_val Receives parsed JSON value handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ndjson_parse_line(const char *line_buf, cobol_serde_u32_t line_len,
                              cobol_serde_val_t **out_val);

/**
 * @brief Parses a multi-line NDJSON document into a JSON array value handle.
 * @param[in] ndjson_buf Multi-line NDJSON text buffer.
 * @param[in] ndjson_len Byte length of `ndjson_buf`.
 * @param[out] out_arr_val Receives parsed JSON array value handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ndjson_parse_str(const char *ndjson_buf,
                             cobol_serde_u32_t ndjson_len,
                             cobol_serde_val_t **out_arr_val);

/**
 * @brief Serializes a JSON array (`arr`) into newline-delimited JSON (`\n`).
 * @param[in] arr Source JSON array handle.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact NDJSON byte length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ndjson_serialize(const cobol_serde_arr_t *arr, char *out_buf,
                             cobol_serde_u32_t buf_cap,
                             cobol_serde_u32_t *out_len);

/* ========================================================================= *
 * Module F: RFC 6901 Pointer, RFC 9535 JSONPath & RFC 6902 / 7396 Patch     *
 * ========================================================================= */

/**
 * @brief Escapes a raw reference token per RFC 6901 (`~` -> `~0`, `/` -> `~1`).
 * @param[in] tok_buf Raw token buffer.
 * @param[in] tok_len Byte length of `tok_buf`.
 * @param[in] trim_spaces Non-zero to strip trailing spaces.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives escaped token length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ptr_escape(const char *tok_buf, cobol_serde_u32_t tok_len,
                       cobol_serde_i32_t trim_spaces, char *out_buf,
                       cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len);

/**
 * @brief Unescapes an RFC 6901 reference token (`~1` -> `/`, `~0` -> `~`).
 * @param[in] tok_buf Escaped token buffer.
 * @param[in] tok_len Byte length of `tok_buf`.
 * @param[in] trim_spaces Non-zero to strip trailing spaces.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives unescaped token length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ptr_unescape(const char *tok_buf, cobol_serde_u32_t tok_len,
                         cobol_serde_i32_t trim_spaces, char *out_buf,
                         cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len);

/**
 * @brief Evaluates an RFC 6901 JSON Pointer against `root` (borrowing result).
 * @param[in] root Root JSON value handle.
 * @param[in] ptr_buf JSON Pointer string (e.g. `""`, `"/a/b/0"`).
 * @param[in] ptr_len Byte length of `ptr_buf`.
 * @param[out] out_val Receives borrowed `cobol_serde_val_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ptr_get(const cobol_serde_val_t *root, const char *ptr_buf,
                    cobol_serde_u32_t ptr_len, cobol_serde_val_t **out_val);

/**
 * @brief Sets deep-copied `val` at RFC 6901 JSON Pointer `ptr_buf` in `root`.
 * @param[in,out] root Mutable root JSON value handle.
 * @param[in] ptr_buf Non-empty RFC 6901 JSON Pointer path.
 * @param[in] ptr_len Byte length of `ptr_buf`.
 * @param[in] val Value handle to copy into `root`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ptr_set(cobol_serde_val_t *root, const char *ptr_buf,
                    cobol_serde_u32_t ptr_len, const cobol_serde_val_t *val);

/**
 * @brief Removes the value at RFC 6901 JSON Pointer `ptr_buf` in `root`.
 * @param[in,out] root Mutable root JSON value handle.
 * @param[in] ptr_buf Non-empty RFC 6901 JSON Pointer path.
 * @param[in] ptr_len Byte length of `ptr_buf`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_ptr_remove(cobol_serde_val_t *root, const char *ptr_buf,
                       cobol_serde_u32_t ptr_len);

/**
 * @brief Evaluates RFC 9535 JSONPath `path_buf` returning first matched node.
 * @param[in] root Root JSON value handle.
 * @param[in] path_buf JSONPath expression starting with `$`.
 * @param[in] path_len Byte length of `path_buf`.
 * @param[out] out_val Receives borrowed `cobol_serde_val_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_path_get(const cobol_serde_val_t *root, const char *path_buf,
                     cobol_serde_u32_t path_len, cobol_serde_val_t **out_val);

/**
 * @brief Evaluates RFC 9535 JSONPath `path_buf` returning owned array nodelist.
 * @param[in] root Root JSON value handle.
 * @param[in] path_buf JSONPath expression starting with `$`.
 * @param[in] path_len Byte length of `path_buf`.
 * @param[out] out_arr_val Receives newly allocated JSON array value handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_path_query(const cobol_serde_val_t *root, const char *path_buf,
                       cobol_serde_u32_t path_len,
                       cobol_serde_val_t **out_arr_val);

/**
 * @brief Applies RFC 7396 JSON Merge Patch `patch` to `target`.
 * @param[in] target Baseline JSON value handle.
 * @param[in] patch Merge Patch JSON value handle.
 * @param[out] out_patched Receives newly allocated patched JSON value handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_merge_patch(const cobol_serde_val_t *target,
                        const cobol_serde_val_t *patch,
                        cobol_serde_val_t **out_patched);

/**
 * @brief Applies RFC 6902 JSON Patch `patch_arr` (`add`/`remove`/`test`...) to
 * `doc`.
 * @param[in] doc Baseline JSON value handle.
 * @param[in] patch_arr JSON array value handle of patch operations.
 * @param[out] out_patched Receives newly allocated patched JSON value handle.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_PATCH_FAILED`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_apply_patch(const cobol_serde_val_t *doc,
                        const cobol_serde_val_t *patch_arr,
                        cobol_serde_val_t **out_patched);

/**
 * @brief Computes RFC 6902 JSON Patch operations transforming `src` into `dst`.
 * @param[in] src Source JSON value handle.
 * @param[in] dst Destination JSON value handle.
 * @param[out] out_patch_arr Receives newly allocated JSON array value handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_diff_patch(const cobol_serde_val_t *src,
                       const cobol_serde_val_t *dst,
                       cobol_serde_val_t **out_patch_arr);

/* ========================================================================= *
 * Module G: JSON Schema Draft 2020-12 / OpenAPI 3.2 Validation              *
 * ========================================================================= */

/**
 * @brief Validates `instance_val` against Draft 2020-12 `schema_val`.
 * @param[in] schema_val JSON Schema DOM handle.
 * @param[in] instance_val Instance JSON DOM handle.
 * @return `COBOL_SERDE_OK` if valid, else `COBOL_SERDE_ERR_SCHEMA_INVALID`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_schema_validate(const cobol_serde_val_t *schema_val,
                            const cobol_serde_val_t *instance_val);

/**
 * @brief Parses and validates raw `instance_json` against raw `schema_json`.
 * @param[in] schema_json JSON Schema text buffer.
 * @param[in] schema_len Byte length of `schema_json`.
 * @param[in] instance_json Instance JSON text buffer.
 * @param[in] instance_len Byte length of `instance_json`.
 * @return `COBOL_SERDE_OK` if valid, else error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_schema_validate_str(const char *schema_json,
                                cobol_serde_u32_t schema_len,
                                const char *instance_json,
                                cobol_serde_u32_t instance_len);

/**
 * @brief Generates Draft 2020-12 / OpenAPI 3.2 JSON Schema from `type_hdl`.
 * @param[in] type_hdl Parsed Copybook / Record type handle.
 * @param[out] out_buf Destination space-padded schema JSON buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact JSON Schema length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_type_to_json_schema(const cobol_serde_type_t *type_hdl,
                                char *out_buf, cobol_serde_u32_t buf_cap,
                                cobol_serde_u32_t *out_len);

/* ========================================================================= *
 * Module H: Incremental Non-Blocking Push JSON Parser                       *
 * ========================================================================= */

/**
 * @brief Allocates and initializes an incremental push JSON parser handle.
 * @param[out] out_push Receives new `cobol_serde_push_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_push_new(cobol_serde_push_t **out_push);

/**
 * @brief Feeds a chunk of UTF-8 JSON bytes into `push`.
 * @param[in,out] push Active push parser handle.
 * @param[in] chunk_buf Input chunk buffer.
 * @param[in] chunk_len Exact number of bytes in `chunk_buf`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_push_feed(cobol_serde_push_t *push, const char *chunk_buf,
                      cobol_serde_u32_t chunk_len);

/**
 * @brief Queries current container nesting `depth` and `in_string` state.
 * @param[in] push Active push parser handle.
 * @param[out] out_depth Receives current bracket/brace depth.
 * @param[out] out_in_string Receives `1` if inside string literal, `0` else.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_push_state(const cobol_serde_push_t *push,
                       cobol_serde_i32_t *out_depth,
                       cobol_serde_i32_t *out_in_string);

/**
 * @brief Finalizes `push` and yields the parsed root `cobol_serde_val_t`.
 * @param[in,out] push Active push parser handle.
 * @param[out] out_val Receives parsed root JSON value handle.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_PUSH_INCOMPLETE`, or `ERR_PARSE`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_push_finish(cobol_serde_push_t *push, cobol_serde_val_t **out_val);

/**
 * @brief Frees an incremental push parser handle.
 * @param[in] push Push parser handle to release.
 * @return `COBOL_SERDE_OK` or handle error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_push_free(cobol_serde_push_t *push);

/* ========================================================================= *
 * Module I: To/Fro {Enum / Level-88 Condition} & str (and int)              *
 * ========================================================================= */

/**
 * @brief Allocates an imperative Enum / Level-88 descriptor builder.
 * @param[in] name Enum identifier buffer.
 * @param[in] name_len Byte length of `name`.
 * @param[in] case_sensitive Non-zero for exact case matching on wire strings.
 * @param[out] out_enum Receives new `cobol_serde_enum_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_new(const char *name, cobol_serde_u32_t name_len,
                     cobol_serde_i32_t case_sensitive,
                     cobol_serde_enum_t **out_enum);

/**
 * @brief Appends a variant mapping (`int_val` <-> `wire_str`) to `enm`.
 * @param[in,out] enm Enum descriptor handle.
 * @param[in] cobol_name COBOL/C identifier name.
 * @param[in] cname_len Byte length of `cobol_name`.
 * @param[in] wire_str Canonical wire string.
 * @param[in] wire_len Byte length of `wire_str`.
 * @param[in] int_val Integer discriminant value.
 * @param[in] is_other_fallback Non-zero if `@cdd(other)` catch-all fallback.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_add_variant(cobol_serde_enum_t *enm, const char *cobol_name,
                             cobol_serde_u32_t cname_len, const char *wire_str,
                             cobol_serde_u32_t wire_len,
                             cobol_serde_i32_t int_val,
                             cobol_serde_i32_t is_other_fallback);

/**
 * @brief Registers an alternative deserialization alias on `variant_idx`.
 * @param[in,out] enm Enum descriptor handle.
 * @param[in] variant_idx 0-based variant index.
 * @param[in] alias_str Accepted alias string.
 * @param[in] alias_len Byte length of `alias_str`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_add_alias(cobol_serde_enum_t *enm,
                           cobol_serde_u32_t variant_idx, const char *alias_str,
                           cobol_serde_u32_t alias_len);

/**
 * @brief Extracts level-88 condition items (`VALUE` & `THRU`) from a Copybook.
 * @param[in] cpy_src Copybook source text.
 * @param[in] src_len Byte length of `cpy_src`.
 * @param[in] field_name Target field identifier (`NULL`/`0` = first 88-field).
 * @param[in] fname_len Byte length of `field_name`.
 * @param[in] fmt Copybook column format (`AUTO`, `FIXED`, `FREE`).
 * @param[in] wire_case Case transform applied to condition-88 wire names.
 * @param[out] out_enum Receives populated `cobol_serde_enum_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_from_copybook(const char *cpy_src, cobol_serde_u32_t src_len,
                               const char *field_name,
                               cobol_serde_u32_t fname_len,
                               cobol_serde_cpy_format_t fmt,
                               cobol_serde_case_style_t wire_case,
                               cobol_serde_enum_t **out_enum);

/**
 * @brief Frees a `cobol_serde_enum_t` handle.
 * @param[in] enm Enum handle to release.
 * @return `COBOL_SERDE_OK` or handle error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_free(cobol_serde_enum_t *enm);

/**
 * @brief Formats integer discriminant `int_val` into its canonical wire string.
 * @param[in] enm Enum descriptor handle.
 * @param[in] int_val Integer discriminant.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact wire string length.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_ENUM_UNKNOWN`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_to_str(const cobol_serde_enum_t *enm,
                        cobol_serde_i32_t int_val, char *out_buf,
                        cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len);

/**
 * @brief Parses wire string / alias / condition name into integer discriminant.
 * @param[in] enm Enum descriptor handle.
 * @param[in] str_buf Input wire string buffer.
 * @param[in] str_len Byte length of `str_buf`.
 * @param[in] trim_spaces Non-zero to strip trailing spaces.
 * @param[out] out_int_val Receives matched integer discriminant.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_ENUM_UNKNOWN`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_from_str(const cobol_serde_enum_t *enm, const char *str_buf,
                          cobol_serde_u32_t str_len,
                          cobol_serde_i32_t trim_spaces,
                          cobol_serde_i32_t *out_int_val);

/**
 * @brief Matches raw COBOL field bytes against level-88 conditions -> wire str.
 * @param[in] enm Copybook-extracted enum handle.
 * @param[in] field_bytes Raw COBOL wire field bytes.
 * @param[in] field_len Byte length of `field_bytes`.
 * @param[in] wire_opts Optional wire options (`NULL` uses defaults).
 * @param[out] out_buf Destination space-padded wire string buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact wire string length.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_ENUM_UNKNOWN`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_field_to_str(const cobol_serde_enum_t *enm,
                              const cobol_serde_u8_t *field_bytes,
                              cobol_serde_u32_t field_len,
                              const cobol_serde_wire_opts_t *wire_opts,
                              char *out_buf, cobol_serde_u32_t buf_cap,
                              cobol_serde_u32_t *out_len);

/**
 * @brief Encodes wire string / condition name into raw COBOL field bytes.
 * @param[in] enm Copybook-extracted enum handle.
 * @param[in] str_buf Input wire string / condition name.
 * @param[in] str_len Byte length of `str_buf`.
 * @param[in] wire_opts Optional wire options (`NULL` uses defaults).
 * @param[out] out_field_bytes Destination COBOL wire field buffer.
 * @param[in] field_cap Capacity of `out_field_bytes`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_field_from_str(const cobol_serde_enum_t *enm,
                                const char *str_buf, cobol_serde_u32_t str_len,
                                const cobol_serde_wire_opts_t *wire_opts,
                                cobol_serde_u8_t *out_field_bytes,
                                cobol_serde_u32_t field_cap);

/**
 * @brief Validates raw COBOL field bytes against level-88 `VALUE` & `THRU`
 * rules.
 * @param[in] enm Copybook-extracted enum handle.
 * @param[in] field_bytes Raw COBOL wire field bytes.
 * @param[in] field_len Byte length of `field_bytes`.
 * @param[in] wire_opts Optional wire options (`NULL` uses defaults).
 * @return `COBOL_SERDE_OK` if valid, else `COBOL_SERDE_ERR_ENUM_UNKNOWN`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_validate_field(const cobol_serde_enum_t *enm,
                                const cobol_serde_u8_t *field_bytes,
                                cobol_serde_u32_t field_len,
                                const cobol_serde_wire_opts_t *wire_opts);

/**
 * @brief Serializes an array of enum integers into a JSON array of wire
 * strings.
 * @param[in] enm Enum descriptor handle.
 * @param[in] int_arr Array of `count` enum discriminants.
 * @param[in] count Number of elements in `int_arr`.
 * @param[out] out_arr_val Receives newly allocated JSON array value handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_arr_to_json(const cobol_serde_enum_t *enm,
                             const cobol_serde_i32_t *int_arr,
                             cobol_serde_u32_t count,
                             cobol_serde_val_t **out_arr_val);

/**
 * @brief Deserializes a JSON array of wire strings into `out_int_arr`.
 * @param[in] enm Enum descriptor handle.
 * @param[in] arr_val JSON array value handle.
 * @param[out] out_int_arr Destination integer discriminant array.
 * @param[in] max_items Capacity of `out_int_arr`.
 * @param[out] out_count Receives total element count.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_arr_from_json(const cobol_serde_enum_t *enm,
                               const cobol_serde_val_t *arr_val,
                               cobol_serde_i32_t *out_int_arr,
                               cobol_serde_u32_t max_items,
                               cobol_serde_u32_t *out_count);

/* ========================================================================= *
 * Module J: To/Fro {Struct / Class / 01 Record / Typedef} & JSON / Form     *
 * ========================================================================= */

/**
 * @brief Parses a COBOL Copybook / `01` Record / `TYPEDEF` / `CLASS-ID` source.
 * @param[in] cpy_src Copybook text buffer.
 * @param[in] src_len Byte length of `cpy_src`.
 * @param[in] fmt Copybook column format (`AUTO`, `FIXED`, `FREE`).
 * @param[in] wire_opts Optional default wire options (`NULL` uses defaults).
 * @param[out] out_type Receives newly allocated `cobol_serde_type_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_type_parse_cpy(const char *cpy_src, cobol_serde_u32_t src_len,
                           cobol_serde_cpy_format_t fmt,
                           const cobol_serde_wire_opts_t *wire_opts,
                           cobol_serde_type_t **out_type);

/**
 * @brief Reads a Copybook file from disk and parses it into `out_type`.
 * @param[in] path_buf File path buffer.
 * @param[in] path_len Byte length of `path_buf`.
 * @param[in] fmt Copybook column format (`AUTO`, `FIXED`, `FREE`).
 * @param[in] wire_opts Optional default wire options (`NULL` uses defaults).
 * @param[out] out_type Receives newly allocated `cobol_serde_type_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_type_parse_file(const char *path_buf, cobol_serde_u32_t path_len,
                            cobol_serde_cpy_format_t fmt,
                            const cobol_serde_wire_opts_t *wire_opts,
                            cobol_serde_type_t **out_type);

/**
 * @brief Retrieves summary wire byte size and field count of `type_hdl`.
 * @param[in] type_hdl Parsed type handle.
 * @param[out] out_info Receives `cobol_serde_type_info_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_type_info(const cobol_serde_type_t *type_hdl,
                      cobol_serde_type_info_t *out_info);

/**
 * @brief Validates all level-88 field domains across wire record `rec_buf`.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] rec_buf Wire record byte buffer.
 * @param[in] rec_len Byte length of `rec_buf`.
 * @param[in] wire_opts Optional wire options (`NULL` uses `type_hdl` defaults).
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_ENUM_UNKNOWN`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_type_validate_88(const cobol_serde_type_t *type_hdl,
                             const cobol_serde_u8_t *rec_buf,
                             cobol_serde_u32_t rec_len,
                             const cobol_serde_wire_opts_t *wire_opts);

/**
 * @brief Frees a `cobol_serde_type_t` handle.
 * @param[in] type_hdl Type handle to release.
 * @return `COBOL_SERDE_OK` or handle error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_type_free(cobol_serde_type_t *type_hdl);

/**
 * @brief Serializes a COBOL `01` record into a `JSONObject` value handle.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] rec_buf Source wire record bytes.
 * @param[in] rec_len Byte length of `rec_buf`.
 * @param[in] ind_buf Optional DCLGEN 16-bit null indicator array (`<0` = null).
 * @param[in] ind_count Number of indicators in `ind_buf` (`0` if unused).
 * @param[in] wire_opts Optional wire options (`NULL` uses `type_hdl` defaults).
 * @param[out] out_val Receives newly allocated JSON object value handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_to_json_val(const cobol_serde_type_t *type_hdl,
                            const cobol_serde_u8_t *rec_buf,
                            cobol_serde_u32_t rec_len,
                            const cobol_serde_i16_t *ind_buf,
                            cobol_serde_u32_t ind_count,
                            const cobol_serde_wire_opts_t *wire_opts,
                            cobol_serde_val_t **out_val);

/**
 * @brief Hydrates a COBOL `01` record from a `JSONObject` value handle.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] val Source JSON object value handle.
 * @param[in] wire_opts Optional wire options (`NULL` uses `type_hdl` defaults).
 * @param[in] validate_88 Non-zero to enforce level-88 domain constraints.
 * @param[out] out_rec_buf Destination wire record buffer.
 * @param[in] rec_cap Byte capacity of `out_rec_buf`.
 * @param[out] out_ind_buf Optional DCLGEN null indicator output (`-1` on null).
 * @param[in] ind_cap Element capacity of `out_ind_buf` (`0` if unused).
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_from_json_val(
    const cobol_serde_type_t *type_hdl, const cobol_serde_val_t *val,
    const cobol_serde_wire_opts_t *wire_opts, cobol_serde_i32_t validate_88,
    cobol_serde_u8_t *out_rec_buf, cobol_serde_u32_t rec_cap,
    cobol_serde_i16_t *out_ind_buf, cobol_serde_u32_t ind_cap);

/**
 * @brief Serializes a COBOL `01` record directly into JSON text (`out_buf`).
 * @param[in] type_hdl Parsed type handle.
 * @param[in] rec_buf Source wire record bytes.
 * @param[in] rec_len Byte length of `rec_buf`.
 * @param[in] ind_buf Optional DCLGEN null indicator array.
 * @param[in] ind_count Number of indicators in `ind_buf`.
 * @param[in] wire_opts Optional wire options.
 * @param[in] mode JSON output mode (`COMPACT`, `PRETTY`, `CANONICAL_JCS`).
 * @param[out] out_buf Destination space-padded JSON buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact JSON string length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_to_json_str(
    const cobol_serde_type_t *type_hdl, const cobol_serde_u8_t *rec_buf,
    cobol_serde_u32_t rec_len, const cobol_serde_i16_t *ind_buf,
    cobol_serde_u32_t ind_count, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_ser_mode_t mode, char *out_buf, cobol_serde_u32_t buf_cap,
    cobol_serde_u32_t *out_len);

/**
 * @brief Hydrates a COBOL `01` record directly from JSON text (`json_buf`).
 * @param[in] type_hdl Parsed type handle.
 * @param[in] json_buf Input JSON text buffer.
 * @param[in] json_len Byte length of `json_buf`.
 * @param[in] wire_opts Optional wire options.
 * @param[in] validate_88 Non-zero to enforce level-88 domain constraints.
 * @param[out] out_rec_buf Destination wire record buffer.
 * @param[in] rec_cap Capacity of `out_rec_buf`.
 * @param[out] out_ind_buf Optional DCLGEN null indicator output.
 * @param[in] ind_cap Capacity of `out_ind_buf`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_from_json_str(const cobol_serde_type_t *type_hdl,
                              const char *json_buf, cobol_serde_u32_t json_len,
                              const cobol_serde_wire_opts_t *wire_opts,
                              cobol_serde_i32_t validate_88,
                              cobol_serde_u8_t *out_rec_buf,
                              cobol_serde_u32_t rec_cap,
                              cobol_serde_i16_t *out_ind_buf,
                              cobol_serde_u32_t ind_cap);

/**
 * @brief Applies RFC 7396 Merge Patch text in place onto mutable `rec_buf`.
 * @param[in] type_hdl Parsed type handle.
 * @param[in,out] rec_buf Mutable wire record buffer.
 * @param[in] rec_cap Byte capacity of `rec_buf`.
 * @param[in] patch_json RFC 7396 Merge Patch JSON text.
 * @param[in] patch_len Byte length of `patch_json`.
 * @param[in] wire_opts Optional wire options.
 * @param[in] validate_88 Non-zero to enforce level-88 constraints post-patch.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_apply_merge_patch(const cobol_serde_type_t *type_hdl,
                                  cobol_serde_u8_t *rec_buf,
                                  cobol_serde_u32_t rec_cap,
                                  const char *patch_json,
                                  cobol_serde_u32_t patch_len,
                                  const cobol_serde_wire_opts_t *wire_opts,
                                  cobol_serde_i32_t validate_88);

/**
 * @brief Applies RFC 6902 JSON Patch text in place onto mutable `rec_buf`.
 * @param[in] type_hdl Parsed type handle.
 * @param[in,out] rec_buf Mutable wire record buffer.
 * @param[in] rec_cap Byte capacity of `rec_buf`.
 * @param[in] patch_json RFC 6902 JSON Patch array text.
 * @param[in] patch_len Byte length of `patch_json`.
 * @param[in] wire_opts Optional wire options.
 * @param[in] validate_88 Non-zero to enforce level-88 constraints post-patch.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_apply_json_patch(const cobol_serde_type_t *type_hdl,
                                 cobol_serde_u8_t *rec_buf,
                                 cobol_serde_u32_t rec_cap,
                                 const char *patch_json,
                                 cobol_serde_u32_t patch_len,
                                 const cobol_serde_wire_opts_t *wire_opts,
                                 cobol_serde_i32_t validate_88);

/**
 * @brief Serializes a contiguous `OCCURS` array of records into `JSONArray`.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] rec_array Contiguous array of `row_count * record_byte_size`
 * bytes.
 * @param[in] row_count Number of records in `rec_array`.
 * @param[in] wire_opts Optional wire options.
 * @param[out] out_arr_val Receives newly allocated JSON array value handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_arr_to_json_val(const cobol_serde_type_t *type_hdl,
                                const cobol_serde_u8_t *rec_array,
                                cobol_serde_u32_t row_count,
                                const cobol_serde_wire_opts_t *wire_opts,
                                cobol_serde_val_t **out_arr_val);

/**
 * @brief Hydrates a contiguous `OCCURS` array of records from `JSONArray`.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] arr_val Source JSON array value handle.
 * @param[in] wire_opts Optional wire options.
 * @param[in] validate_88 Non-zero to enforce level-88 domain constraints.
 * @param[out] out_rec_array Destination contiguous wire record table.
 * @param[in] max_rows Maximum record capacity of `out_rec_array`.
 * @param[out] out_row_count Receives exact row count in `arr_val`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_arr_from_json_val(const cobol_serde_type_t *type_hdl,
                                  const cobol_serde_val_t *arr_val,
                                  const cobol_serde_wire_opts_t *wire_opts,
                                  cobol_serde_i32_t validate_88,
                                  cobol_serde_u8_t *out_rec_array,
                                  cobol_serde_u32_t max_rows,
                                  cobol_serde_u32_t *out_row_count);

/**
 * @brief Serializes a contiguous `OCCURS` record array into JSON text.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] rec_array Contiguous wire record array.
 * @param[in] row_count Number of records.
 * @param[in] wire_opts Optional wire options.
 * @param[in] mode JSON output mode.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact JSON string length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_arr_to_json_str(const cobol_serde_type_t *type_hdl,
                                const cobol_serde_u8_t *rec_array,
                                cobol_serde_u32_t row_count,
                                const cobol_serde_wire_opts_t *wire_opts,
                                cobol_serde_ser_mode_t mode, char *out_buf,
                                cobol_serde_u32_t buf_cap,
                                cobol_serde_u32_t *out_len);

/**
 * @brief Hydrates a contiguous `OCCURS` record array from JSON array text.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] json_buf Input JSON array text.
 * @param[in] json_len Byte length of `json_buf`.
 * @param[in] wire_opts Optional wire options.
 * @param[in] validate_88 Non-zero to enforce level-88 domain constraints.
 * @param[out] out_rec_array Destination contiguous wire record table.
 * @param[in] max_rows Maximum record capacity of `out_rec_array`.
 * @param[out] out_row_count Receives exact row count.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_arr_from_json_str(
    const cobol_serde_type_t *type_hdl, const char *json_buf,
    cobol_serde_u32_t json_len, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_i32_t validate_88, cobol_serde_u8_t *out_rec_array,
    cobol_serde_u32_t max_rows, cobol_serde_u32_t *out_row_count);

/**
 * @brief Serializes a contiguous `OCCURS` record array into NDJSON lines.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] rec_array Contiguous wire record array.
 * @param[in] row_count Number of records.
 * @param[in] wire_opts Optional wire options.
 * @param[out] out_buf Destination space-padded NDJSON buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact NDJSON length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_arr_to_ndjson(const cobol_serde_type_t *type_hdl,
                              const cobol_serde_u8_t *rec_array,
                              cobol_serde_u32_t row_count,
                              const cobol_serde_wire_opts_t *wire_opts,
                              char *out_buf, cobol_serde_u32_t buf_cap,
                              cobol_serde_u32_t *out_len);

/**
 * @brief Hydrates a contiguous `OCCURS` record array from NDJSON lines.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] ndjson_buf Input NDJSON text buffer.
 * @param[in] ndjson_len Byte length of `ndjson_buf`.
 * @param[in] wire_opts Optional wire options.
 * @param[in] validate_88 Non-zero to enforce level-88 domain constraints.
 * @param[out] out_rec_array Destination contiguous wire record table.
 * @param[in] max_rows Maximum record capacity of `out_rec_array`.
 * @param[out] out_row_count Receives exact row count.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_arr_from_ndjson(
    const cobol_serde_type_t *type_hdl, const char *ndjson_buf,
    cobol_serde_u32_t ndjson_len, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_i32_t validate_88, cobol_serde_u8_t *out_rec_array,
    cobol_serde_u32_t max_rows, cobol_serde_u32_t *out_row_count);

/**
 * @brief Serializes a standalone COBOL scalar into a JSON literal string.
 * @param[in] scalar_kind Wire scalar kind.
 * @param[in] bytes Raw COBOL field bytes.
 * @param[in] byte_len Byte length of `bytes`.
 * @param[in] digits Total numeric digits.
 * @param[in] scale Implied fractional digits.
 * @param[in] is_signed Non-zero if signed numeric.
 * @param[in] wire_opts Optional wire options.
 * @param[out] out_buf Destination space-padded JSON buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact JSON literal length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_scalar_to_json_str(
    cobol_serde_scalar_kind_t scalar_kind, const cobol_serde_u8_t *bytes,
    cobol_serde_u32_t byte_len, cobol_serde_u32_t digits,
    cobol_serde_u32_t scale, cobol_serde_i32_t is_signed,
    const cobol_serde_wire_opts_t *wire_opts, char *out_buf,
    cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len);

/**
 * @brief Hydrates a standalone COBOL scalar from a JSON literal string.
 * @param[in] json_buf Input JSON scalar literal.
 * @param[in] json_len Byte length of `json_buf`.
 * @param[in] scalar_kind Target wire scalar kind.
 * @param[in] digits Total numeric digits.
 * @param[in] scale Implied fractional digits.
 * @param[in] is_signed Non-zero if signed numeric.
 * @param[in] wire_opts Optional wire options.
 * @param[out] out_bytes Destination COBOL scalar buffer.
 * @param[in] byte_cap Byte width/capacity of `out_bytes`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_scalar_from_json_str(
    const char *json_buf, cobol_serde_u32_t json_len,
    cobol_serde_scalar_kind_t scalar_kind, cobol_serde_u32_t digits,
    cobol_serde_u32_t scale, cobol_serde_i32_t is_signed,
    const cobol_serde_wire_opts_t *wire_opts, cobol_serde_u8_t *out_bytes,
    cobol_serde_u32_t byte_cap);

/**
 * @brief Serializes a contiguous `OCCURS` scalar array into JSON `[...]`.
 * @param[in] scalar_kind Wire scalar kind.
 * @param[in] elem_array Contiguous array of `elem_count * elem_stride` bytes.
 * @param[in] elem_stride Byte stride of each scalar element.
 * @param[in] elem_count Number of elements.
 * @param[in] digits Total numeric digits.
 * @param[in] scale Implied fractional digits.
 * @param[in] is_signed Non-zero if signed numeric.
 * @param[in] wire_opts Optional wire options.
 * @param[out] out_buf Destination space-padded JSON buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact JSON array string length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_scalar_arr_to_json_str(
    cobol_serde_scalar_kind_t scalar_kind, const cobol_serde_u8_t *elem_array,
    cobol_serde_u32_t elem_stride, cobol_serde_u32_t elem_count,
    cobol_serde_u32_t digits, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, const cobol_serde_wire_opts_t *wire_opts,
    char *out_buf, cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len);

/**
 * @brief Hydrates a contiguous `OCCURS` scalar array from JSON `[...]`.
 * @param[in] json_buf Input JSON array text.
 * @param[in] json_len Byte length of `json_buf`.
 * @param[in] scalar_kind Target wire scalar kind.
 * @param[in] elem_stride Byte stride of each scalar element.
 * @param[in] digits Total numeric digits.
 * @param[in] scale Implied fractional digits.
 * @param[in] is_signed Non-zero if signed numeric.
 * @param[in] wire_opts Optional wire options.
 * @param[out] out_elem_array Destination contiguous COBOL scalar array.
 * @param[in] max_elems Maximum element capacity of `out_elem_array`.
 * @param[out] out_count Receives exact element count.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_scalar_arr_from_json_str(
    const char *json_buf, cobol_serde_u32_t json_len,
    cobol_serde_scalar_kind_t scalar_kind, cobol_serde_u32_t elem_stride,
    cobol_serde_u32_t digits, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_u8_t *out_elem_array, cobol_serde_u32_t max_elems,
    cobol_serde_u32_t *out_count);

/**
 * @brief Serializes a COBOL `01` record into
 * `application/x-www-form-urlencoded`.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] rec_buf Source wire record bytes.
 * @param[in] rec_len Byte length of `rec_buf`.
 * @param[in] wire_opts Optional wire options.
 * @param[out] out_buf Destination space-padded query/form string buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact form-urlencoded length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_to_form(const cobol_serde_type_t *type_hdl,
                        const cobol_serde_u8_t *rec_buf,
                        cobol_serde_u32_t rec_len,
                        const cobol_serde_wire_opts_t *wire_opts, char *out_buf,
                        cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len);

/**
 * @brief Hydrates a COBOL `01` record from `application/x-www-form-urlencoded`.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] form_buf Input `k1=v1&k2=v2` buffer (optional leading `?`).
 * @param[in] form_len Byte length of `form_buf`.
 * @param[in] wire_opts Optional wire options.
 * @param[in] validate_88 Non-zero to enforce level-88 domain constraints.
 * @param[out] out_rec_buf Destination wire record buffer.
 * @param[in] rec_cap Byte capacity of `out_rec_buf`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_from_form(const cobol_serde_type_t *type_hdl,
                          const char *form_buf, cobol_serde_u32_t form_len,
                          const cobol_serde_wire_opts_t *wire_opts,
                          cobol_serde_i32_t validate_88,
                          cobol_serde_u8_t *out_rec_buf,
                          cobol_serde_u32_t rec_cap);

/* ========================================================================= *
 * Module K: Connectionless To/Fro SQL & {Record, Record[], Scalar[], Scalar}*
 * ========================================================================= */

/**
 * @brief Quotes an identifier safely for `dialect` (`"col"`, MySQL backtick, or
 * `[col]`).
 * @param[in] ident_buf Raw SQL identifier buffer.
 * @param[in] ident_len Byte length of `ident_buf`.
 * @param[in] dialect Target SQL dialect.
 * @param[out] out_sql Destination space-padded buffer.
 * @param[in] sql_cap Capacity of `out_sql`.
 * @param[out] out_len Receives exact quoted identifier length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_quote_ident(const char *ident_buf, cobol_serde_u32_t ident_len,
                            cobol_serde_sql_dialect_t dialect, char *out_sql,
                            cobol_serde_u32_t sql_cap,
                            cobol_serde_u32_t *out_len);

/**
 * @brief Formats a COBOL scalar into a SQL-injection-safe dialect literal.
 * @param[in] scalar_kind Wire scalar kind.
 * @param[in] bytes Raw COBOL field bytes (may be `NULL` when `is_null != 0`).
 * @param[in] byte_len Byte length of `bytes`.
 * @param[in] digits Total numeric digits.
 * @param[in] scale Implied fractional digits.
 * @param[in] is_signed Non-zero if signed numeric.
 * @param[in] is_null Non-zero to emit SQL `NULL`.
 * @param[in] dialect Target SQL dialect.
 * @param[in] wire_opts Optional wire options.
 * @param[out] out_sql Destination space-padded SQL literal buffer.
 * @param[in] sql_cap Capacity of `out_sql`.
 * @param[out] out_len Receives exact SQL literal length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_scalar_to_literal(
    cobol_serde_scalar_kind_t scalar_kind, const cobol_serde_u8_t *bytes,
    cobol_serde_u32_t byte_len, cobol_serde_u32_t digits,
    cobol_serde_u32_t scale, cobol_serde_i32_t is_signed,
    cobol_serde_i32_t is_null, cobol_serde_sql_dialect_t dialect,
    const cobol_serde_wire_opts_t *wire_opts, char *out_sql,
    cobol_serde_u32_t sql_cap, cobol_serde_u32_t *out_len);

/**
 * @brief Parses a SQL scalar literal (quoted string, number, hex blob, `NULL`)
 * into wire bytes.
 * @param[in] sql_lit Input SQL literal text.
 * @param[in] lit_len Byte length of `sql_lit`.
 * @param[in] scalar_kind Target wire scalar kind.
 * @param[in] digits Total numeric digits.
 * @param[in] scale Implied fractional digits.
 * @param[in] is_signed Non-zero if signed numeric.
 * @param[in] wire_opts Optional wire options.
 * @param[out] out_bytes Destination COBOL scalar buffer.
 * @param[in] byte_cap Byte width/capacity of `out_bytes`.
 * @param[out] out_is_null Optional flag receiving `1` on SQL `NULL` (`NULL` if
 * non-nullable).
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_scalar_from_literal(
    const char *sql_lit, cobol_serde_u32_t lit_len,
    cobol_serde_scalar_kind_t scalar_kind, cobol_serde_u32_t digits,
    cobol_serde_u32_t scale, cobol_serde_i32_t is_signed,
    const cobol_serde_wire_opts_t *wire_opts, cobol_serde_u8_t *out_bytes,
    cobol_serde_u32_t byte_cap, cobol_serde_i32_t *out_is_null);

/**
 * @brief Extracts column `col_idx` from `row_hdl` into COBOL wire scalar
 * storage.
 * @param[in] row_hdl SQL row map handle.
 * @param[in] col_idx 0-based column index.
 * @param[in] scalar_kind Target wire scalar kind.
 * @param[in] digits Total numeric digits.
 * @param[in] scale Implied fractional digits.
 * @param[in] is_signed Non-zero if signed numeric.
 * @param[in] wire_opts Optional wire options.
 * @param[out] out_bytes Destination COBOL scalar buffer.
 * @param[in] byte_cap Byte width/capacity of `out_bytes`.
 * @param[out] out_is_null Optional flag receiving `1` on SQL `NULL`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_scalar_from_row(
    const cobol_serde_sql_row_t *row_hdl, cobol_serde_u32_t col_idx,
    cobol_serde_scalar_kind_t scalar_kind, cobol_serde_u32_t digits,
    cobol_serde_u32_t scale, cobol_serde_i32_t is_signed,
    const cobol_serde_wire_opts_t *wire_opts, cobol_serde_u8_t *out_bytes,
    cobol_serde_u32_t byte_cap, cobol_serde_i32_t *out_is_null);

/**
 * @brief Serializes a COBOL `OCCURS` scalar array into SQL `IN (...)` list.
 * @param[in] scalar_kind Wire scalar kind.
 * @param[in] elem_array Contiguous scalar array bytes.
 * @param[in] elem_stride Byte stride of each element.
 * @param[in] elem_count Number of elements (`>= 1`).
 * @param[in] digits Total numeric digits.
 * @param[in] scale Implied fractional digits.
 * @param[in] is_signed Non-zero if signed numeric.
 * @param[in] dialect Target SQL dialect.
 * @param[in] wire_opts Optional wire options.
 * @param[in] param_mode `INLINE` or parameterized (`?`, `$N`, `:N`).
 * @param[out] out_sql Destination `(v1, v2, ...)` SQL text buffer.
 * @param[in] sql_cap Capacity of `out_sql`.
 * @param[out] out_len Receives exact SQL text length.
 * @param[out] out_params Optional output bind-parameter handle when
 * parameterized.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_scalar_arr_to_in_list(
    cobol_serde_scalar_kind_t scalar_kind, const cobol_serde_u8_t *elem_array,
    cobol_serde_u32_t elem_stride, cobol_serde_u32_t elem_count,
    cobol_serde_u32_t digits, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, cobol_serde_sql_dialect_t dialect,
    const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_sql_param_mode_t param_mode, char *out_sql,
    cobol_serde_u32_t sql_cap, cobol_serde_u32_t *out_len,
    cobol_serde_sql_params_t **out_params);

/**
 * @brief Serializes a COBOL `OCCURS` scalar array into SQL `ARRAY[...]` or
 * PostgreSQL brace-list syntax.
 * @param[in] scalar_kind Wire scalar kind.
 * @param[in] elem_array Contiguous scalar array bytes.
 * @param[in] elem_stride Byte stride of each element.
 * @param[in] elem_count Number of elements.
 * @param[in] digits Total numeric digits.
 * @param[in] scale Implied fractional digits.
 * @param[in] is_signed Non-zero if signed numeric.
 * @param[in] brace_style Non-zero for PostgreSQL brace-list `{a,b}`, `0` for
 * `ARRAY[a,b]`.
 * @param[in] wire_opts Optional wire options.
 * @param[out] out_sql Destination SQL array literal buffer.
 * @param[in] sql_cap Capacity of `out_sql`.
 * @param[out] out_len Receives exact SQL literal length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_scalar_arr_to_pg_array(
    cobol_serde_scalar_kind_t scalar_kind, const cobol_serde_u8_t *elem_array,
    cobol_serde_u32_t elem_stride, cobol_serde_u32_t elem_count,
    cobol_serde_u32_t digits, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, cobol_serde_i32_t brace_style,
    const cobol_serde_wire_opts_t *wire_opts, char *out_sql,
    cobol_serde_u32_t sql_cap, cobol_serde_u32_t *out_len);

/**
 * @brief Hydrates a COBOL `OCCURS` scalar array from SQL `ARRAY[...]` or
 * PostgreSQL brace-list syntax.
 * @param[in] sql_arr Input SQL array literal text.
 * @param[in] sql_len Byte length of `sql_arr`.
 * @param[in] scalar_kind Target wire scalar kind.
 * @param[in] elem_stride Byte stride of each element.
 * @param[in] digits Total numeric digits.
 * @param[in] scale Implied fractional digits.
 * @param[in] is_signed Non-zero if signed numeric.
 * @param[in] wire_opts Optional wire options.
 * @param[out] out_elem_array Destination contiguous scalar array.
 * @param[in] max_elems Element capacity of `out_elem_array`.
 * @param[out] out_count Receives exact element count.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_scalar_arr_from_pg_array(
    const char *sql_arr, cobol_serde_u32_t sql_len,
    cobol_serde_scalar_kind_t scalar_kind, cobol_serde_u32_t elem_stride,
    cobol_serde_u32_t digits, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_u8_t *out_elem_array, cobol_serde_u32_t max_elems,
    cobol_serde_u32_t *out_count);

/**
 * @brief Hydrates column `col_idx` across all rows of `rowset_hdl` into an
 * `OCCURS` scalar array.
 * @param[in] rowset_hdl SQL rowset handle.
 * @param[in] col_idx 0-based column index.
 * @param[in] scalar_kind Target wire scalar kind.
 * @param[in] elem_stride Byte stride of each element.
 * @param[in] digits Total numeric digits.
 * @param[in] scale Implied fractional digits.
 * @param[in] is_signed Non-zero if signed numeric.
 * @param[in] wire_opts Optional wire options.
 * @param[out] out_elem_array Destination contiguous scalar array.
 * @param[in] max_elems Element capacity of `out_elem_array`.
 * @param[out] out_count Receives total row count.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_scalar_arr_from_rowset(
    const cobol_serde_sql_rowset_t *rowset_hdl, cobol_serde_u32_t col_idx,
    cobol_serde_scalar_kind_t scalar_kind, cobol_serde_u32_t elem_stride,
    cobol_serde_u32_t digits, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_u8_t *out_elem_array, cobol_serde_u32_t max_elems,
    cobol_serde_u32_t *out_count);

/**
 * @brief Generates dialect `CREATE TABLE` DDL from `type_hdl`.
 * @param[in] type_hdl Parsed Copybook type handle.
 * @param[in] table_name Optional SQL table name (`NULL`/`0` uses Copybook
 * name).
 * @param[in] tlen Byte length of `table_name`.
 * @param[in] dialect Target SQL dialect.
 * @param[out] out_sql Destination DDL buffer.
 * @param[in] sql_cap Capacity of `out_sql`.
 * @param[out] out_len Receives exact DDL length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_type_to_ddl(const cobol_serde_type_t *type_hdl,
                            const char *table_name, cobol_serde_u32_t tlen,
                            cobol_serde_sql_dialect_t dialect, char *out_sql,
                            cobol_serde_u32_t sql_cap,
                            cobol_serde_u32_t *out_len);

/**
 * @brief Generates a COBOL Copybook (and optional `DCLGEN`) from SQL `CREATE
 * TABLE`.
 * @param[in] sql_ddl SQL `CREATE TABLE` text.
 * @param[in] ddl_len Byte length of `sql_ddl`.
 * @param[in] fmt Target Copybook format (`FIXED` or `FREE`).
 * @param[in] emit_dclgen Non-zero to include `EXEC SQL DECLARE` & `49`
 * VARCHARs.
 * @param[out] out_cpy Destination Copybook text buffer.
 * @param[in] cpy_cap Capacity of `out_cpy`.
 * @param[out] out_len Receives exact Copybook byte length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_ddl_to_cpy(const char *sql_ddl, cobol_serde_u32_t ddl_len,
                           cobol_serde_cpy_format_t fmt,
                           cobol_serde_i32_t emit_dclgen, char *out_cpy,
                           cobol_serde_u32_t cpy_cap,
                           cobol_serde_u32_t *out_len);

/**
 * @brief Emits `INSERT INTO tbl (...) VALUES (...)` for a single COBOL `01`
 * record.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] table_name SQL table name.
 * @param[in] tlen Byte length of `table_name`.
 * @param[in] rec_buf Source wire record bytes.
 * @param[in] rec_len Byte length of `rec_buf`.
 * @param[in] ind_buf Optional DCLGEN null indicator array.
 * @param[in] ind_count Number of indicators in `ind_buf`.
 * @param[in] dialect Target SQL dialect.
 * @param[in] wire_opts Optional wire options.
 * @param[in] param_mode `INLINE` or parameterized (`?`, `$N`, `:N`).
 * @param[out] out_sql Destination SQL `INSERT` buffer.
 * @param[in] sql_cap Capacity of `out_sql`.
 * @param[out] out_len Receives exact SQL text length.
 * @param[out] out_params Optional output bind-parameter handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_to_insert(
    const cobol_serde_type_t *type_hdl, const char *table_name,
    cobol_serde_u32_t tlen, const cobol_serde_u8_t *rec_buf,
    cobol_serde_u32_t rec_len, const cobol_serde_i16_t *ind_buf,
    cobol_serde_u32_t ind_count, cobol_serde_sql_dialect_t dialect,
    const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_sql_param_mode_t param_mode, char *out_sql,
    cobol_serde_u32_t sql_cap, cobol_serde_u32_t *out_len,
    cobol_serde_sql_params_t **out_params);

/**
 * @brief Emits dialect-specific `UPSERT` (`ON CONFLICT` / `ON DUPLICATE KEY` /
 * `MERGE`).
 * @param[in] type_hdl Parsed type handle.
 * @param[in] table_name SQL table name.
 * @param[in] tlen Byte length of `table_name`.
 * @param[in] pk_col Primary key column name.
 * @param[in] pk_len Byte length of `pk_col`.
 * @param[in] rec_buf Source wire record bytes.
 * @param[in] rec_len Byte length of `rec_buf`.
 * @param[in] ind_buf Optional DCLGEN null indicator array.
 * @param[in] ind_count Number of indicators in `ind_buf`.
 * @param[in] dialect Target SQL dialect.
 * @param[in] wire_opts Optional wire options.
 * @param[in] param_mode `INLINE` or parameterized.
 * @param[out] out_sql Destination SQL `UPSERT` buffer.
 * @param[in] sql_cap Capacity of `out_sql`.
 * @param[out] out_len Receives exact SQL text length.
 * @param[out] out_params Optional output bind-parameter handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_to_upsert(
    const cobol_serde_type_t *type_hdl, const char *table_name,
    cobol_serde_u32_t tlen, const char *pk_col, cobol_serde_u32_t pk_len,
    const cobol_serde_u8_t *rec_buf, cobol_serde_u32_t rec_len,
    const cobol_serde_i16_t *ind_buf, cobol_serde_u32_t ind_count,
    cobol_serde_sql_dialect_t dialect, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_sql_param_mode_t param_mode, char *out_sql,
    cobol_serde_u32_t sql_cap, cobol_serde_u32_t *out_len,
    cobol_serde_sql_params_t **out_params);

/**
 * @brief Emits `UPDATE tbl SET ... WHERE pk = ...` for a COBOL `01` record.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] table_name SQL table name.
 * @param[in] tlen Byte length of `table_name`.
 * @param[in] pk_col Primary key column name.
 * @param[in] pk_len Byte length of `pk_col`.
 * @param[in] rec_buf Source wire record bytes.
 * @param[in] rec_len Byte length of `rec_buf`.
 * @param[in] ind_buf Optional DCLGEN null indicator array.
 * @param[in] ind_count Number of indicators in `ind_buf`.
 * @param[in] dialect Target SQL dialect.
 * @param[in] wire_opts Optional wire options.
 * @param[in] param_mode `INLINE` or parameterized.
 * @param[out] out_sql Destination SQL `UPDATE` buffer.
 * @param[in] sql_cap Capacity of `out_sql`.
 * @param[out] out_len Receives exact SQL text length.
 * @param[out] out_params Optional output bind-parameter handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_to_update(
    const cobol_serde_type_t *type_hdl, const char *table_name,
    cobol_serde_u32_t tlen, const char *pk_col, cobol_serde_u32_t pk_len,
    const cobol_serde_u8_t *rec_buf, cobol_serde_u32_t rec_len,
    const cobol_serde_i16_t *ind_buf, cobol_serde_u32_t ind_count,
    cobol_serde_sql_dialect_t dialect, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_sql_param_mode_t param_mode, char *out_sql,
    cobol_serde_u32_t sql_cap, cobol_serde_u32_t *out_len,
    cobol_serde_sql_params_t **out_params);

/**
 * @brief Emits quoted `SELECT` column projection list for `type_hdl`.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] table_alias Optional table alias prefix (`NULL`/`0` = unprefixed).
 * @param[in] alen Byte length of `table_alias`.
 * @param[in] dialect Target SQL dialect.
 * @param[out] out_sql Destination column projection buffer.
 * @param[in] sql_cap Capacity of `out_sql`.
 * @param[out] out_len Receives exact SQL text length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_to_select_cols(const cobol_serde_type_t *type_hdl,
                                   const char *table_alias,
                                   cobol_serde_u32_t alen,
                                   cobol_serde_sql_dialect_t dialect,
                                   char *out_sql, cobol_serde_u32_t sql_cap,
                                   cobol_serde_u32_t *out_len);

/**
 * @brief Dehydrates a COBOL `01` record into a driver-agnostic `sql_row_t`.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] rec_buf Source wire record bytes.
 * @param[in] rec_len Byte length of `rec_buf`.
 * @param[in] ind_buf Optional DCLGEN null indicator array.
 * @param[in] ind_count Number of indicators in `ind_buf`.
 * @param[in] wire_opts Optional wire options.
 * @param[out] out_row Receives newly allocated `cobol_serde_sql_row_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_to_row(const cobol_serde_type_t *type_hdl,
                           const cobol_serde_u8_t *rec_buf,
                           cobol_serde_u32_t rec_len,
                           const cobol_serde_i16_t *ind_buf,
                           cobol_serde_u32_t ind_count,
                           const cobol_serde_wire_opts_t *wire_opts,
                           cobol_serde_sql_row_t **out_row);

/**
 * @brief Hydrates a COBOL `01` record from a driver-agnostic `sql_row_t`.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] row_hdl Source SQL row map handle.
 * @param[in] wire_opts Optional wire options.
 * @param[in] validate_88 Non-zero to enforce level-88 domain constraints.
 * @param[out] out_rec_buf Destination wire record buffer.
 * @param[in] rec_cap Byte capacity of `out_rec_buf`.
 * @param[out] out_ind_buf Optional DCLGEN null indicator output.
 * @param[in] ind_cap Capacity of `out_ind_buf`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_from_row(
    const cobol_serde_type_t *type_hdl, const cobol_serde_sql_row_t *row_hdl,
    const cobol_serde_wire_opts_t *wire_opts, cobol_serde_i32_t validate_88,
    cobol_serde_u8_t *out_rec_buf, cobol_serde_u32_t rec_cap,
    cobol_serde_i16_t *out_ind_buf, cobol_serde_u32_t ind_cap);

/**
 * @brief Parses SQL `INSERT INTO ... VALUES (...)` or `VALUES (...)` into
 * `out_rec_buf`.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] insert_sql SQL `INSERT` or `VALUES` text.
 * @param[in] sql_len Byte length of `insert_sql`.
 * @param[in] wire_opts Optional wire options.
 * @param[in] validate_88 Non-zero to enforce level-88 domain constraints.
 * @param[out] out_rec_buf Destination wire record buffer.
 * @param[in] rec_cap Byte capacity of `out_rec_buf`.
 * @param[out] out_ind_buf Optional DCLGEN null indicator output.
 * @param[in] ind_cap Capacity of `out_ind_buf`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_from_insert_sql(
    const cobol_serde_type_t *type_hdl, const char *insert_sql,
    cobol_serde_u32_t sql_len, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_i32_t validate_88, cobol_serde_u8_t *out_rec_buf,
    cobol_serde_u32_t rec_cap, cobol_serde_i16_t *out_ind_buf,
    cobol_serde_u32_t ind_cap);

/**
 * @brief Emits multi-row batch `INSERT INTO tbl (...) VALUES (...), (...)` from
 * `rec_array`.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] table_name SQL table name.
 * @param[in] tlen Byte length of `table_name`.
 * @param[in] rec_array Contiguous `OCCURS` wire record table.
 * @param[in] row_count Number of rows (`>= 1`).
 * @param[in] dialect Target SQL dialect.
 * @param[in] wire_opts Optional wire options.
 * @param[in] param_mode `INLINE` or parameterized.
 * @param[out] out_sql Destination batch `INSERT` SQL buffer.
 * @param[in] sql_cap Capacity of `out_sql`.
 * @param[out] out_len Receives exact SQL text length.
 * @param[out] out_params Optional output bind-parameter handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_arr_to_insert(
    const cobol_serde_type_t *type_hdl, const char *table_name,
    cobol_serde_u32_t tlen, const cobol_serde_u8_t *rec_array,
    cobol_serde_u32_t row_count, cobol_serde_sql_dialect_t dialect,
    const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_sql_param_mode_t param_mode, char *out_sql,
    cobol_serde_u32_t sql_cap, cobol_serde_u32_t *out_len,
    cobol_serde_sql_params_t **out_params);

/**
 * @brief Dehydrates a contiguous `OCCURS` record array into `sql_rowset_t`.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] rec_array Contiguous wire record array.
 * @param[in] row_count Number of rows.
 * @param[in] wire_opts Optional wire options.
 * @param[out] out_rowset Receives newly allocated `cobol_serde_sql_rowset_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_arr_to_rowset(const cobol_serde_type_t *type_hdl,
                                  const cobol_serde_u8_t *rec_array,
                                  cobol_serde_u32_t row_count,
                                  const cobol_serde_wire_opts_t *wire_opts,
                                  cobol_serde_sql_rowset_t **out_rowset);

/**
 * @brief Bulk-hydrates a contiguous `OCCURS` record array from `sql_rowset_t`.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] rowset_hdl Source SQL rowset handle.
 * @param[in] wire_opts Optional wire options.
 * @param[in] validate_88 Non-zero to enforce level-88 domain constraints.
 * @param[out] out_rec_array Destination contiguous wire record table.
 * @param[in] max_rows Maximum row capacity of `out_rec_array`.
 * @param[out] out_row_count Receives exact row count.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_arr_from_rowset(const cobol_serde_type_t *type_hdl,
                                    const cobol_serde_sql_rowset_t *rowset_hdl,
                                    const cobol_serde_wire_opts_t *wire_opts,
                                    cobol_serde_i32_t validate_88,
                                    cobol_serde_u8_t *out_rec_array,
                                    cobol_serde_u32_t max_rows,
                                    cobol_serde_u32_t *out_row_count);

/**
 * @brief Parses multi-row `INSERT ... VALUES (...), (...)` dump into
 * `out_rec_array`.
 * @param[in] type_hdl Parsed type handle.
 * @param[in] sql_text Multi-row SQL `INSERT` or `VALUES` dump text.
 * @param[in] sql_len Byte length of `sql_text`.
 * @param[in] wire_opts Optional wire options.
 * @param[in] validate_88 Non-zero to enforce level-88 domain constraints.
 * @param[out] out_rec_array Destination contiguous wire record table.
 * @param[in] max_rows Maximum row capacity of `out_rec_array`.
 * @param[out] out_row_count Receives exact parsed row count.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rec_arr_from_values_sql(
    const cobol_serde_type_t *type_hdl, const char *sql_text,
    cobol_serde_u32_t sql_len, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_i32_t validate_88, cobol_serde_u8_t *out_rec_array,
    cobol_serde_u32_t max_rows, cobol_serde_u32_t *out_row_count);

/**
 * @brief Allocates a new empty driver-agnostic SQL row map handle.
 * @param[out] out_row Receives new `cobol_serde_sql_row_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_new(cobol_serde_sql_row_t **out_row);

/**
 * @brief Returns the number of columns in `row`.
 * @param[in] row SQL row handle.
 * @param[out] out_cols Receives column count.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_col_count(const cobol_serde_sql_row_t *row,
                              cobol_serde_u32_t *out_cols);

/**
 * @brief Copies column name at 0-based `col_idx` in `row` into `out_buf`.
 * @param[in] row SQL row handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact column name length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_col_name(const cobol_serde_sql_row_t *row,
                             cobol_serde_u32_t col_idx, char *out_buf,
                             cobol_serde_u32_t buf_cap,
                             cobol_serde_u32_t *out_len);

/**
 * @brief Sets or appends a `NULL` column cell on `row`.
 * @param[in,out] row SQL row handle.
 * @param[in] col_name Column name buffer.
 * @param[in] name_len Byte length of `col_name`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_set_null(cobol_serde_sql_row_t *row, const char *col_name,
                             cobol_serde_u32_t name_len);

/**
 * @brief Sets or appends a 64-bit integer column cell on `row`.
 * @param[in,out] row SQL row handle.
 * @param[in] col_name Column name buffer.
 * @param[in] name_len Byte length of `col_name`.
 * @param[in] val Signed 64-bit integer value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_set_i64(cobol_serde_sql_row_t *row, const char *col_name,
                            cobol_serde_u32_t name_len, cobol_serde_i64_t val);

/**
 * @brief Sets or appends a `double` column cell on `row`.
 * @param[in,out] row SQL row handle.
 * @param[in] col_name Column name buffer.
 * @param[in] name_len Byte length of `col_name`.
 * @param[in] val IEEE-754 double value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_set_f64(cobol_serde_sql_row_t *row, const char *col_name,
                            cobol_serde_u32_t name_len, double val);

/**
 * @brief Sets or appends an exact 38-digit decimal column cell on `row`.
 * @param[in,out] row SQL row handle.
 * @param[in] col_name Column name buffer.
 * @param[in] name_len Byte length of `col_name`.
 * @param[in] dec Exact decimal value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_set_decimal(cobol_serde_sql_row_t *row,
                                const char *col_name,
                                cobol_serde_u32_t name_len,
                                const cobol_serde_decimal_t *dec);

/**
 * @brief Sets or appends a UTF-8 string column cell on `row`.
 * @param[in,out] row SQL row handle.
 * @param[in] col_name Column name buffer.
 * @param[in] name_len Byte length of `col_name`.
 * @param[in] str_buf UTF-8 string buffer.
 * @param[in] str_len Byte length of `str_buf`.
 * @param[in] trim_spaces Non-zero to strip trailing spaces.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_set_str(cobol_serde_sql_row_t *row, const char *col_name,
                            cobol_serde_u32_t name_len, const char *str_buf,
                            cobol_serde_u32_t str_len,
                            cobol_serde_i32_t trim_spaces);

/**
 * @brief Sets or appends a raw binary BLOB column cell on `row`.
 * @param[in,out] row SQL row handle.
 * @param[in] col_name Column name buffer.
 * @param[in] name_len Byte length of `col_name`.
 * @param[in] blob_bytes Raw binary buffer.
 * @param[in] blob_len Exact byte length of `blob_bytes`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_set_blob(cobol_serde_sql_row_t *row, const char *col_name,
                             cobol_serde_u32_t name_len,
                             const cobol_serde_u8_t *blob_bytes,
                             cobol_serde_u32_t blob_len);

/**
 * @brief Inspects the value kind at 0-based `col_idx` in `row`.
 * @param[in] row SQL row handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_kind Receives `cobol_serde_sql_val_kind_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_get_type(const cobol_serde_sql_row_t *row,
                             cobol_serde_u32_t col_idx,
                             cobol_serde_sql_val_kind_t *out_kind);

/**
 * @brief Checks if column `col_idx` in `row` is SQL `NULL`.
 * @param[in] row SQL row handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_is_null Receives `1` if `NULL`, `0` otherwise.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_get_is_null(const cobol_serde_sql_row_t *row,
                                cobol_serde_u32_t col_idx,
                                cobol_serde_i32_t *out_is_null);

/**
 * @brief Reads signed 64-bit integer from column `col_idx` in `row`.
 * @param[in] row SQL row handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives signed 64-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_get_i64(const cobol_serde_sql_row_t *row,
                            cobol_serde_u32_t col_idx,
                            cobol_serde_i64_t *out_val);

/**
 * @brief Reads `double` from column `col_idx` in `row`.
 * @param[in] row SQL row handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_val Receives `double`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_get_f64(const cobol_serde_sql_row_t *row,
                            cobol_serde_u32_t col_idx, double *out_val);

/**
 * @brief Reads exact 38-digit decimal from column `col_idx` in `row`.
 * @param[in] row SQL row handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_dec Receives exact decimal value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_get_decimal(const cobol_serde_sql_row_t *row,
                                cobol_serde_u32_t col_idx,
                                cobol_serde_decimal_t *out_dec);

/**
 * @brief Reads UTF-8 string from column `col_idx` in `row` into `out_buf`.
 * @param[in] row SQL row handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact string length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_get_str(const cobol_serde_sql_row_t *row,
                            cobol_serde_u32_t col_idx, char *out_buf,
                            cobol_serde_u32_t buf_cap,
                            cobol_serde_u32_t *out_len);

/**
 * @brief Reads raw BLOB bytes from column `col_idx` in `row` into `out_blob`.
 * @param[in] row SQL row handle.
 * @param[in] col_idx 0-based column index.
 * @param[out] out_blob Destination raw byte buffer.
 * @param[in] blob_cap Capacity of `out_blob`.
 * @param[out] out_len Receives exact BLOB byte length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_get_blob(const cobol_serde_sql_row_t *row,
                             cobol_serde_u32_t col_idx,
                             cobol_serde_u8_t *out_blob,
                             cobol_serde_u32_t blob_cap,
                             cobol_serde_u32_t *out_len);

/**
 * @brief Converts `row` into an owned `JSONObject` value handle.
 * @param[in] row SQL row handle.
 * @param[out] out_val Receives newly allocated JSON object value handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_to_json_val(const cobol_serde_sql_row_t *row,
                                cobol_serde_val_t **out_val);

/**
 * @brief Builds a `cobol_serde_sql_row_t` from a `JSONObject` value handle.
 * @param[in] val Source JSON object value handle.
 * @param[out] out_row Receives newly allocated SQL row handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_from_json_val(const cobol_serde_val_t *val,
                                  cobol_serde_sql_row_t **out_row);

/**
 * @brief Frees a `cobol_serde_sql_row_t` handle.
 * @param[in] row SQL row handle to release.
 * @return `COBOL_SERDE_OK` or handle error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_row_free(cobol_serde_sql_row_t *row);

/**
 * @brief Allocates a new empty ordered `cobol_serde_sql_rowset_t` handle.
 * @param[out] out_rowset Receives new SQL rowset handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rowset_new(cobol_serde_sql_rowset_t **out_rowset);

/**
 * @brief Returns the number of rows in `rowset`.
 * @param[in] rowset SQL rowset handle.
 * @param[out] out_count Receives row count.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rowset_count(const cobol_serde_sql_rowset_t *rowset,
                             cobol_serde_u32_t *out_count);

/**
 * @brief Deep-copies `row` and appends it to `rowset`.
 * @param[in,out] rowset Target SQL rowset handle.
 * @param[in] row Source SQL row handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rowset_append(cobol_serde_sql_rowset_t *rowset,
                              const cobol_serde_sql_row_t *row);

/**
 * @brief Deep-copies the row at 0-based `row_idx` in `rowset` into `out_row`.
 * @param[in] rowset SQL rowset handle.
 * @param[in] row_idx 0-based row index.
 * @param[out] out_row Receives newly allocated row handle copy.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rowset_at(const cobol_serde_sql_rowset_t *rowset,
                          cobol_serde_u32_t row_idx,
                          cobol_serde_sql_row_t **out_row);

/**
 * @brief Converts `rowset` into a `JSONArray` of `JSONObject` rows.
 * @param[in] rowset SQL rowset handle.
 * @param[out] out_arr_val Receives newly allocated JSON array value handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rowset_to_json_val(const cobol_serde_sql_rowset_t *rowset,
                                   cobol_serde_val_t **out_arr_val);

/**
 * @brief Builds a `cobol_serde_sql_rowset_t` from a `JSONArray` of objects.
 * @param[in] arr_val Source JSON array value handle.
 * @param[out] out_rowset Receives newly allocated SQL rowset handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rowset_from_json_val(const cobol_serde_val_t *arr_val,
                                     cobol_serde_sql_rowset_t **out_rowset);

/**
 * @brief Frees a `cobol_serde_sql_rowset_t` handle and all owned rows.
 * @param[in] rowset SQL rowset handle to release.
 * @return `COBOL_SERDE_OK` or handle error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_rowset_free(cobol_serde_sql_rowset_t *rowset);

/**
 * @brief Returns the number of bound parameters in `params`.
 * @param[in] params SQL bind-parameter handle.
 * @param[out] out_count Receives parameter count.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_count(const cobol_serde_sql_params_t *params,
                             cobol_serde_u32_t *out_count);

/**
 * @brief Inspects parameter kind at 0-based `idx` in `params`.
 * @param[in] params SQL bind-parameter handle.
 * @param[in] idx 0-based parameter index.
 * @param[out] out_kind Receives `cobol_serde_sql_val_kind_t`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_get_type(const cobol_serde_sql_params_t *params,
                                cobol_serde_u32_t idx,
                                cobol_serde_sql_val_kind_t *out_kind);

/**
 * @brief Checks if parameter `idx` in `params` is SQL `NULL`.
 * @param[in] params SQL bind-parameter handle.
 * @param[in] idx 0-based parameter index.
 * @param[out] out_is_null Receives `1` if `NULL`, `0` otherwise.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_get_is_null(const cobol_serde_sql_params_t *params,
                                   cobol_serde_u32_t idx,
                                   cobol_serde_i32_t *out_is_null);

/**
 * @brief Reads signed 64-bit integer from parameter `idx` in `params`.
 * @param[in] params SQL bind-parameter handle.
 * @param[in] idx 0-based parameter index.
 * @param[out] out_val Receives signed 64-bit integer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_get_i64(const cobol_serde_sql_params_t *params,
                               cobol_serde_u32_t idx,
                               cobol_serde_i64_t *out_val);

/**
 * @brief Reads `double` from parameter `idx` in `params`.
 * @param[in] params SQL bind-parameter handle.
 * @param[in] idx 0-based parameter index.
 * @param[out] out_val Receives `double`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_get_f64(const cobol_serde_sql_params_t *params,
                               cobol_serde_u32_t idx, double *out_val);

/**
 * @brief Reads exact 38-digit decimal from parameter `idx` in `params`.
 * @param[in] params SQL bind-parameter handle.
 * @param[in] idx 0-based parameter index.
 * @param[out] out_dec Receives exact decimal value.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_get_decimal(const cobol_serde_sql_params_t *params,
                                   cobol_serde_u32_t idx,
                                   cobol_serde_decimal_t *out_dec);

/**
 * @brief Reads UTF-8 string from parameter `idx` in `params` into `out_buf`.
 * @param[in] params SQL bind-parameter handle.
 * @param[in] idx 0-based parameter index.
 * @param[out] out_buf Destination space-padded buffer.
 * @param[in] buf_cap Capacity of `out_buf`.
 * @param[out] out_len Receives exact string length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_get_str(const cobol_serde_sql_params_t *params,
                               cobol_serde_u32_t idx, char *out_buf,
                               cobol_serde_u32_t buf_cap,
                               cobol_serde_u32_t *out_len);

/**
 * @brief Reads raw BLOB bytes from parameter `idx` in `params` into `out_blob`.
 * @param[in] params SQL bind-parameter handle.
 * @param[in] idx 0-based parameter index.
 * @param[out] out_blob Destination raw byte buffer.
 * @param[in] blob_cap Capacity of `out_blob`.
 * @param[out] out_len Receives exact BLOB length.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_get_blob(const cobol_serde_sql_params_t *params,
                                cobol_serde_u32_t idx,
                                cobol_serde_u8_t *out_blob,
                                cobol_serde_u32_t blob_cap,
                                cobol_serde_u32_t *out_len);

/**
 * @brief Frees a `cobol_serde_sql_params_t` handle.
 * @param[in] params SQL bind-parameter handle to release.
 * @return `COBOL_SERDE_OK` or handle error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_sql_params_free(cobol_serde_sql_params_t *params);

/* ========================================================================= *
 * Module L: Zero-Copy C89 Interop Bridge (cobol-rest-framework & cobol-orm) *
 * ========================================================================= */

/**
 * @brief Wraps a raw `JSON_Value *` (`void *`) in a `cobol_serde_val_t` handle.
 * @param[in] raw_json_value_ptr Pointer to `JSON_Value` from `c_cdd`.
 * @param[in] take_ownership Non-zero to own & free on `val_free`, `0` to
 * borrow.
 * @param[out] out_val Receives wrapped `cobol_serde_val_t` handle.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_wrap_raw_json(void *raw_json_value_ptr,
                          cobol_serde_i32_t take_ownership,
                          cobol_serde_val_t **out_val);

/**
 * @brief Borrows the underlying `const JSON_Value *` without transferring
 * ownership.
 * @param[in] val JSON value handle.
 * @param[out] out_raw_json_value_ptr Receives `const JSON_Value *` as `const
 * void *`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_borrow_raw_json(const cobol_serde_val_t *val,
                            const void **out_raw_json_value_ptr);

/**
 * @brief Extracts ownership of `JSON_Value *` and frees the owned wrapper
 * `val`.
 * @param[in] val Owned JSON value handle (`is_owned != 0`).
 * @param[out] out_raw_json_value_ptr Receives extracted `JSON_Value *` (`void
 * *`).
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_STALE_HANDLE` if borrowed.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_take_raw_json(cobol_serde_val_t *val,
                          void **out_raw_json_value_ptr);

/**
 * @brief Borrows the synchronized `const struct cdd_type_info *` from
 * `type_hdl`.
 * @param[in] type_hdl Parsed type handle.
 * @param[out] out_cdd_type_info_ptr Receives `const struct cdd_type_info *`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_borrow_cdd_type_info(const cobol_serde_type_t *type_hdl,
                                 const void **out_cdd_type_info_ptr);

/**
 * @brief Borrows the synchronized `const struct cdd_enum_info *` from
 * `enm_hdl`.
 * @param[in] enm_hdl Enum descriptor handle.
 * @param[out] out_cdd_enum_info_ptr Receives `const struct cdd_enum_info *`.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_borrow_cdd_enum_info(const cobol_serde_enum_t *enm_hdl,
                                 const void **out_cdd_enum_info_ptr);

/**
 * @brief Registers or looks up a `(slot, gen)` pair in the 256-slot table.
 * @param[in] kind Handle kind tag.
 * @param[in] handle Active opaque handle pointer.
 * @param[out] out_slot Receives 1-based slot index (`1..256`).
 * @param[out] out_gen Receives 32-bit generation counter.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_slot_from_handle(cobol_serde_handle_kind_t kind, void *handle,
                             cobol_serde_u32_t *out_slot,
                             cobol_serde_u32_t *out_gen);

/**
 * @brief Resolves `(slot, gen)` back to its live opaque handle pointer.
 * @param[in] kind Handle kind tag.
 * @param[in] slot 1-based slot index (`1..256`).
 * @param[in] gen Expected 32-bit generation counter.
 * @param[out] out_handle Receives validated opaque handle pointer.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_HANDLE`, or
 * `STALE_HANDLE`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_handle_from_slot(cobol_serde_handle_kind_t kind,
                             cobol_serde_u32_t slot, cobol_serde_u32_t gen,
                             void **out_handle);

/* ========================================================================= *
 * Module M: 256-Slot Registry & Legacy COMMAREA / DISPLAY / COMMON Bridges  *
 * ========================================================================= */

/**
 * @brief Executes an operation via the `1088`-byte native-binary `COMMAREA`.
 * @param[in,out] commarea Single-argument `COMMAREA` block.
 * @return `COBOL_SERDE_OK` or error code (also stored in `commarea->status`).
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_commarea_dispatch(cobol_serde_commarea_t *commarea);

/**
 * @brief Executes an operation via the `1152`-byte pure ASCII `USAGE DISPLAY`
 * block.
 * @param[in,out] display_buf Endian-independent `PIC 9` / `PIC X` communication
 * area.
 * @return `COBOL_SERDE_OK` or error code (also formatted into status digits).
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_display_dispatch(char *display_buf);

/**
 * @brief Binds a shared `USAGE DISPLAY` buffer for `COBOL-60`..`COBOL-65`
 * `PERFORM`.
 * @param[in,out] buf Shared `COBOL_SERDE_DISPLAY_CA_BYTE_SIZE` buffer (or
 * `NULL`).
 * @param[in] cap Capacity of `buf` in bytes.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_comm60_bind(char *buf, cobol_serde_u32_t cap);

/**
 * @brief Executes `cobol_serde_display_dispatch` on the bound `COMMON` buffer.
 * @return `COBOL_SERDE_OK` or error code.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_comm60_exec(void);

/**
 * @brief Frees all active legacy registry handles and staging buffers.
 * @return `COBOL_SERDE_OK`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_legacy_reset(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

/** @} */

#endif /* COBOL_SERDE_FFI_H */

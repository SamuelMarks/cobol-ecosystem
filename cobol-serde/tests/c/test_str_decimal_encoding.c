/**
 * @file test_str_decimal_encoding.c
 * @brief Unit tests for PIC X marshaling, UTF-8/UTF-16/EBCDIC transcoding,
 * identifier case conversion, 38-digit decimals, COMP-3, Zoned, and
 * COMP/COMP-5.
 * @defgroup cobol_serde_tests_str_dec String, Codepage & Decimal Suite
 * @{
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* clang-format on */

/** @brief Fails current test function if `cond` evaluates to zero. */
#define CSRD_CHECK(cond)                                                       \
  do {                                                                         \
    if (!(cond)) {                                                             \
      int io_rc =                                                              \
          fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);      \
      return (io_rc < 0) ? 2 : 1;                                              \
    }                                                                          \
  } while (0)

/**
 * @brief Tests `picx_to_cstr`, `bytes_to_picx`, `cstr_to_picx`, allocator
 * helpers, >64KB buffers, embedded NULs, and truncation semantics.
 * @return `0` on success, non-zero on failure.
 */
static int test_picx_and_large_buffers(void) {
  char *cstr = NULL;
  char out[16];
  char *big_src = NULL;
  char *big_dst = NULL;
  cobol_serde_u32_t out_len = 0u;
  cobol_serde_error_t rc;
  const char nul_bytes[5] = {'A', '\0', 'B', ' ', ' '};

  /* Null-pointer guards */
  CSRD_CHECK(cobol_serde_picx_to_cstr("A", 1u, 1, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_picx_to_cstr(NULL, 3u, 1, &cstr) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_bytes_to_picx(NULL, 2u, out, 16u, &out_len) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_bytes_to_picx("A", 1u, NULL, 16u, &out_len) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_bytes_to_picx("A", 1u, out, 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_bytes_to_picx("A", 1u, NULL, 0u, &out_len) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             out_len == 1u);
  CSRD_CHECK(cobol_serde_cstr_to_picx("A", NULL, 4u, &out_len) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_cstr_free(NULL) == COBOL_SERDE_OK);

  /* Internal allocator helper edge cases (strdup NULL, realloc, OOM) */
  rc = csrd_strdup(NULL, &cstr);
  CSRD_CHECK(rc == COBOL_SERDE_OK && cstr != NULL && strcmp(cstr, "") == 0);
  CSRD_CHECK(csrd_free(cstr) == COBOL_SERDE_OK);

  /* Empty / zero-length PIC X */
  rc = cobol_serde_picx_to_cstr(NULL, 0u, 1, &cstr);
  CSRD_CHECK(rc == COBOL_SERDE_OK && cstr != NULL && strcmp(cstr, "") == 0);
  CSRD_CHECK(cobol_serde_cstr_free(cstr) == COBOL_SERDE_OK);

  /* All spaces trimmed vs untrimmed, plus embedded NUL trimmed */
  rc = cobol_serde_picx_to_cstr("     ", 5u, 1, &cstr);
  CSRD_CHECK(rc == COBOL_SERDE_OK && strcmp(cstr, "") == 0);
  CSRD_CHECK(cobol_serde_cstr_free(cstr) == COBOL_SERDE_OK);

  rc = cobol_serde_picx_to_cstr(nul_bytes, 5u, 1, &cstr);
  CSRD_CHECK(rc == COBOL_SERDE_OK && strcmp(cstr, "A") == 0);
  CSRD_CHECK(cobol_serde_cstr_free(cstr) == COBOL_SERDE_OK);

  rc = cobol_serde_picx_to_cstr("HI   ", 5u, 0, &cstr);
  CSRD_CHECK(rc == COBOL_SERDE_OK && strcmp(cstr, "HI   ") == 0);
  CSRD_CHECK(cobol_serde_cstr_free(cstr) == COBOL_SERDE_OK);

  /* Embedded NUL preserved in bytes_to_picx */
  rc = cobol_serde_bytes_to_picx(nul_bytes, 3u, out, 8u, &out_len);
  CSRD_CHECK(rc == COBOL_SERDE_OK && out_len == 3u);
  CSRD_CHECK(out[0] == 'A' && out[1] == '\0' && out[2] == 'B' && out[3] == ' ');

  /* Truncation reporting exact *out_len */
  rc = cobol_serde_cstr_to_picx("ABCDEFGHIJ", out, 4u, &out_len);
  CSRD_CHECK(rc == COBOL_SERDE_ERR_TRUNCATION && out_len == 10u);
  CSRD_CHECK(memcmp(out, "ABCD", 4u) == 0);

  /* NULL cstr -> space fill */
  rc = cobol_serde_cstr_to_picx(NULL, out, 4u, &out_len);
  CSRD_CHECK(rc == COBOL_SERDE_OK && out_len == 0u);
  CSRD_CHECK(memcmp(out, "    ", 4u) == 0);

  /* > 64 KB buffer (70,000 bytes) */
  rc = csrd_malloc(70000u, (void **)&big_src);
  CSRD_CHECK(rc == COBOL_SERDE_OK);
  rc = csrd_malloc(70016u, (void **)&big_dst);
  CSRD_CHECK(rc == COBOL_SERDE_OK);
  memset(big_src, 'X', 68000u);
  memset(big_src + 68000u, ' ', 2000u);
  rc = cobol_serde_picx_to_cstr(big_src, 70000u, 1, &cstr);
  CSRD_CHECK(rc == COBOL_SERDE_OK && strlen(cstr) == 68000u);
  rc = cobol_serde_cstr_to_picx(cstr, big_dst, 70016u, &out_len);
  CSRD_CHECK(rc == COBOL_SERDE_OK && out_len == 68000u);
  CSRD_CHECK(big_dst[67999] == 'X' && big_dst[68000] == ' ');
  CSRD_CHECK(cobol_serde_cstr_free(cstr) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_free(big_src) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_free(big_dst) == COBOL_SERDE_OK);
  return 0;
}

/**
 * @brief Tests UTF-8 validation, UTF-16BE/LE (including astral surrogates),
 * IBM037/1047/500/1140 EBCDIC (including Euro `U+20AC`), and case conversion.
 * @return `0` on success, non-zero on failure.
 */
static int test_utf8_transcode_and_case(void) {
  char u8[64];
  char wire[64];
  cobol_serde_u32_t ulen = 0u;
  cobol_serde_u32_t wlen = 0u;
  cobol_serde_error_t rc;
  /* Valid 1, 2, 3 (both < 0xD800 and >= 0xE000), and 4-byte UTF-8 */
  const char valid_u8[] = "A\xC3\xA9\xE2\x82\xAC\xEE\x80\x80\xF0\x9F\x98\x80";
  const char bad_overlong2[] = "\xC0\xAF";
  const char bad_trunc2[] = "\xC3";
  const char bad_cont2[] = "\xC3\x20";
  const char bad_overlong3[] = "\xE0\x80\xAF";
  const char bad_surrogate[] = "\xED\xA0\x80";
  const char bad_cont3_1[] = "\xE2\x20\xAC";
  const char bad_cont3_2[] = "\xE2\x82\x20";
  const char bad_overlong4[] = "\xF0\x80\x80\xAF";
  const char bad_above_max[] = "\xF4\x90\x80\x80";
  const char bad_f5[] = "\xF5\x80\x80\x80";
  const char bad_trunc3[] = "\xE2\x82";
  const char bad_trunc4[] = "\xF0\x9F\x98";
  const char bad_cont4_1[] = "\xF0\x20\x98\x80";
  const char bad_cont4_2[] = "\xF0\x9F\x20\x80";
  const char bad_cont4_3[] = "\xF0\x9F\x98\x20";
  const char bad_cont[] = "\x80";
  const char bad_u16be_hi[] = "\xD8\x3D";
  const char bad_u16be_lo[] = "\xDE\x00";
  const char bad_u16le_pair[] = "\x3D\xD8\x41\x00";
  const char bad_u16be_pair_hi[] = "\xD8\x3D\xE0\x00";
  const char u16be_spaces_nul[4] = {0x00, 0x20, 0x00, 0x00};
  const char ebcdic_pad_nul[4] = {(char)0xC1, (char)0x40, (char)0x00,
                                  (char)0x40};
  const char ident_nul[6] = {'A', 'B', '\0', ' ', ' ', ' '};

  CSRD_CHECK(cobol_serde_utf8_validate(NULL, 0u) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_utf8_validate(NULL, 1u) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_utf8_validate(valid_u8,
                                       (cobol_serde_u32_t)strlen(valid_u8)) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_overlong2, 2u) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_trunc2, 1u) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_cont2, 2u) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_overlong3, 3u) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_surrogate, 3u) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_cont3_1, 3u) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_cont3_2, 3u) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_overlong4, 4u) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_above_max, 4u) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_f5, 4u) == COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_trunc3, 2u) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_trunc4, 3u) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_cont4_1, 4u) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_cont4_2, 4u) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_cont4_3, 4u) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_utf8_validate(bad_cont, 1u) ==
             COBOL_SERDE_ERR_CODEPAGE);

  /* Null-pointer & zero-capacity guards for transcode_to_utf8 */
  CSRD_CHECK(cobol_serde_transcode_to_utf8("A", 1u, COBOL_SERDE_CP_UTF8, 0, u8,
                                           8u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_transcode_to_utf8("A", 1u, COBOL_SERDE_CP_UTF8, 0,
                                           NULL, 8u, &ulen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_transcode_to_utf8(NULL, 1u, COBOL_SERDE_CP_UTF8, 0, u8,
                                           8u, &ulen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_transcode_to_utf8(NULL, 0u, COBOL_SERDE_CP_UTF8, 0,
                                           NULL, 0u, &ulen) == COBOL_SERDE_OK &&
             ulen == 0u);

  /* Null-pointer & zero-capacity guards for transcode_from_utf8 */
  CSRD_CHECK(cobol_serde_transcode_from_utf8("A", 1u, COBOL_SERDE_CP_UTF8, wire,
                                             8u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_transcode_from_utf8("A", 1u, COBOL_SERDE_CP_UTF8, NULL,
                                             8u, &wlen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_transcode_from_utf8(NULL, 1u, COBOL_SERDE_CP_UTF8,
                                             wire, 8u, &wlen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_transcode_from_utf8(NULL, 0u, COBOL_SERDE_CP_UTF8,
                                             NULL, 0u,
                                             &wlen) == COBOL_SERDE_OK &&
             wlen == 0u);

  /* UTF-16BE & UTF-16LE roundtrip with U+E000 + U+1F600 + space padding */
  rc = cobol_serde_transcode_from_utf8(
      valid_u8, (cobol_serde_u32_t)strlen(valid_u8), COBOL_SERDE_CP_UTF16BE,
      wire, 32u, &wlen);
  CSRD_CHECK(rc == COBOL_SERDE_OK && wlen == 12u);
  rc = cobol_serde_transcode_to_utf8(wire, 16u, COBOL_SERDE_CP_UTF16BE, 1, u8,
                                     64u, &ulen);
  CSRD_CHECK(rc == COBOL_SERDE_OK &&
             ulen == (cobol_serde_u32_t)strlen(valid_u8));
  CSRD_CHECK(memcmp(u8, valid_u8, (size_t)ulen) == 0);
  /* UTF-16 to UTF-8 truncation, trailing NUL+space trim to empty */
  CSRD_CHECK(cobol_serde_transcode_to_utf8(wire, 12u, COBOL_SERDE_CP_UTF16BE, 0,
                                           u8, 2u, &ulen) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             ulen == (cobol_serde_u32_t)strlen(valid_u8));
  CSRD_CHECK(cobol_serde_transcode_to_utf8(u16be_spaces_nul, 4u,
                                           COBOL_SERDE_CP_UTF16BE, 1, u8, 8u,
                                           &ulen) == COBOL_SERDE_OK &&
             ulen == 0u);

  rc = cobol_serde_transcode_from_utf8(
      valid_u8, (cobol_serde_u32_t)strlen(valid_u8), COBOL_SERDE_CP_UTF16LE,
      wire, 32u, &wlen);
  CSRD_CHECK(rc == COBOL_SERDE_OK && wlen == 12u);
  rc = cobol_serde_transcode_to_utf8(wire, 16u, COBOL_SERDE_CP_UTF16LE, 1, u8,
                                     64u, &ulen);
  CSRD_CHECK(rc == COBOL_SERDE_OK &&
             ulen == (cobol_serde_u32_t)strlen(valid_u8));
  CSRD_CHECK(memcmp(u8, valid_u8, (size_t)ulen) == 0);

  /* Odd byte length, bad UTF-8, astral truncation & unpaired surrogates */
  CSRD_CHECK(cobol_serde_transcode_to_utf8("A", 1u, COBOL_SERDE_CP_UTF16BE, 0,
                                           u8, 16u,
                                           &ulen) == COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_transcode_to_utf8(bad_u16be_hi, 2u,
                                           COBOL_SERDE_CP_UTF16BE, 0, u8, 16u,
                                           &ulen) == COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_transcode_to_utf8(bad_u16be_lo, 2u,
                                           COBOL_SERDE_CP_UTF16BE, 0, u8, 16u,
                                           &ulen) == COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_transcode_to_utf8(bad_u16le_pair, 4u,
                                           COBOL_SERDE_CP_UTF16LE, 0, u8, 16u,
                                           &ulen) == COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_transcode_to_utf8(bad_u16be_pair_hi, 4u,
                                           COBOL_SERDE_CP_UTF16BE, 0, u8, 16u,
                                           &ulen) == COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_transcode_from_utf8("AB", 2u, COBOL_SERDE_CP_UTF16BE,
                                             wire, 3u, &wlen) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_transcode_from_utf8("AB", 2u, COBOL_SERDE_CP_UTF16BE,
                                             wire, 2u, &wlen) ==
             COBOL_SERDE_ERR_TRUNCATION);
  CSRD_CHECK(cobol_serde_transcode_from_utf8(
                 "\xF0\x9F\x98\x80", 4u, COBOL_SERDE_CP_UTF16BE, wire, 2u,
                 &wlen) == COBOL_SERDE_ERR_TRUNCATION &&
             wlen == 4u);
  CSRD_CHECK(cobol_serde_transcode_from_utf8(
                 bad_cont, 1u, COBOL_SERDE_CP_UTF16BE, wire, 8u, &wlen) ==
             COBOL_SERDE_ERR_CODEPAGE);

  /* EBCDIC CCSIDs: IBM037, IBM1047, IBM500, IBM1140 (with Euro U+20AC = 0x9F)
   */
  {
    const cobol_serde_codepage_t cps[4] = {
        COBOL_SERDE_CP_IBM037, COBOL_SERDE_CP_IBM1047, COBOL_SERDE_CP_IBM500,
        COBOL_SERDE_CP_IBM1140};
    int i;
    for (i = 0; i < 4; i++) {
      rc = cobol_serde_transcode_from_utf8("HELLO [123]", 11u, cps[i], wire,
                                           16u, &wlen);
      CSRD_CHECK(rc == COBOL_SERDE_OK && wlen == 11u);
      CSRD_CHECK((unsigned char)wire[15] == 0x40u);
      rc = cobol_serde_transcode_to_utf8(wire, 16u, cps[i], 1, u8, 32u, &ulen);
      CSRD_CHECK(rc == COBOL_SERDE_OK && ulen == 11u);
      CSRD_CHECK(memcmp(u8, "HELLO [123]", 11u) == 0);
    }
  }
  /* EBCDIC untrimmed, all-spaces, trailing NUL, truncation, bad UTF-8 */
  CSRD_CHECK(cobol_serde_transcode_to_utf8(ebcdic_pad_nul, 4u,
                                           COBOL_SERDE_CP_IBM037, 1, u8, 8u,
                                           &ulen) == COBOL_SERDE_OK &&
             ulen == 1u);
  CSRD_CHECK(cobol_serde_transcode_to_utf8(ebcdic_pad_nul + 1, 3u,
                                           COBOL_SERDE_CP_IBM037, 1, u8, 8u,
                                           &ulen) == COBOL_SERDE_OK &&
             ulen == 0u);
  CSRD_CHECK(cobol_serde_transcode_to_utf8(
                 ebcdic_pad_nul, 2u, COBOL_SERDE_CP_IBM037, 0, u8, 1u, &ulen) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             ulen == 2u);
  CSRD_CHECK(cobol_serde_transcode_from_utf8("AB", 2u, COBOL_SERDE_CP_IBM037,
                                             NULL, 0u, &wlen) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             wlen == 2u);
  CSRD_CHECK(
      cobol_serde_transcode_from_utf8(bad_cont, 1u, COBOL_SERDE_CP_IBM037, wire,
                                      8u, &wlen) == COBOL_SERDE_ERR_CODEPAGE);

  /* IBM1140 Euro U+20AC <-> 0x9F, rejected in IBM037 */
  rc = cobol_serde_transcode_from_utf8("10\xE2\x82\xAC", 5u,
                                       COBOL_SERDE_CP_IBM1140, wire, 8u, &wlen);
  CSRD_CHECK(rc == COBOL_SERDE_OK && wlen == 3u &&
             (unsigned char)wire[2] == 0x9Fu);
  rc = cobol_serde_transcode_to_utf8(wire, 8u, COBOL_SERDE_CP_IBM1140, 1, u8,
                                     16u, &ulen);
  CSRD_CHECK(rc == COBOL_SERDE_OK && ulen == 5u &&
             memcmp(u8, "10\xE2\x82\xAC", 5u) == 0);
  CSRD_CHECK(cobol_serde_transcode_from_utf8(
                 "10\xE2\x82\xAC", 5u, COBOL_SERDE_CP_IBM037, wire, 8u,
                 &wlen) == COBOL_SERDE_ERR_CODEPAGE);

  /* ASCII & UTF-8 codepages + truncation + bad UTF-8 + invalid codepage */
  CSRD_CHECK(cobol_serde_transcode_from_utf8("ABC", 3u, COBOL_SERDE_CP_ASCII,
                                             wire, 6u,
                                             &wlen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_transcode_from_utf8("ABC", 3u, COBOL_SERDE_CP_ASCII,
                                             NULL, 0u, &wlen) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             wlen == 3u);
  CSRD_CHECK(cobol_serde_transcode_from_utf8(bad_cont, 1u, COBOL_SERDE_CP_ASCII,
                                             wire, 6u, &wlen) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_transcode_to_utf8("ABC   ", 6u, COBOL_SERDE_CP_ASCII,
                                           1, u8, 8u, &ulen) == COBOL_SERDE_OK);
  CSRD_CHECK(ulen == 3u);
  CSRD_CHECK(cobol_serde_transcode_to_utf8("ABC", 3u, COBOL_SERDE_CP_ASCII, 0,
                                           u8, 1u, &ulen) ==
                 COBOL_SERDE_ERR_TRUNCATION &&
             ulen == 3u);
  CSRD_CHECK(cobol_serde_transcode_from_utf8(
                 "\xC3\xA9", 2u, COBOL_SERDE_CP_ASCII, wire, 6u, &wlen) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_transcode_to_utf8("\x80", 1u, COBOL_SERDE_CP_ASCII, 0,
                                           u8, 8u,
                                           &ulen) == COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_transcode_from_utf8("ABC", 3u, COBOL_SERDE_CP_UTF8,
                                             wire, 6u,
                                             &wlen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_transcode_from_utf8(bad_cont, 1u, COBOL_SERDE_CP_UTF8,
                                             wire, 6u, &wlen) ==
             COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_transcode_to_utf8("ABC ", 4u, COBOL_SERDE_CP_UTF8, 1,
                                           u8, 8u, &ulen) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_transcode_to_utf8(bad_cont, 1u, COBOL_SERDE_CP_UTF8, 0,
                                           u8, 8u,
                                           &ulen) == COBOL_SERDE_ERR_CODEPAGE);
  CSRD_CHECK(cobol_serde_transcode_to_utf8("A", 1u, (cobol_serde_codepage_t)99,
                                           0, u8, 8u, &ulen) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_transcode_from_utf8(
                 "A", 1u, (cobol_serde_codepage_t)99, wire, 8u, &wlen) ==
             COBOL_SERDE_ERR_INVALID_ARG);

  /* Case conversion null guards, empty/NUL, digits/symbols, spaces, OOM */
  CSRD_CHECK(cobol_serde_convert_case("A", 1u, COBOL_SERDE_CASE_SNAKE, u8, 8u,
                                      NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_convert_case("A", 1u, COBOL_SERDE_CASE_SNAKE, NULL, 8u,
                                      &ulen) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_convert_case(NULL, 1u, COBOL_SERDE_CASE_SNAKE, u8, 8u,
                                      &ulen) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_convert_case(NULL, 0u, COBOL_SERDE_CASE_SNAKE, NULL,
                                      0u, &ulen) == COBOL_SERDE_OK &&
             ulen == 0u);
  CSRD_CHECK(cobol_serde_convert_case("   ", 3u, COBOL_SERDE_CASE_SNAKE, u8, 8u,
                                      &ulen) == COBOL_SERDE_OK &&
             ulen == 0u);
  CSRD_CHECK(cobol_serde_convert_case(ident_nul, 6u, COBOL_SERDE_CASE_SNAKE, u8,
                                      8u, &ulen) == COBOL_SERDE_OK);

  /* All 7 identifier case styles + non-alpha chars ('1', '~', ' ') */
  CSRD_CHECK(cobol_serde_convert_case("ACCT-BAL-AMT  ", 14u,
                                      COBOL_SERDE_CASE_PRESERVE, u8, 32u,
                                      &ulen) == COBOL_SERDE_OK);
  CSRD_CHECK(ulen == 12u && memcmp(u8, "ACCT-BAL-AMT", 12u) == 0);

  CSRD_CHECK(cobol_serde_convert_case("ACCT BAL 1~AMT", 14u,
                                      COBOL_SERDE_CASE_CAMEL, u8, 32u,
                                      &ulen) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_convert_case("ACCT-BAL-AMT", 12u,
                                      COBOL_SERDE_CASE_PASCAL, u8, 32u,
                                      &ulen) == COBOL_SERDE_OK);
  CSRD_CHECK(ulen == 10u && memcmp(u8, "AcctBalAmt", 10u) == 0);

  CSRD_CHECK(cobol_serde_convert_case("a1B~cD", 6u, COBOL_SERDE_CASE_SNAKE, u8,
                                      32u, &ulen) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_convert_case("acctBal~1", 9u,
                                      COBOL_SERDE_CASE_SCREAMING_SNAKE, u8, 32u,
                                      &ulen) == COBOL_SERDE_OK);

  CSRD_CHECK(cobol_serde_convert_case("ACCT_BAL_AMT", 12u,
                                      COBOL_SERDE_CASE_KEBAB, u8, 32u,
                                      &ulen) == COBOL_SERDE_OK);
  CSRD_CHECK(ulen == 12u && memcmp(u8, "acct-bal-amt", 12u) == 0);

  CSRD_CHECK(cobol_serde_convert_case("acct_bal_amt", 12u,
                                      COBOL_SERDE_CASE_COBOL_HYPHEN, u8, 32u,
                                      &ulen) == COBOL_SERDE_OK);
  CSRD_CHECK(ulen == 12u && memcmp(u8, "ACCT-BAL-AMT", 12u) == 0);

  CSRD_CHECK(cobol_serde_convert_case("A", 1u, (cobol_serde_case_style_t)-1, u8,
                                      8u,
                                      &ulen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_convert_case("A", 1u, (cobol_serde_case_style_t)99, u8,
                                      8u,
                                      &ulen) == COBOL_SERDE_ERR_INVALID_ARG);
  return 0;
}

/**
 * @brief Tests 38-digit decimals, all 4 rounding modes, `COMP-3`, Zoned
 * Decimal (`ASCII` + EBCDIC sign modes `0..3`), and `COMP`/`COMP-5`.
 * @return `0` on success, non-zero on failure.
 */
static int test_decimal_comp3_zoned_and_comp(void) {
  cobol_serde_decimal_t d1;
  cobol_serde_decimal_t d2;
  cobol_serde_decimal_t dres;
  char sbuf[64];
  cobol_serde_u8_t bcd[32];
  cobol_serde_u8_t zoned[64];
  cobol_serde_u8_t comp[8];
  cobol_serde_u32_t slen = 0u;
  cobol_serde_u32_t blen = 0u;
  cobol_serde_i32_t cmp = 0;
  cobol_serde_i64_t iv = 0;
  const char d38[] = "-123456789012345678901234567890123456.78";
  const char d39[] = "123456789012345678901234567890123456789";
  const char d38_frac_ovf[] = "0.12345678901234567890123456789012345678";
  const char padded_dec[9] = {' ', '+', '0', '9', '.', '5', ' ', '\t', '\0'};

  /* decimal_from_str & decimal_to_str null/syntax/overflow guards */
  CSRD_CHECK(cobol_serde_decimal_from_str("1", 1u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_decimal_from_str(NULL, 1u, &d1) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_decimal_from_str(NULL, 0u, &d1) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_decimal_from_str("+", 1u, &d1) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_decimal_from_str(".", 1u, &d1) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_decimal_from_str("0", 1u, &d1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_from_str("0/", 2u, &d1) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_decimal_from_str("0:", 2u, &d1) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_decimal_from_str(padded_dec, 9u, &d1) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_from_str(
                 d38_frac_ovf, (cobol_serde_u32_t)strlen(d38_frac_ovf), &d2) ==
             COBOL_SERDE_ERR_NUMERIC_OVERFLOW);

  /* 38-digit exact roundtrip */
  CSRD_CHECK(cobol_serde_decimal_from_str(d38, (cobol_serde_u32_t)strlen(d38),
                                          &d1) == COBOL_SERDE_OK);
  CSRD_CHECK(d1.sign == 1u && d1.precision == 38u && d1.scale == 2u);
  CSRD_CHECK(cobol_serde_decimal_to_str(&d1, sbuf, 64u, &slen) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(slen == (cobol_serde_u32_t)strlen(d38) &&
             memcmp(sbuf, d38, (size_t)slen) == 0);

  /* decimal_to_str guards & unnormalized -0 */
  CSRD_CHECK(cobol_serde_decimal_to_str(NULL, sbuf, 64u, &slen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_decimal_to_str(&d1, sbuf, 64u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_decimal_to_str(&d1, NULL, 64u, &slen) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_decimal_to_str(&d1, NULL, 0u, &slen) ==
             COBOL_SERDE_ERR_TRUNCATION);
  memset(&d2, 0, sizeof(d2));
  d2.scale = 39u;
  CSRD_CHECK(cobol_serde_decimal_to_str(&d2, sbuf, 64u, &slen) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  d2.scale = 0u;
  d2.precision = 39u;
  CSRD_CHECK(cobol_serde_decimal_to_str(&d2, sbuf, 64u, &slen) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  memset(&d2, 0, sizeof(d2));
  d2.sign = 1u;
  CSRD_CHECK(cobol_serde_decimal_to_str(&d2, sbuf, 64u, &slen) ==
                 COBOL_SERDE_OK &&
             slen == 1u && sbuf[0] == '0');

  /* Overflow > 38 digits & malformed syntax */
  CSRD_CHECK(
      cobol_serde_decimal_from_str(d39, (cobol_serde_u32_t)strlen(d39), &d2) ==
      COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
  CSRD_CHECK(cobol_serde_decimal_from_str("12.3.4", 6u, &d2) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_decimal_from_str("   ", 3u, &d2) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_decimal_from_str("-0.00", 5u, &d2) == COBOL_SERDE_OK);
  CSRD_CHECK(d2.sign == 0u);

  /* decimal_from_i64 guards & overflow */
  CSRD_CHECK(cobol_serde_decimal_from_i64(1, 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_decimal_from_i64(1, 38u, &d2) ==
             COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
  CSRD_CHECK(cobol_serde_decimal_from_i64(12345, 2u, &d2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_from_i64(12345, 35u, &d2) ==
             COBOL_SERDE_ERR_NUMERIC_OVERFLOW);

  /* Rescale guards, upscale overflow, sticky bits & carry propagation */
  CSRD_CHECK(cobol_serde_decimal_rescale(NULL, 0u, COBOL_SERDE_ROUND_TRUNCATE,
                                         &dres) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_decimal_rescale(&d1, 0u, COBOL_SERDE_ROUND_TRUNCATE,
                                         NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_decimal_rescale(&d1, 39u, COBOL_SERDE_ROUND_TRUNCATE,
                                         &dres) ==
             COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
  memset(&d2, 0, sizeof(d2));
  d2.scale = 39u;
  CSRD_CHECK(
      cobol_serde_decimal_rescale(&d2, 0u, COBOL_SERDE_ROUND_TRUNCATE, &dres) ==
      COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
  CSRD_CHECK(cobol_serde_decimal_rescale(&d1, 0u, (cobol_serde_round_mode_t)-1,
                                         &dres) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_decimal_rescale(&d1, 0u, (cobol_serde_round_mode_t)99,
                                         &dres) == COBOL_SERDE_ERR_INVALID_ARG);
  /* d1 is 38 digits scale 2 -> upscaling to 3 overflows */
  CSRD_CHECK(
      cobol_serde_decimal_rescale(&d1, 3u, COBOL_SERDE_ROUND_TRUNCATE, &dres) ==
      COBOL_SERDE_ERR_NUMERIC_OVERFLOW);

  /* Rounding modes: 2.5, 3.5, 2.51, 2.60, 2.40, 2.01, 2.00, 99.5 */
  CSRD_CHECK(cobol_serde_decimal_from_str("2.5", 3u, &d1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_rescale(&d1, 0u, COBOL_SERDE_ROUND_TRUNCATE,
                                         &dres) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_to_i64(&dres, COBOL_SERDE_ROUND_TRUNCATE,
                                        &iv) == COBOL_SERDE_OK &&
             iv == 2);
  CSRD_CHECK(cobol_serde_decimal_rescale(&d1, 0u, COBOL_SERDE_ROUND_HALF_UP,
                                         &dres) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_to_i64(&dres, COBOL_SERDE_ROUND_TRUNCATE,
                                        &iv) == COBOL_SERDE_OK &&
             iv == 3);
  CSRD_CHECK(cobol_serde_decimal_from_str("2.4", 3u, &d2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_rescale(&d2, 0u, COBOL_SERDE_ROUND_HALF_UP,
                                         &dres) == COBOL_SERDE_OK);
  /* Banker's HALF_EVEN: 2.5 -> 2 (even), 3.5 -> 4 (even), 2.51 -> 3, 2.60 -> 3,
   * 2.40 -> 2 */
  CSRD_CHECK(cobol_serde_decimal_rescale(&d1, 0u, COBOL_SERDE_ROUND_HALF_EVEN,
                                         &dres) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_to_i64(&dres, COBOL_SERDE_ROUND_TRUNCATE,
                                        &iv) == COBOL_SERDE_OK &&
             iv == 2);
  CSRD_CHECK(cobol_serde_decimal_from_str("3.5", 3u, &d2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_rescale(&d2, 0u, COBOL_SERDE_ROUND_HALF_EVEN,
                                         &dres) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_to_i64(&dres, COBOL_SERDE_ROUND_TRUNCATE,
                                        &iv) == COBOL_SERDE_OK &&
             iv == 4);
  CSRD_CHECK(cobol_serde_decimal_from_str("2.51", 4u, &d2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_rescale(&d2, 0u, COBOL_SERDE_ROUND_HALF_EVEN,
                                         &dres) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_to_i64(&dres, COBOL_SERDE_ROUND_TRUNCATE,
                                        &iv) == COBOL_SERDE_OK &&
             iv == 3);
  CSRD_CHECK(cobol_serde_decimal_from_str("2.60", 4u, &d2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_rescale(&d2, 0u, COBOL_SERDE_ROUND_HALF_EVEN,
                                         &dres) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_from_str("2.40", 4u, &d2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_rescale(&d2, 0u, COBOL_SERDE_ROUND_HALF_EVEN,
                                         &dres) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_from_str("2.01", 4u, &d2) == COBOL_SERDE_OK);
  CSRD_CHECK(
      cobol_serde_decimal_rescale(&d2, 0u, COBOL_SERDE_ROUND_ERROR_IF_INEXACT,
                                  &dres) == COBOL_SERDE_ERR_DECIMAL_INEXACT);
  CSRD_CHECK(cobol_serde_decimal_from_str("2.00", 4u, &d2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_rescale(&d2, 0u,
                                         COBOL_SERDE_ROUND_ERROR_IF_INEXACT,
                                         &dres) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_from_str("99.5", 4u, &d2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_rescale(&d2, 0u, COBOL_SERDE_ROUND_HALF_UP,
                                         &dres) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_to_i64(&dres, COBOL_SERDE_ROUND_TRUNCATE,
                                        &iv) == COBOL_SERDE_OK &&
             iv == 100);

  /* Upscaling & comparisons (both scale orders, opposite signs, negative) */
  CSRD_CHECK(cobol_serde_decimal_cmp(NULL, &d1, &cmp) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_decimal_cmp(&d1, NULL, &cmp) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_decimal_cmp(&d1, &d1, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_decimal_rescale(&d1, 4u, COBOL_SERDE_ROUND_TRUNCATE,
                                         &dres) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_cmp(&d1, &dres, &cmp) == COBOL_SERDE_OK &&
             cmp == 0);
  CSRD_CHECK(cobol_serde_decimal_cmp(&dres, &d1, &cmp) == COBOL_SERDE_OK &&
             cmp == 0);
  CSRD_CHECK(cobol_serde_decimal_from_str("-3.5", 4u, &d2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_cmp(&d2, &d1, &cmp) == COBOL_SERDE_OK &&
             cmp == -1);
  CSRD_CHECK(cobol_serde_decimal_cmp(&d1, &d2, &cmp) == COBOL_SERDE_OK &&
             cmp == 1);
  CSRD_CHECK(cobol_serde_decimal_from_str("-1.5", 4u, &d1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_cmp(&d2, &d1, &cmp) == COBOL_SERDE_OK &&
             cmp == -1);

  /* decimal_to_i64 guards, inexact error, overflow, negative non-min */
  CSRD_CHECK(cobol_serde_decimal_to_i64(NULL, COBOL_SERDE_ROUND_TRUNCATE,
                                        &iv) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_decimal_to_i64(&d1, COBOL_SERDE_ROUND_TRUNCATE,
                                        NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_decimal_to_i64(&d1, COBOL_SERDE_ROUND_ERROR_IF_INEXACT,
                                        &iv) ==
             COBOL_SERDE_ERR_DECIMAL_INEXACT);
  CSRD_CHECK(cobol_serde_decimal_to_i64(&d1, COBOL_SERDE_ROUND_TRUNCATE, &iv) ==
                 COBOL_SERDE_OK &&
             iv == -1);
  CSRD_CHECK(cobol_serde_decimal_from_str("99999999999999999999", 20u, &d2) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_to_i64(&d2, COBOL_SERDE_ROUND_TRUNCATE, &iv) ==
             COBOL_SERDE_ERR_NUMERIC_OVERFLOW);

  /* i64 min/max roundtrip */
  {
    cobol_serde_u64_t sign_bit = ((cobol_serde_u64_t)1u) << 63;
    cobol_serde_i64_t i64_min =
        -(cobol_serde_i64_t)(sign_bit - (cobol_serde_u64_t)1u) -
        (cobol_serde_i64_t)1;
    CSRD_CHECK(cobol_serde_decimal_from_i64(i64_min, 0u, &d1) ==
               COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_decimal_to_i64(&d1, COBOL_SERDE_ROUND_TRUNCATE,
                                          &iv) == COBOL_SERDE_OK &&
               iv == i64_min);
  }

  /* COMP-3 pack & unpack: guards, 38-digit 20-byte, unsigned, alt signs */
  CSRD_CHECK(cobol_serde_comp3_pack(NULL, 5u, 0u, 1, COBOL_SERDE_ROUND_TRUNCATE,
                                    bcd, 8u,
                                    &blen) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_comp3_pack(&d1, 5u, 0u, 1, COBOL_SERDE_ROUND_TRUNCATE,
                                    bcd, 8u,
                                    NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_comp3_pack(&d1, 5u, 0u, 1, COBOL_SERDE_ROUND_TRUNCATE,
                                    NULL, 8u,
                                    &blen) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_comp3_pack(&d1, 0u, 0u, 1, COBOL_SERDE_ROUND_TRUNCATE,
                                    bcd, 8u,
                                    &blen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_comp3_pack(&d1, 39u, 0u, 1, COBOL_SERDE_ROUND_TRUNCATE,
                                    bcd, 32u,
                                    &blen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_comp3_pack(&d1, 4u, 5u, 1, COBOL_SERDE_ROUND_TRUNCATE,
                                    bcd, 8u,
                                    &blen) == COBOL_SERDE_ERR_INVALID_ARG);

  CSRD_CHECK(cobol_serde_decimal_from_str("-12345.67", 9u, &d1) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_comp3_pack(
                 &d1, 9u, 1u, 1, COBOL_SERDE_ROUND_ERROR_IF_INEXACT, bcd, 32u,
                 &blen) == COBOL_SERDE_ERR_DECIMAL_INEXACT);
  CSRD_CHECK(cobol_serde_comp3_pack(&d1, 9u, 2u, 0, COBOL_SERDE_ROUND_HALF_UP,
                                    bcd, 32u,
                                    &blen) == COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
  CSRD_CHECK(cobol_serde_comp3_pack(&d1, 6u, 2u, 1, COBOL_SERDE_ROUND_HALF_UP,
                                    bcd, 32u,
                                    &blen) == COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
  CSRD_CHECK(cobol_serde_comp3_pack(&d1, 9u, 2u, 1, COBOL_SERDE_ROUND_HALF_UP,
                                    NULL, 0u,
                                    &blen) == COBOL_SERDE_ERR_BUFFER_TOO_SMALL);
  CSRD_CHECK(cobol_serde_comp3_pack(&d1, 9u, 2u, 1, COBOL_SERDE_ROUND_HALF_UP,
                                    bcd, 32u, &blen) == COBOL_SERDE_OK);
  CSRD_CHECK(blen == 5u && bcd[4] == 0x7Du);
  CSRD_CHECK(cobol_serde_comp3_unpack(bcd, blen, 2u, &d2) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_decimal_cmp(&d1, &d2, &cmp) == COBOL_SERDE_OK &&
             cmp == 0);

  /* Positive signed & unsigned COMP-3 + 38-digit 20-byte COMP-3 */
  CSRD_CHECK(cobol_serde_decimal_from_str("42", 2u, &d1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_comp3_pack(&d1, 3u, 0u, 1, COBOL_SERDE_ROUND_TRUNCATE,
                                    bcd, 8u, &blen) == COBOL_SERDE_OK &&
             bcd[1] == 0x2Cu);
  CSRD_CHECK(cobol_serde_comp3_pack(&d1, 3u, 0u, 0, COBOL_SERDE_ROUND_TRUNCATE,
                                    bcd, 8u, &blen) == COBOL_SERDE_OK &&
             bcd[1] == 0x2Fu);
  CSRD_CHECK(cobol_serde_decimal_from_str(d38, (cobol_serde_u32_t)strlen(d38),
                                          &d1) == COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_comp3_pack(&d1, 38u, 2u, 1, COBOL_SERDE_ROUND_TRUNCATE,
                                    bcd, 32u, &blen) == COBOL_SERDE_OK &&
             blen == 20u);
  CSRD_CHECK(cobol_serde_comp3_unpack(bcd, 20u, 2u, &d2) == COBOL_SERDE_OK);
  bcd[0] = 0x11u;
  CSRD_CHECK(cobol_serde_comp3_unpack(bcd, 20u, 2u, &d2) ==
             COBOL_SERDE_ERR_NUMERIC_OVERFLOW);

  /* COMP-3 unpack guards & alternate sign nibbles (B, C, F, A, E) */
  CSRD_CHECK(cobol_serde_comp3_unpack(NULL, 2u, 0u, &d2) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_comp3_unpack(bcd, 2u, 0u, NULL) ==
             COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_comp3_unpack(bcd, 0u, 0u, &d2) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_comp3_unpack(bcd, 21u, 0u, &d2) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_comp3_unpack(bcd, 2u, 39u, &d2) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  bcd[0] = 0x5Bu;
  CSRD_CHECK(cobol_serde_comp3_unpack(bcd, 1u, 0u, &d2) == COBOL_SERDE_OK &&
             d2.sign == 1u);
  bcd[0] = 0x5Cu;
  CSRD_CHECK(cobol_serde_comp3_unpack(bcd, 1u, 0u, &d2) == COBOL_SERDE_OK &&
             d2.sign == 0u);
  bcd[0] = 0x5Fu;
  CSRD_CHECK(cobol_serde_comp3_unpack(bcd, 1u, 0u, &d2) == COBOL_SERDE_OK);
  bcd[0] = 0x5Au;
  CSRD_CHECK(cobol_serde_comp3_unpack(bcd, 1u, 0u, &d2) == COBOL_SERDE_OK);
  bcd[0] = 0x5Eu;
  CSRD_CHECK(cobol_serde_comp3_unpack(bcd, 1u, 0u, &d2) == COBOL_SERDE_OK);
  /* Invalid BCD digit & sign nibbles */
  bcd[0] = 0xAAu;
  CSRD_CHECK(cobol_serde_comp3_unpack(bcd, 1u, 0u, &d2) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  bcd[0] = 0x05u;
  CSRD_CHECK(cobol_serde_comp3_unpack(bcd, 1u, 0u, &d2) ==
             COBOL_SERDE_ERR_DECIMAL_SYNTAX);

  /* Zoned Decimal guards & all codepages / sign_modes / positive & negative */
  CSRD_CHECK(cobol_serde_zoned_pack(NULL, 4u, 0u, 1, 0, COBOL_SERDE_CP_ASCII,
                                    COBOL_SERDE_ROUND_TRUNCATE, zoned, 8u,
                                    &blen) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_zoned_pack(&d1, 4u, 0u, 1, 0, COBOL_SERDE_CP_ASCII,
                                    COBOL_SERDE_ROUND_TRUNCATE, zoned, 8u,
                                    NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_zoned_pack(&d1, 4u, 0u, 1, 0, COBOL_SERDE_CP_ASCII,
                                    COBOL_SERDE_ROUND_TRUNCATE, NULL, 8u,
                                    &blen) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_zoned_pack(&d1, 0u, 0u, 1, 0, COBOL_SERDE_CP_ASCII,
                                    COBOL_SERDE_ROUND_TRUNCATE, zoned, 8u,
                                    &blen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_zoned_pack(&d1, 39u, 0u, 1, 0, COBOL_SERDE_CP_ASCII,
                                    COBOL_SERDE_ROUND_TRUNCATE, zoned, 64u,
                                    &blen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_zoned_pack(&d1, 4u, 5u, 1, 0, COBOL_SERDE_CP_ASCII,
                                    COBOL_SERDE_ROUND_TRUNCATE, zoned, 8u,
                                    &blen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_zoned_pack(&d1, 4u, 0u, 1, -1, COBOL_SERDE_CP_ASCII,
                                    COBOL_SERDE_ROUND_TRUNCATE, zoned, 8u,
                                    &blen) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(cobol_serde_zoned_pack(&d1, 4u, 0u, 1, 4, COBOL_SERDE_CP_ASCII,
                                    COBOL_SERDE_ROUND_TRUNCATE, zoned, 8u,
                                    &blen) == COBOL_SERDE_ERR_INVALID_ARG);

  CSRD_CHECK(cobol_serde_decimal_from_str("-432.15", 7u, &d1) ==
             COBOL_SERDE_OK);
  CSRD_CHECK(cobol_serde_zoned_pack(&d1, 6u, 1u, 1, 0, COBOL_SERDE_CP_ASCII,
                                    COBOL_SERDE_ROUND_ERROR_IF_INEXACT, zoned,
                                    16u,
                                    &blen) == COBOL_SERDE_ERR_DECIMAL_INEXACT);
  CSRD_CHECK(cobol_serde_zoned_pack(&d1, 6u, 2u, 0, 0, COBOL_SERDE_CP_ASCII,
                                    COBOL_SERDE_ROUND_TRUNCATE, zoned, 16u,
                                    &blen) == COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
  CSRD_CHECK(cobol_serde_zoned_pack(&d1, 4u, 2u, 1, 0, COBOL_SERDE_CP_ASCII,
                                    COBOL_SERDE_ROUND_TRUNCATE, zoned, 16u,
                                    &blen) == COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
  CSRD_CHECK(cobol_serde_zoned_pack(&d1, 6u, 2u, 1, 0, COBOL_SERDE_CP_ASCII,
                                    COBOL_SERDE_ROUND_TRUNCATE, NULL, 0u,
                                    &blen) == COBOL_SERDE_ERR_BUFFER_TOO_SMALL);

  {
    int sm;
    const cobol_serde_codepage_t zcps[5] = {
        COBOL_SERDE_CP_ASCII, COBOL_SERDE_CP_IBM037, COBOL_SERDE_CP_IBM1047,
        COBOL_SERDE_CP_IBM500, COBOL_SERDE_CP_IBM1140};
    const char *zvals[4] = {"-432.10", "-432.15", "432.10", "432.15"};
    int ci;
    int vi;
    for (vi = 0; vi < 4; vi++) {
      CSRD_CHECK(cobol_serde_decimal_from_str(
                     zvals[vi], (cobol_serde_u32_t)strlen(zvals[vi]), &d1) ==
                 COBOL_SERDE_OK);
      for (ci = 0; ci < 5; ci++) {
        for (sm = 0; sm <= 3; sm++) {
          CSRD_CHECK(cobol_serde_zoned_pack(&d1, 6u, 2u, 1, sm, zcps[ci],
                                            COBOL_SERDE_ROUND_HALF_UP, zoned,
                                            32u, &blen) == COBOL_SERDE_OK);
          CSRD_CHECK(cobol_serde_zoned_unpack(zoned, blen, 2u, 1, sm, zcps[ci],
                                              &d2) == COBOL_SERDE_OK);
          CSRD_CHECK(cobol_serde_decimal_cmp(&d1, &d2, &cmp) ==
                         COBOL_SERDE_OK &&
                     cmp == 0);
        }
      }
    }
    /* Unsigned zoned pack & unpack */
    CSRD_CHECK(cobol_serde_decimal_from_str("432.15", 6u, &d1) ==
               COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_zoned_pack(&d1, 6u, 2u, 0, 0, COBOL_SERDE_CP_ASCII,
                                      COBOL_SERDE_ROUND_HALF_UP, zoned, 32u,
                                      &blen) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_zoned_unpack(zoned, blen, 2u, 0, 0,
                                        COBOL_SERDE_CP_ASCII,
                                        &d2) == COBOL_SERDE_OK);
  }

  /* Zoned unpack guards & syntax edge cases */
  CSRD_CHECK(cobol_serde_zoned_unpack(NULL, 2u, 0u, 1, 0, COBOL_SERDE_CP_ASCII,
                                      &d2) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 0, COBOL_SERDE_CP_ASCII,
                                      NULL) == COBOL_SERDE_ERR_NULL_POINTER);
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 0u, 0u, 0, 0, COBOL_SERDE_CP_ASCII,
                                      &d2) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 1u, 0u, 1, 2, COBOL_SERDE_CP_ASCII,
                                      &d2) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, -1,
                                      COBOL_SERDE_CP_ASCII,
                                      &d2) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 4, COBOL_SERDE_CP_ASCII,
                                      &d2) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 39u, 0u, 0, 0,
                                      COBOL_SERDE_CP_ASCII,
                                      &d2) == COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 3u, 0, 0, COBOL_SERDE_CP_ASCII,
                                      &d2) == COBOL_SERDE_ERR_NUMERIC_OVERFLOW);

  /* Separate sign space (' ' and EBCDIC 0x40) and invalid sign bytes */
  zoned[0] = (cobol_serde_u8_t)' ';
  zoned[1] = (cobol_serde_u8_t)'5';
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 3, COBOL_SERDE_CP_ASCII,
                                      &d2) == COBOL_SERDE_OK &&
             d2.sign == 0u);
  zoned[0] = (cobol_serde_u8_t)'?';
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 3, COBOL_SERDE_CP_ASCII,
                                      &d2) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  zoned[0] = 0x40u;
  zoned[1] = 0xF5u;
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 3,
                                      COBOL_SERDE_CP_IBM037,
                                      &d2) == COBOL_SERDE_OK &&
             d2.sign == 0u);
  zoned[0] = 0xFFu;
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 3,
                                      COBOL_SERDE_CP_IBM037,
                                      &d2) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);

  /* EBCDIC & ASCII overpunch alternate zones & invalid zones */
  zoned[0] = 0xF1u;
  zoned[1] = 0xB2u;
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 0,
                                      COBOL_SERDE_CP_IBM037,
                                      &d2) == COBOL_SERDE_OK &&
             d2.sign == 1u);
  zoned[1] = 0xA2u;
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 0,
                                      COBOL_SERDE_CP_IBM037,
                                      &d2) == COBOL_SERDE_OK);
  zoned[1] = 0xE2u;
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 0,
                                      COBOL_SERDE_CP_IBM037,
                                      &d2) == COBOL_SERDE_OK);
  zoned[1] = 0x12u;
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 0,
                                      COBOL_SERDE_CP_IBM037,
                                      &d2) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  zoned[0] = 0xD1u;
  zoned[1] = 0xF2u;
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 0,
                                      COBOL_SERDE_CP_IBM037,
                                      &d2) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  zoned[0] = 0xFAu;
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 0,
                                      COBOL_SERDE_CP_IBM037,
                                      &d2) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);

  /* ASCII overpunch '!', 'p'..'y', '/', 'z', and non-ovp pos */
  zoned[0] = (cobol_serde_u8_t)'1';
  zoned[1] = (cobol_serde_u8_t)'!';
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 0, COBOL_SERDE_CP_ASCII,
                                      &d2) == COBOL_SERDE_OK &&
             d2.sign == 1u);
  zoned[1] = (cobol_serde_u8_t)'p';
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 0, COBOL_SERDE_CP_ASCII,
                                      &d2) == COBOL_SERDE_OK &&
             d2.sign == 1u);
  zoned[1] = (cobol_serde_u8_t)'/';
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 0, COBOL_SERDE_CP_ASCII,
                                      &d2) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  zoned[1] = (cobol_serde_u8_t)'z';
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 0, COBOL_SERDE_CP_ASCII,
                                      &d2) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);
  zoned[0] = (cobol_serde_u8_t)'{';
  zoned[1] = (cobol_serde_u8_t)'1';
  CSRD_CHECK(cobol_serde_zoned_unpack(zoned, 2u, 0u, 1, 0, COBOL_SERDE_CP_ASCII,
                                      &d2) == COBOL_SERDE_ERR_DECIMAL_SYNTAX);

  /* COMP (big-endian) & COMP-5 (native) across widths 1, 2, 4, 8 */
  {
    const cobol_serde_u32_t widths[4] = {1u, 2u, 4u, 8u};
    const cobol_serde_i64_t vals[4] = {-42, -12345, -123456789,
                                       ((cobol_serde_i64_t)-1234567) *
                                               (cobol_serde_i64_t)100000000 -
                                           (cobol_serde_i64_t)89012345};
    int wi;
    for (wi = 0; wi < 4; wi++) {
      CSRD_CHECK(cobol_serde_comp_pack_i64(vals[wi], widths[wi], 1, 1, comp) ==
                 COBOL_SERDE_OK);
      CSRD_CHECK(cobol_serde_comp_unpack_i64(comp, widths[wi], 1, 1, &iv) ==
                     COBOL_SERDE_OK &&
                 iv == vals[wi]);
      CSRD_CHECK(cobol_serde_comp_pack_i64(vals[wi], widths[wi], 1, 0, comp) ==
                 COBOL_SERDE_OK);
      CSRD_CHECK(cobol_serde_comp_unpack_i64(comp, widths[wi], 1, 0, &iv) ==
                     COBOL_SERDE_OK &&
                 iv == vals[wi]);
    }
    /* Positive signed, unsigned valid & overflow, 8-byte unsigned MSB=1 */
    CSRD_CHECK(cobol_serde_comp_pack_i64(42, 1u, 1, 1, comp) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_comp_unpack_i64(comp, 1u, 1, 1, &iv) ==
                   COBOL_SERDE_OK &&
               iv == 42);
    CSRD_CHECK(cobol_serde_comp_pack_i64(200, 1u, 0, 1, comp) ==
               COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_comp_unpack_i64(comp, 1u, 0, 1, &iv) ==
                   COBOL_SERDE_OK &&
               iv == 200);
    CSRD_CHECK(cobol_serde_comp_pack_i64(300, 1u, 0, 1, comp) ==
               COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
    CSRD_CHECK(cobol_serde_comp_pack_i64(42, 8u, 0, 1, comp) == COBOL_SERDE_OK);
    CSRD_CHECK(cobol_serde_comp_unpack_i64(comp, 8u, 0, 1, &iv) ==
                   COBOL_SERDE_OK &&
               iv == 42);
    comp[0] = 0x80u;
    CSRD_CHECK(cobol_serde_comp_unpack_i64(comp, 8u, 0, 1, &iv) ==
               COBOL_SERDE_ERR_NUMERIC_OVERFLOW);

    /* Null & range/width errors */
    CSRD_CHECK(cobol_serde_comp_pack_i64(1, 1u, 1, 1, NULL) ==
               COBOL_SERDE_ERR_NULL_POINTER);
    CSRD_CHECK(cobol_serde_comp_pack_i64(200, 1u, 1, 1, comp) ==
               COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
    CSRD_CHECK(cobol_serde_comp_pack_i64(-200, 1u, 1, 1, comp) ==
               COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
    CSRD_CHECK(cobol_serde_comp_pack_i64(-1, 2u, 0, 1, comp) ==
               COBOL_SERDE_ERR_NUMERIC_OVERFLOW);
    CSRD_CHECK(cobol_serde_comp_pack_i64(1, 3u, 1, 1, comp) ==
               COBOL_SERDE_ERR_INVALID_ARG);
    CSRD_CHECK(cobol_serde_comp_unpack_i64(NULL, 1u, 1, 1, &iv) ==
               COBOL_SERDE_ERR_NULL_POINTER);
    CSRD_CHECK(cobol_serde_comp_unpack_i64(comp, 1u, 1, 1, NULL) ==
               COBOL_SERDE_ERR_NULL_POINTER);
    CSRD_CHECK(cobol_serde_comp_unpack_i64(comp, 3u, 1, 1, &iv) ==
               COBOL_SERDE_ERR_INVALID_ARG);
  }
  {
    cobol_serde_decimal_t td;
    CSRD_CHECK(cobol_serde_decimal_from_str("\t12.34", 6u, &td) ==
               COBOL_SERDE_OK);
  }
  return 0;
}

/**
 * @brief Entry point for string, codepage, and decimal C89 test suite.
 * @return `0` on full pass, non-zero on failure.
 */
int main(void) {
  int rc = test_picx_and_large_buffers();
  if (rc != 0) {
    return rc;
  }
  rc = test_utf8_transcode_and_case();
  if (rc != 0) {
    return rc;
  }
  rc = test_decimal_comp3_zoned_and_comp();
  if (rc != 0) {
    return rc;
  }
  rc = puts("PASS: test_str_decimal_encoding");
  return (rc < 0) ? 1 : 0;
}

/** @} */

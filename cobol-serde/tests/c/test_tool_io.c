/**
 * @file test_tool_io.c
 * @brief Exhaustive C89 unit test suite exercising 100.00% of functions, lines,
 * and branches in `src/cobol_serde_tool_io.c`
 * (`include/cobol_serde_tool_io.h`).
 * @defgroup cobol_serde_tests_tool_io C89 Static Verifier & Coverage Engine
 * Tests
 * @{
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
/** @brief Enable POSIX.1-2008 `setenv`/`unsetenv` declarations in tests. */
#define _POSIX_C_SOURCE 200809L
#endif
#include "cobol_serde_tool_io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* clang-format on */

/**
 * @brief Portable wrapper setting or clearing an environment variable in tests.
 * @param[in] key Variable name.
 * @param[in] val Value string, or `NULL` to clear.
 */
static void csrd_test_setenv(const char *key, const char *val) {
#if defined(_WIN32)
  _putenv_s(key, val ? val : "");
#else
  if (val) {
    int rc = setenv(key, val, 1);
    (void)rc;
  } else {
    int rc = unsetenv(key);
    (void)rc;
  }
#endif
}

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
 * @brief Writes a temporary text file for manifest/coverage tests.
 * @param[in] path File path.
 * @param[in] content NUL-terminated text content.
 * @return `0` on success, `1` on error.
 */
static int write_text_file(const char *path, const char *content) {
  FILE *fp = fopen(path, "wb");
  size_t len = strlen(content);
  if (!fp) {
    return 1;
  }
  if (len > 0u) {
    size_t wr = fwrite(content, 1u, len, fp);
    (void)wr;
  }
  fclose(fp);
  return 0;
}

/**
 * @brief Concatenates an array of C90-compliant `<=509`-byte string chunks.
 * @param[in] parts `NULL`-terminated array of string slices.
 * @param[out] out_buf Destination buffer.
 * @return Byte length written to `out_buf`.
 */
static unsigned int join_parts(const char *const *parts, char *out_buf) {
  size_t pos = 0u;
  size_t i = 0u;
  out_buf[0] = '\0';
  while (parts[i] != NULL) {
    size_t n = strlen(parts[i]);
    memcpy(out_buf + pos, parts[i], n);
    pos += n;
    i++;
  }
  out_buf[pos] = '\0';
  return (unsigned int)pos;
}

/**
 * @brief Tests `csrd_tool_set_manifest`, `csrd_tool_set_quiet`, and
 * `csrd_test_write_tiny_manifest`.
 * @return `0` on success, non-zero on failure.
 */
static int test_manifest_and_quiet_helpers(void) {
  char long_path[600];
  int rm_rc;

  memset(long_path, 'a', sizeof(long_path) - 1u);
  long_path[sizeof(long_path) - 1u] = '\0';

  CSRD_CHECK(csrd_tool_set_manifest(NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_set_manifest("") == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_set_manifest(long_path) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_set_manifest("config/cobol-sources.lst") ==
             COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_set_manifest(NULL) == COBOL_SERDE_OK);

  CSRD_CHECK(csrd_tool_set_quiet(0) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_set_quiet(1) == COBOL_SERDE_OK);

  CSRD_CHECK(csrd_test_write_tiny_manifest(NULL) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_test_write_tiny_manifest("") == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_test_write_tiny_manifest(
                 "/nonexistent_csrd_dir_999/tiny.lst") == COBOL_SERDE_ERR_IO);
  CSRD_CHECK(csrd_test_write_tiny_manifest("build/csrd_unit_tiny.lst") ==
             COBOL_SERDE_OK);
  rm_rc = remove("build/csrd_unit_tiny.lst");
  (void)rm_rc;
  rm_rc = remove("tools/csrd_tiny_fixture.cbl");
  (void)rm_rc;
  return 0;
}

/**
 * @brief Tests `csrd_tool_check_doc_buf` and `csrd_tool_check_doc_repo` across
 * Free, Fixed-80, Dual, Era-I `REMARKS.`, `CLASS-ID`, `FUNCTION-ID`,
 * `METHOD-ID`, `TYPEDEF`, `SECTION`, `DECLARATIVES`, and error paths.
 * @return `0` on success, non-zero on failure.
 */
static int test_doc_checker_branches(void) {
  csrd_doc_stats_t st;
  char long_vpath[300];
  char big_hdr_cbl[4096];
  int rm_rc;

  memset(long_vpath, 'x', sizeof(long_vpath) - 1u);
  long_vpath[sizeof(long_vpath) - 1u] = '\0';

  CSRD_CHECK(csrd_tool_check_doc_buf(NULL, 0u, "x", 1u, &st) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_check_doc_buf("x", 1u, NULL, 0u, &st) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_check_doc_buf("x", 1u, "x", 1u, NULL) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_check_doc_repo(NULL) == COBOL_SERDE_ERR_INVALID_ARG);

  /* Exercise non-quiet violation logging path once */
  CSRD_CHECK(csrd_tool_set_quiet(0) == COBOL_SERDE_OK);
  memset(&st, 0, sizeof(st));
  CSRD_CHECK(csrd_tool_check_doc_buf("bad.cpy   \r\n", 12u, "01 A PIC X.\n",
                                     12u,
                                     &st) == COBOL_SERDE_ERR_SCHEMA_INVALID);
  CSRD_CHECK(csrd_tool_set_quiet(1) == COBOL_SERDE_OK);

  /* Overlong vpath (>255) truncation + generated/free/cobol_serde.cpy dual fmt
   */
  memset(&st, 0, sizeof(st));
  CSRD_CHECK(csrd_tool_check_doc_buf(long_vpath, 290u, "", 0u, &st) ==
             COBOL_SERDE_ERR_SCHEMA_INVALID);

  memset(&st, 0, sizeof(st));
  {
    const char *dual_cpy = "      *> @file cobol_serde.cpy\"\n"
                           "      *> @brief Dual copybook.\n"
                           "      *> @module dual_mod\n"
                           "      / page eject comment\n"
                           "      * | table | header |\n"
                           "      *> @record R1.\n"
                           "       01 R1 PIC X(4). *> inline comment\n";
    CSRD_CHECK(csrd_tool_check_doc_buf("generated/free/cobol_serde.cpy", 30u,
                                       dual_cpy, (unsigned int)strlen(dual_cpy),
                                       &st) == COBOL_SERDE_OK);
  }

  /* Format detection branches: cobol2014, cobol2023, tools/, TTOOLS.cbl,
   * leading "*>", and leading whitespace + ">>SOURCE FORMAT IS FREE" */
  {
    const char *min_cpy = "*> @file m.cpy\n*> @brief b.\n*> @module m\n";
    unsigned int mlen = (unsigned int)strlen(min_cpy);
    memset(&st, 0, sizeof(st));
    CSRD_CHECK(csrd_tool_check_doc_buf("x/cobol2014/a.cpy", 17u, min_cpy, mlen,
                                       &st) == COBOL_SERDE_OK);
    CSRD_CHECK(csrd_tool_check_doc_buf("x/cobol2023/a.cpy", 17u, min_cpy, mlen,
                                       &st) == COBOL_SERDE_OK);
    CSRD_CHECK(csrd_tool_check_doc_buf("tools/a.cpy", 11u, min_cpy, mlen,
                                       &st) == COBOL_SERDE_OK);
    CSRD_CHECK(csrd_tool_check_doc_buf("tests/cobol/TTOOLS.cbl", 22u, min_cpy,
                                       mlen, &st) == COBOL_SERDE_OK);
    CSRD_CHECK(csrd_tool_check_doc_buf("plain.cpy", 9u, min_cpy, mlen, &st) ==
               COBOL_SERDE_OK);
  }
  {
    const char *ws_free =
        "  \t\r\n>>SOURCE FORMAT IS FREE\n*> @file f.cpy\n*> @brief b.\n*> "
        "@module m\n";
    memset(&st, 0, sizeof(st));
    CSRD_CHECK(csrd_tool_check_doc_buf("ws.cpy", 6u, ws_free,
                                       (unsigned int)strlen(ws_free),
                                       &st) == COBOL_SERDE_OK);
  }

  /* Era-I Fixed-80 REMARKS pass (CRLF, short lines, >72 cols, @record, @field*,
   * @paragraph, @param before & after @file, continuation '-', Area A/B) */
  {
    static const char *const era1_parts[] = {
        "0001\r\n"
        "000100 IDENTIFICATION DIVISION.                                       "
        "          EXTRA80\r\n"
        "000200 PROGRAM-ID. ERA1P.\r\n"
        "000300 REMARKS.\r\n"
        "000350* comment inside remarks\r\n"
        "000400     @param IGNORED-BEFORE-FILE\r\n",
        "000500     @file era1.cbl @brief Era1 @module era1_m\r\n"
        "000600     @record WS-R1. @field WS-F* @field *\r\n"
        "000700     @subprogram ERA1P @return ok @errors none\r\n"
        "000800     @paragraph P-ONE. @param [in] LS-A.\r\n"
        "000900     @class X @typedef Y @method Z @function W @section S\r\n"
        "001000 ENVIRONMENT DIVISION.\r\n"
        "001100 DATA DIVISION.\r\n",
        "001200 WORKING-STORAGE SECTION.\r\n"
        "001300 01  WS-R1.\r\n"
        "001400     05 WS-F1 PIC X(4) VALUE \"A\"\"B\".\r\n"
        "001500-    \"CD\".\r\n"
        "001600 LINKAGE SECTION.\r\n"
        "001700* @record LS-A\r\n"
        "001800 01  LS-A PIC X(4).\r\n"
        "001900 PROCEDURE DIVISION\r\n"
        "002000     USING BY REFERENCE OPTIONAL LS-A.\r\n",
        "002100 DECLARATIVES.\r\n"
        "002200* @section SEC-A\r\n"
        "002300 SEC-A SECTION.\r\n"
        "002400 P-ONE.\r\n"
        "002500     MOVE X\"41\" TO LS-A.\r\n"
        "002600     MOVE Z'B' TO LS-A.\r\n"
        "002700     MOVE U\"C\" TO LS-A.\r\n"
        "002800     MOVE N\"D\".\r\n"
        "002900 END PROGRAM ERA1P.\r\n",
        NULL};
    unsigned int slen = join_parts(era1_parts, big_hdr_cbl);
    memset(&st, 0, sizeof(st));
    CSRD_CHECK(csrd_tool_check_doc_buf("era1.cbl", 8u, big_hdr_cbl, slen,
                                       &st) == COBOL_SERDE_OK);
  }
  /* Also test REMARKS terminated by DATA and PROCEDURE directly */
  {
    const char *rem_data = "000100 IDENTIFICATION DIVISION.\n"
                           "000200 PROGRAM-ID. RD.\n"
                           "000300 REMARKS.\n"
                           "000400     @file rd.cbl @brief b @module m\n"
                           "000500     @subprogram RD @return r @errors e\n"
                           "000600 DATA DIVISION.\n"
                           "000700 PROCEDURE DIVISION.\n"
                           "000800* @paragraph M\n"
                           "000900 M.\n"
                           "001000     GOBACK.\n";
    const char *rem_proc = "000100 IDENTIFICATION DIVISION.\n"
                           "000200 PROGRAM-ID. RP.\n"
                           "000300 REMARKS.\n"
                           "000400     @file rp.cbl @brief b @module m\n"
                           "000500     @subprogram RP @return r @errors e\n"
                           "000600 PROCEDURE DIVISION.\n"
                           "000700* @paragraph M\n"
                           "000800 M.\n"
                           "000900     GOBACK.\n";
    memset(&st, 0, sizeof(st));
    CSRD_CHECK(csrd_tool_check_doc_buf("rd.cbl", 6u, rem_data,
                                       (unsigned int)strlen(rem_data),
                                       &st) == COBOL_SERDE_OK);
    CSRD_CHECK(csrd_tool_check_doc_buf("rp.cbl", 6u, rem_proc,
                                       (unsigned int)strlen(rem_proc),
                                       &st) == COBOL_SERDE_OK);
  }

  /* Free-format OO CLASS-ID, METHOD-ID, FUNCTION-ID, TYPEDEF, USING. dot,
   * BY CONTENT / BY VALUE SIZE IS 4 / RETURNING, and all missing-doc branches
   */
  {
    static const char *const oo_parts[] = {
        ">>SOURCE FORMAT IS FREE\n"
        "*> @file oo.cbl\n"
        "*> @brief OO test.\n"
        "*> @module oo_cls\n"
        "*> @class MyCls\n"
        "IDENTIFICATION DIVISION.\n"
        "CLASS-ID. MyCls.\n"
        "OBJECT.\n"
        "DATA DIVISION.\n"
        "WORKING-STORAGE SECTION.\n"
        "*> @typedef MY-TD\n"
        "01 MY-TD IS TYPEDEF PIC 9(4).\n"
        "*> @record OBJ-X\n"
        "77 OBJ-X PIC X(4) VALUE '*>notcomment'.\n",
        "IDENTIFICATION DIVISION.\n"
        "*> @method DoIt\n"
        "METHOD-ID. DoIt.\n"
        "DATA DIVISION.\n"
        "LINKAGE SECTION.\n"
        "*> @record LS-1\n"
        "01 LS-1 PIC 9(4).\n"
        "*> @record LS-2\n"
        "01 LS-2 PIC 9(4).\n"
        "*> @param [in] LS-1\n"
        "*> @return ok\n"
        "*> @errors none\n"
        "PROCEDURE DIVISION USING BY CONTENT SIZE IS 4 LS-1 RETURNING LS-2.\n"
        "*> @paragraph M-P\n"
        "M-P.\n"
        "    EXIT METHOD.\n"
        "END METHOD DoIt.\n"
        "END OBJECT.\n"
        "END CLASS MyCls.\n",
        "*> @module oo_fn\n"
        "*> @function MyFn\n"
        "IDENTIFICATION DIVISION.\n"
        "FUNCTION-ID. MyFn.\n"
        "DATA DIVISION.\n"
        "LINKAGE SECTION.\n"
        "*> @record LS-R\n"
        "01 LS-R PIC 9(4).\n"
        "*> @return val\n"
        "*> @errors none\n"
        "PROCEDURE DIVISION USING. \n"
        "*> @paragraph F-P\n"
        "F-P.\n"
        "    GOBACK.\n"
        "END FUNCTION MyFn.\n",
        NULL};
    unsigned int slen = join_parts(oo_parts, big_hdr_cbl);
    memset(&st, 0, sizeof(st));
    CSRD_CHECK(csrd_tool_check_doc_buf("free/oo.cbl", 11u, big_hdr_cbl, slen,
                                       &st) == COBOL_SERDE_OK);
  }

  /* Missing doc violation branches: CLASS-ID without @module/@class,
   * TYPEDEF without @typedef, 01 without @record, 05 without @field,
   * SECTION without @section, paragraph without @paragraph, extra @param,
   * mismatched @param, non-data level 99, overlong token >= 64, and
   * multi-line >2048B PROCEDURE DIVISION header clamp */
  {
    const char *oo_bad =
        ">>SOURCE FORMAT IS FREE\n"
        "IDENTIFICATION DIVISION.\n"
        "CLASS-ID. BadCls.\n"
        "DATA DIVISION.\n"
        "WORKING-STORAGE SECTION.\n"
        "01 BAD-TD IS TYPEDEF PIC 9(4).\n"
        "01 BAD-REC.\n"
        "   05 BAD-FLD PIC X(2).\n"
        "   99 IGNORED-LVL.\n"
        "*> @param EXTRA-P\n"
        "PROCEDURE DIVISION.\n"
        "BAD-SEC SECTION.\n"
        "BAD-PARA.\n"
        "    DISPLAY "
        "\"01234567890123456789012345678901234567890123456789012345678901234567"
        "89\" END-DISPLAY\n"
        "    DISPLAY "
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ01234567"
        "89 END-DISPLAY\n"
        "    GOBACK.\n"
        "END CLASS BadCls.\n";
    memset(&st, 0, sizeof(st));
    CSRD_CHECK(csrd_tool_check_doc_buf("free/bad_oo.cbl", 15u, oo_bad,
                                       (unsigned int)strlen(oo_bad),
                                       &st) == COBOL_SERDE_ERR_SCHEMA_INVALID);
    CSRD_CHECK(st.violations >= 7u);
  }

  /* Multi-line >2048B PROCEDURE DIVISION header buffer clamp */
  {
    size_t pos = 0u;
    int i;
    strcpy(big_hdr_cbl,
           ">>SOURCE FORMAT IS FREE\n*> @file b.cbl\n*> @brief b\n*> @module "
           "m\nIDENTIFICATION DIVISION.\nPROGRAM-ID. BP.\nPROCEDURE DIVISION "
           "USING\n");
    pos = strlen(big_hdr_cbl);
    for (i = 0; i < 45; i++) {
      pos += (size_t)sprintf(
          big_hdr_cbl + pos,
          "    BY REFERENCE ARG-LONG-IDENTIFIER-NUMBER-%02d\n", i);
    }
    strcpy(big_hdr_cbl + pos, "    .\nMAIN-P.\n    GOBACK.\n");
    memset(&st, 0, sizeof(st));
    CSRD_CHECK(csrd_tool_check_doc_buf("free/big.cbl", 12u, big_hdr_cbl,
                                       (unsigned int)strlen(big_hdr_cbl),
                                       &st) == COBOL_SERDE_ERR_SCHEMA_INVALID);
  }

  /* Repository pass: clean repo, comment/blank manifest, missing source file */
  CSRD_CHECK(csrd_tool_set_manifest(NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_check_doc_repo(&st) == COBOL_SERDE_OK);
  CSRD_CHECK(st.violations == 0u && st.file_tot > 0u);

  CSRD_CHECK(write_text_file("build/bad_src_man.lst",
                             "# comment\n\nbuild/no_such_file.cbl\n") == 0);
  CSRD_CHECK(csrd_tool_set_manifest("build/bad_src_man.lst") == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_check_doc_repo(&st) == COBOL_SERDE_ERR_IO);

  CSRD_CHECK(write_text_file("build/bad_doc_item.cpy", "01 X PIC X.\n") == 0);
  CSRD_CHECK(
      write_text_file("build/viol_man.lst", "build/bad_doc_item.cpy\n") == 0);
  CSRD_CHECK(csrd_tool_set_manifest("build/viol_man.lst") == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_check_doc_repo(&st) == COBOL_SERDE_ERR_SCHEMA_INVALID);
  CSRD_CHECK(csrd_tool_set_manifest(NULL) == COBOL_SERDE_OK);

  rm_rc = remove("build/bad_src_man.lst");
  (void)rm_rc;
  rm_rc = remove("build/bad_doc_item.cpy");
  (void)rm_rc;
  rm_rc = remove("build/viol_man.lst");
  (void)rm_rc;
  return 0;
}

/**
 * @brief Tests `csrd_tool_check_type_buf` and `csrd_tool_check_type_repo`.
 * @return `0` on success, non-zero on failure.
 */
static int test_type_checker_branches(void) {
  csrd_type_stats_t st;
  char big_sdk[4096];
  int rm_rc;

  CSRD_CHECK(csrd_tool_check_type_buf(NULL, 0u, "x", 1u, &st) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_check_type_buf("x", 1u, NULL, 0u, &st) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_check_type_buf("x", 1u, "x", 1u, NULL) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_check_type_repo(NULL) == COBOL_SERDE_ERR_INVALID_ARG);

  /* Era-I/II forbidden POINTER & PROGRAM-POINTER vs Era-III allowed */
  {
    const char *era_ptr = "000100* comment\r\n"
                          "000200 01 BAD-P USAGE POINTER.\r\n"
                          "000300 01 BAD-PP USAGE PROGRAM-POINTER.\r\n";
    memset(&st, 0, sizeof(st));
    CSRD_CHECK(csrd_tool_check_type_buf("copybooks/era/cobol68/bad.cpy", 29u,
                                        era_ptr, (unsigned int)strlen(era_ptr),
                                        &st) == COBOL_SERDE_ERR_SCHEMA_INVALID);
    CSRD_CHECK(st.violations == 2u);

    memset(&st, 0, sizeof(st));
    CSRD_CHECK(csrd_tool_check_type_buf("copybooks/era/cobol2002/ok.cpy", 30u,
                                        era_ptr, (unsigned int)strlen(era_ptr),
                                        &st) == COBOL_SERDE_OK);
  }

  /* Copybook handle checks: mid-file violation, EOF violation, TYPEDEF skip */
  {
    const char *bad_hdls = ">>SOURCE FORMAT IS FREE\n"
                           "*> comment\n"
                           ">>DEFINE X AS 1\n"
                           "01 T-HDL IS TYPEDEF PIC X(24).\n"
                           "01 FIRST-HDL.\n"
                           "   05 F-NUM PIC 9(4).\n"
                           "01 CSRD-ERROR.\n"
                           "   05 E-TAG PIC X(8) VALUE 'CSRDER01'.\n";
    memset(&st, 0, sizeof(st));
    CSRD_CHECK(csrd_tool_check_type_buf("copybooks/free/bad.cpy", 22u, bad_hdls,
                                        (unsigned int)strlen(bad_hdls),
                                        &st) == COBOL_SERDE_ERR_SCHEMA_INVALID);
    CSRD_CHECK(st.violations == 2u);
  }

  /* SDK subprogram checks: FUNCTION-ID skip, CSRD-ERROR ok, zero-arg fail,
   * and multi-line >2048B PROCEDURE DIVISION header clamp */
  {
    const char *sdk_mix = ">>SOURCE FORMAT IS FREE\n"
                          "IDENTIFICATION DIVISION.\n"
                          "FUNCTION-ID. MY-UDF.\n"
                          "PROCEDURE DIVISION.\n"
                          "M.\n"
                          "    GOBACK.\n"
                          "END FUNCTION MY-UDF.\n"
                          "IDENTIFICATION DIVISION.\n"
                          "METHOD-ID. OK-M.\n"
                          "PROCEDURE DIVISION USING CSRD-ERROR.\n"
                          "M.\n"
                          "    EXIT METHOD.\n"
                          "END METHOD OK-M.\n"
                          "IDENTIFICATION DIVISION.\n"
                          "PROGRAM-ID. NO-ARGS-SDK.\n"
                          "PROCEDURE DIVISION.\n"
                          "M.\n"
                          "    GOBACK.\n"
                          "END PROGRAM NO-ARGS-SDK.\n";
    size_t pos;
    int i;
    memset(&st, 0, sizeof(st));
    CSRD_CHECK(csrd_tool_check_type_buf("src/sdk_mix.cbl", 15u, sdk_mix,
                                        (unsigned int)strlen(sdk_mix),
                                        &st) == COBOL_SERDE_ERR_SCHEMA_INVALID);
    CSRD_CHECK(st.violations == 1u);

    strcpy(big_sdk,
           ">>SOURCE FORMAT IS FREE\nIDENTIFICATION DIVISION.\nPROGRAM-ID. "
           "BIGSDK.\nPROCEDURE DIVISION USING\n");
    pos = strlen(big_sdk);
    for (i = 0; i < 45; i++) {
      pos += (size_t)sprintf(
          big_sdk + pos, "    BY REFERENCE VERY-LONG-SDK-PARAM-NAME-%02d\n", i);
    }
    strcpy(big_sdk + pos, "    .\nM.\n    GOBACK.\n");
    memset(&st, 0, sizeof(st));
    CSRD_CHECK(csrd_tool_check_type_buf("cobol/free/big.cbl", 18u, big_sdk,
                                        (unsigned int)strlen(big_sdk),
                                        &st) == COBOL_SERDE_ERR_SCHEMA_INVALID);
  }

  CSRD_CHECK(csrd_tool_set_manifest(NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_check_type_repo(&st) == COBOL_SERDE_OK);

  CSRD_CHECK(write_text_file("build/bad_type.cpy",
                             "*> bad\n01 CSRD-BUF-DESC.\n   05 X PIC 9.\n") ==
             0);
  CSRD_CHECK(
      write_text_file("build/bad_type_man.lst", "build/bad_type.cpy\n") == 0);
  CSRD_CHECK(csrd_tool_set_manifest("build/bad_type_man.lst") ==
             COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_check_type_repo(&st) == COBOL_SERDE_ERR_SCHEMA_INVALID);
  CSRD_CHECK(csrd_tool_set_manifest(NULL) == COBOL_SERDE_OK);

  rm_rc = remove("build/bad_type.cpy");
  (void)rm_rc;
  rm_rc = remove("build/bad_type_man.lst");
  (void)rm_rc;
  return 0;
}

/**
 * @brief Tests `csrd_tool_check_lint_buf` and `csrd_tool_check_lint_repo`.
 * @return `0` on success, non-zero on failure.
 */
static int test_lint_checker_branches(void) {
  csrd_lint_stats_t st;
  int rm_rc;

  CSRD_CHECK(csrd_tool_check_lint_buf(NULL, 0u, "x", 1u, &st) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_check_lint_buf("x", 1u, NULL, 0u, &st) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_check_lint_buf("x", 1u, "x", 1u, NULL) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_check_lint_repo(NULL) == COBOL_SERDE_ERR_INVALID_ARG);

  /* Fixed >72-col violation, GOBACK RETURNING, EXIT PROGRAM RETURNING,
   * ON EXCEPTION checked CALL, post-CALL IF checked CALL, post-CALL non-IF
   * violation, and unchecked CALL at EOF! */
  {
    const char *fixed_bad =
        "000100* comment\r\n"
        "0002\r\n"
        "000300     MOVE 1 TO WS-X.                                            "
        "       OVER72\r\n";
    const char *free_bad = ">>SOURCE FORMAT IS FREE\n"
                           "*> comment\n"
                           "IDENTIFICATION DIVISION.\n"
                           "PROGRAM-ID. LNT.\n"
                           "PROCEDURE DIVISION.\n"
                           "M.\n"
                           "    >>IF FOO IS DEFINED\n"
                           "    CALL 'A' ON EXCEPTION CONTINUE END-CALL\n"
                           "    CALL 'B' END-CALL\n"
                           "    IF RETURN-CODE = 0 CONTINUE END-IF\n"
                           "    CALL 'C' END-CALL\n"
                           "    MOVE 0 TO WS-X\n"
                           "    GOBACK RETURNING 1\n"
                           "    EXIT PROGRAM RETURNING 1\n"
                           "    CALL 'D'.\n";
    memset(&st, 0, sizeof(st));
    CSRD_CHECK(csrd_tool_check_lint_buf("cobol/fixed/b.cbl", 17u, fixed_bad,
                                        (unsigned int)strlen(fixed_bad),
                                        &st) == COBOL_SERDE_ERR_SCHEMA_INVALID);
    CSRD_CHECK(st.violations == 1u);

    memset(&st, 0, sizeof(st));
    CSRD_CHECK(csrd_tool_check_lint_buf("cobol/free/b.cbl", 16u, free_bad,
                                        (unsigned int)strlen(free_bad),
                                        &st) == COBOL_SERDE_ERR_SCHEMA_INVALID);
    CSRD_CHECK(st.violations == 4u);
  }

  CSRD_CHECK(csrd_tool_set_manifest(NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_check_lint_repo(&st) == COBOL_SERDE_OK);

  CSRD_CHECK(write_text_file("copybooks/free/_tmp_bad_lint.cpy",
                             "*> bad\n    STOP RUN.\n") == 0);
  CSRD_CHECK(write_text_file("build/bad_lint_man.lst",
                             "copybooks/free/_tmp_bad_lint.cpy\n") == 0);
  CSRD_CHECK(csrd_tool_set_manifest("build/bad_lint_man.lst") ==
             COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_check_lint_repo(&st) == COBOL_SERDE_ERR_SCHEMA_INVALID);
  CSRD_CHECK(csrd_tool_set_manifest(NULL) == COBOL_SERDE_OK);

  rm_rc = remove("copybooks/free/_tmp_bad_lint.cpy");
  (void)rm_rc;
  rm_rc = remove("build/bad_lint_man.lst");
  (void)rm_rc;
  return 0;
}

/**
 * @brief Tests `csrd_cov_set_paths`, `csrd_cov_hit_str`, `csrd_tool_inst_buf`,
 * `csrd_tool_inst_repo`, and `csrd_tool_check_cov`.
 * @return `0` on success, non-zero on failure.
 */
static int test_instrumenter_and_coverage_branches(void) {
  char long_path[600];
  char out_src[16384];
  char tsv[16384];
  char tiny_out[96];
  char tiny_tsv[96];
  unsigned int out_len = 0u;
  unsigned int next_id = 0u;
  unsigned int tsv_len = 0u;
  csrd_inst_stats_t ist;
  csrd_cov_stats_t cst;
  int rm_rc;

  memset(long_path, 'p', sizeof(long_path) - 1u);
  long_path[sizeof(long_path) - 1u] = '\0';

  /* csrd_cov_set_paths & csrd_cov_hit_str */
  CSRD_CHECK(csrd_cov_set_paths(long_path, NULL) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_cov_set_paths(NULL, long_path) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_cov_set_paths("", "") == COBOL_SERDE_OK);

  CSRD_CHECK(csrd_cov_hit_str(NULL) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_cov_hit_str("00001X") == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_cov_hit_str("000000") == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_cov_hit_str("040000") == COBOL_SERDE_ERR_INVALID_ARG);

  CSRD_CHECK(csrd_cov_set_paths("build/u_probes.tsv",
                                "/nonexistent_csrd_999/hits.bin") ==
             COBOL_SERDE_OK);
  CSRD_CHECK(csrd_cov_hit_str("000001") == COBOL_SERDE_ERR_IO);

  /* Test CSRD_COV_DATA_FILE mirror branch (both valid & unwritable env path) */
  rm_rc = remove("build/u_hits.bin");
  (void)rm_rc;
  rm_rc = remove("build/u_env_hits.bin");
  (void)rm_rc;
  csrd_test_setenv("CSRD_COV_DATA_FILE", "build/u_env_hits.bin");
  CSRD_CHECK(csrd_cov_set_paths("build/u_probes.tsv", "build/u_hits.bin") ==
             COBOL_SERDE_OK);
  CSRD_CHECK(csrd_cov_hit_str("000001") == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_cov_hit_str("000001") == COBOL_SERDE_OK); /* seen cache */
  csrd_test_setenv("CSRD_COV_DATA_FILE", "/nonexistent_csrd_999/env.bin");
  CSRD_CHECK(csrd_cov_hit_str("000002") == COBOL_SERDE_OK);
  csrd_test_setenv("CSRD_COV_DATA_FILE", NULL);

  /* Also test default/env resolution when override is empty */
  csrd_test_setenv("CSRD_COV_DATA_FILE", "build/u_hits.bin");
  csrd_test_setenv("CSRD_COV_PROBES_FILE", "build/u_probes.tsv");
  CSRD_CHECK(csrd_cov_set_paths(NULL, NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_cov_hit_str("000003") == COBOL_SERDE_OK);
  csrd_test_setenv("CSRD_COV_DATA_FILE", NULL);
  csrd_test_setenv("CSRD_COV_PROBES_FILE", NULL);

  /* csrd_tool_inst_buf invalid args */
  CSRD_CHECK(csrd_tool_inst_buf(NULL, 0u, "x", 1u, out_src, 128u, &out_len,
                                &next_id, tsv, 128u, &tsv_len,
                                &ist) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_inst_buf("x", 1u, NULL, 0u, out_src, 128u, &out_len,
                                &next_id, tsv, 128u, &tsv_len,
                                &ist) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_inst_buf("x", 1u, "x", 1u, NULL, 128u, &out_len,
                                &next_id, tsv, 128u, &tsv_len,
                                &ist) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_inst_buf("x", 1u, "x", 1u, out_src, 128u, NULL, &next_id,
                                tsv, 128u, &tsv_len,
                                &ist) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_inst_buf("x", 1u, "x", 1u, out_src, 128u, &out_len, NULL,
                                tsv, 128u, &tsv_len,
                                &ist) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_inst_buf("x", 1u, "x", 1u, out_src, 128u, &out_len,
                                &next_id, NULL, 128u, &tsv_len,
                                &ist) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_inst_buf("x", 1u, "x", 1u, out_src, 128u, &out_len,
                                &next_id, tsv, 128u, NULL,
                                &ist) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_inst_buf("x", 1u, "x", 1u, out_src, 128u, &out_len,
                                &next_id, tsv, 128u, &tsv_len,
                                NULL) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_inst_buf("x", 1u, "x", 1u, out_src, 32u, &out_len,
                                &next_id, tsv, 128u, &tsv_len,
                                &ist) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_inst_buf("x", 1u, "x", 1u, out_src, 128u, &out_len,
                                &next_id, tsv, 32u, &tsv_len,
                                &ist) == COBOL_SERDE_ERR_INVALID_ARG);

  /* Rich Free-format instrumentation: next_id==0 init, >>DEFINE/>>IF/>>ELSE/
   * >>END-IF (both taken & untaken), CSRDCOVR unit, multi-line PROCEDURE
   * DIVISION, SECTION, EVALUATE WHEN/WHEN OTHER/WHEN OTHER., SEARCH AT END/
   * END-SEARCH., PERFORM UNTIL/VARYING/plain, IF/ELSE/END-IF/END-IF./dot */
  {
    char rich_free[4096];
    static const char *const rf_parts[] = {
        ">>SOURCE FORMAT IS FREE\r\n"
        "*> header comment\r\n"
        "\r\n"
        ">>DEFINE HAVE-F\r\n"
        ">>IF HAVE-F\r\n"
        "IDENTIFICATION DIVISION.\r\n"
        "PROGRAM-ID. CSRDCOVR.\r\n"
        ">>ELSE\r\n"
        "PROGRAM-ID. SKIPPED.\r\n"
        ">>END-IF\r\n"
        ">>IF UNDEF-SYM\r\n"
        "PROGRAM-ID. SKIPPED2.\r\n"
        ">>ELSE\r\n"
        "DATA DIVISION.\r\n"
        ">>END-IF\r\n",
        "PROCEDURE DIVISION\r\n"
        "    USING LS-X.\r\n"
        "*> proc comment\r\n"
        "\r\n"
        "SEC-ONE SECTION.\r\n"
        "PARA-ONE.\r\n"
        "    .\r\n"
        "    IF X = 1\r\n"
        "        MOVE 1 TO Y\r\n"
        "    ELSE\r\n"
        "        MOVE 2 TO Y\r\n"
        "    END-IF.\r\n"
        "    IF X = 2\r\n"
        "        MOVE 3 TO Y\r\n"
        "    END-IF\r\n"
        "    IF X = 3 MOVE 4 TO Y.\r\n",
        "    EVALUATE X\r\n"
        "        WHEN 1\r\n"
        "            MOVE 1 TO Y\r\n"
        "        WHEN OTHER\r\n"
        "            MOVE 0 TO Y\r\n"
        "    END-EVALUATE\r\n"
        "    EVALUATE Y\r\n"
        "        WHEN OTHER.\r\n"
        "    SEARCH TBL\r\n"
        "        AT END MOVE 1 TO Y\r\n"
        "        WHEN TBL-K = 1 MOVE 2 TO Y\r\n"
        "    END-SEARCH.\r\n"
        "    SEARCH TBL2\r\n"
        "        WHEN TBL-K = 2 CONTINUE\r\n"
        "    END-SEARCH\r\n",
        "    PERFORM UNTIL X = 0\r\n"
        "        MOVE 0 TO X\r\n"
        "    END-PERFORM\r\n"
        "    PERFORM VARYING I FROM 1 BY 1 UNTIL I > 2\r\n"
        "        CONTINUE\r\n"
        "    END-PERFORM\r\n"
        "    PERFORM PARA-TWO\r\n"
        "    GOBACK.\r\n"
        "PARA-TWO.\r\n"
        "    EXIT.\r\n"
        "END PROGRAM CSRDCOVR.\r\n",
        "IDENTIFICATION DIVISION.\r\n"
        "FUNCTION-ID. FN1.\r\n"
        "PROCEDURE DIVISION.\r\n"
        "F-MAIN.\r\n"
        "    GOBACK.\r\n"
        "END FUNCTION FN1.\r\n"
        "IDENTIFICATION DIVISION.\r\n"
        "METHOD-ID. MT1.\r\n"
        "PROCEDURE DIVISION.\r\n"
        "M-MAIN.\r\n"
        "    EXIT METHOD.\r\n"
        "END METHOD MT1.\r\n",
        NULL};
    unsigned int rflen = join_parts(rf_parts, rich_free);
    memset(&ist, 0, sizeof(ist));
    next_id = 0u;
    tsv_len = 0u;
    CSRD_CHECK(csrd_tool_inst_buf("tools/CSRDCOVR.cbl", 18u, rich_free, rflen,
                                  out_src, (unsigned int)sizeof(out_src),
                                  &out_len, &next_id, tsv,
                                  (unsigned int)sizeof(tsv), &tsv_len,
                                  &ist) == COBOL_SERDE_OK);
    CSRD_CHECK(ist.fn_probes > 0u && ist.line_probes > 0u &&
               ist.branch_probes > 0u);
  }

  /* Rich Fixed-80 instrumentation: comments in div!=4 & div==4, SECTION,
   * CSRDCOVR vs normal unit, and >71-col token wrapping */
  {
    const char *rich_fixed =
        "000100* header comment\r\n"
        "0002\r\n"
        "000300 IDENTIFICATION DIVISION.\r\n"
        "000400 PROGRAM-ID. FX1.\r\n"
        "000500 PROCEDURE DIVISION.\r\n"
        "000600* proc comment\r\n"
        "0007\r\n"
        "000800 SEC-FX SECTION.\r\n"
        "000900 P-FX.\r\n"
        "001000     MOVE VERY-LONG-IDENTIFIER-ONE-TWO-THREE-FOUR TO "
        "VERY-LONG-TARGET-NAME.\r\n"
        "001100     GOBACK.\r\n"
        "001200 END PROGRAM FX1.\r\n"
        "001300 IDENTIFICATION DIVISION.\r\n"
        "001400 PROGRAM-ID. CSRDCOVR.\r\n"
        "001500 PROCEDURE DIVISION.\r\n"
        "001600 P-CV.\r\n"
        "001700     GOBACK.\r\n"
        "001800 END PROGRAM CSRDCOVR.\r\n";
    memset(&ist, 0, sizeof(ist));
    next_id = 1u;
    tsv_len = 0u;
    CSRD_CHECK(csrd_tool_inst_buf("cobol/fixed/fx.cbl", 18u, rich_fixed,
                                  (unsigned int)strlen(rich_fixed), out_src,
                                  (unsigned int)sizeof(out_src), &out_len,
                                  &next_id, tsv, (unsigned int)sizeof(tsv),
                                  &tsv_len, &ist) == COBOL_SERDE_OK);

    /* Output buffer overflow & TSV buffer overflow */
    next_id = 1u;
    tsv_len = 0u;
    CSRD_CHECK(csrd_tool_inst_buf("cobol/fixed/fx.cbl", 18u, rich_fixed,
                                  (unsigned int)strlen(rich_fixed), tiny_out,
                                  (unsigned int)sizeof(tiny_out), &out_len,
                                  &next_id, tsv, (unsigned int)sizeof(tsv),
                                  &tsv_len, &ist) == COBOL_SERDE_ERR_IO);
    next_id = 1u;
    tsv_len = 0u;
    CSRD_CHECK(csrd_tool_inst_buf("cobol/fixed/fx.cbl", 18u, rich_fixed,
                                  (unsigned int)strlen(rich_fixed), out_src,
                                  (unsigned int)sizeof(out_src), &out_len,
                                  &next_id, tiny_tsv,
                                  (unsigned int)sizeof(tiny_tsv), &tsv_len,
                                  &ist) == COBOL_SERDE_ERR_IO);
  }

  /* csrd_tool_inst_repo error & success paths */
  CSRD_CHECK(csrd_tool_inst_repo(NULL, 0u, &ist) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_inst_repo("build", 5u, NULL) ==
             COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_tool_inst_repo("   ", 3u, &ist) ==
             COBOL_SERDE_ERR_INVALID_ARG);

  CSRD_CHECK(csrd_tool_set_manifest("build/no_such_man.lst") == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_inst_repo("build", 5u, &ist) == COBOL_SERDE_ERR_IO);

  CSRD_CHECK(write_text_file("build/missing_cbl_man.lst",
                             "# c\nx.c\ncobol/era/cobol60/csrd_era60.cbl\n"
                             "tools/no_such_tool.cbl\n") == 0);
  CSRD_CHECK(csrd_tool_set_manifest("build/missing_cbl_man.lst") ==
             COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_inst_repo("build", 5u, &ist) == COBOL_SERDE_ERR_IO);

  CSRD_CHECK(
      write_text_file("build/one_tool_man.lst", "tools/CSRDCOVR.cbl\n") == 0);
  CSRD_CHECK(csrd_tool_set_manifest("build/one_tool_man.lst") ==
             COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_inst_repo("/nonexistent_csrd_999", 21u, &ist) ==
             COBOL_SERDE_ERR_IO);

  CSRD_CHECK(csrd_cov_set_paths("build/u_inst_probes.tsv",
                                "build/u_hits.bin") == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_inst_repo("build", 5u, &ist) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_set_manifest(NULL) == COBOL_SERDE_OK);

  /* csrd_tool_check_cov: NULL, missing probes, empty TSV, malformed rows,
   * out-of-range binary pid, missed F/L/B probes, and 100% covered pass */
  CSRD_CHECK(csrd_tool_check_cov(NULL) == COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_cov_set_paths("build/no_probes_999.tsv",
                                "build/no_hits_999.bin") == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_check_cov(&cst) == COBOL_SERDE_ERR_IO);

  CSRD_CHECK(
      write_text_file("build/u_empty.tsv", "\nbad_row\n0\tF\ta\t1\tx\n") == 0);
  CSRD_CHECK(csrd_cov_set_paths("build/u_empty.tsv", "build/no_hits_999.bin") ==
             COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_check_cov(&cst) == COBOL_SERDE_ERR_SCHEMA_INVALID);

  {
    char long_row[420];
    FILE *bfp;
    unsigned int pids[4] = {0u, 99999u, 1u, 2u};
    memset(long_row, 'z', sizeof(long_row) - 2u);
    long_row[sizeof(long_row) - 2u] = '\n';
    long_row[sizeof(long_row) - 1u] = '\0';
    CSRD_CHECK(write_text_file("build/u_cov.tsv",
                               "000001\tF\tf.cbl\t1\tP1\n"
                               "000002\tL\tf.cbl\t2\tMOVE\n"
                               "000003\tB\tf.cbl\t3\tIF-TRUE\n"
                               "000004\tX\tf.cbl\t4\tOTHER\n") == 0);
    {
      FILE *afp = fopen("build/u_cov.tsv", "ab");
      if (afp) {
        size_t wr = fwrite(long_row, 1u, strlen(long_row), afp);
        (void)wr;
        fclose(afp);
      }
    }
    /* First check with missing hits (misses F, L, B when hits empty) */
    rm_rc = remove("build/u_cov.bin");
    (void)rm_rc;
    CSRD_CHECK(csrd_cov_set_paths("build/u_cov.tsv", "build/u_cov.bin") ==
               COBOL_SERDE_OK);
    CSRD_CHECK(csrd_tool_check_cov(&cst) == COBOL_SERDE_ERR_SCHEMA_INVALID);
    CSRD_CHECK(cst.missed == 3u);

    /* Now write pids {0, 99999, 1, 2} + hit 3 via csrd_cov_hit_str -> 100%! */
    bfp = fopen("build/u_cov.bin", "wb");
    CSRD_CHECK(bfp != NULL);
    {
      size_t wr = fwrite(pids, sizeof(unsigned int), 4u, bfp);
      (void)wr;
    }
    fclose(bfp);
    CSRD_CHECK(csrd_cov_hit_str("000003") == COBOL_SERDE_OK);
    CSRD_CHECK(csrd_tool_check_cov(&cst) == COBOL_SERDE_OK);
    CSRD_CHECK(cst.fn_cov == 1u && cst.line_cov == 1u && cst.br_cov == 1u &&
               cst.missed == 0u);
  }

  CSRD_CHECK(csrd_cov_set_paths(NULL, NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_set_quiet(0) == COBOL_SERDE_OK);

  rm_rc = remove("build/u_hits.bin");
  (void)rm_rc;
  rm_rc = remove("build/u_env_hits.bin");
  (void)rm_rc;
  rm_rc = remove("build/missing_cbl_man.lst");
  (void)rm_rc;
  rm_rc = remove("build/one_tool_man.lst");
  (void)rm_rc;
  rm_rc = remove("build/tools_CSRDCOVR.cbl");
  (void)rm_rc;
  rm_rc = remove("build/u_inst_probes.tsv");
  (void)rm_rc;
  rm_rc = remove("build/u_empty.tsv");
  (void)rm_rc;
  rm_rc = remove("build/u_cov.tsv");
  (void)rm_rc;
  rm_rc = remove("build/u_cov.bin");
  (void)rm_rc;
  return 0;
}

/**
 * @brief Exhaustively exercises remaining lexer, parser, instrumenter, and
 * repository edge branches to reach 100.00% line and branch coverage.
 * @return `0` on success, non-zero on failure.
 */
static int test_remaining_edge_branches(void) {
  static char s_buf[16384];
  static char s_out[32768];
  static char s_tsv[32768];
  csrd_doc_stats_t dst;
  csrd_type_stats_t tst;
  csrd_lint_stats_t lst;
  csrd_inst_stats_t ist;
  csrd_cov_stats_t cst;
  unsigned int out_len = 0u;
  unsigned int next_id = 1u;
  unsigned int tsv_len = 0u;
  size_t pos;
  int i;
  int rm_rc;

  CSRD_CHECK(csrd_tool_set_quiet(1) == COBOL_SERDE_OK);

  /* 1. csrd_trim_path ('\0' & all-spaces), csrd_detect_free_fmt (1-byte "*" &
   * "* fixed"), csrd_next_line (no trailing '\n'), csrd_scan_doc_tags (empty
   * "*>\n", "\t", "|", bare tags, 65x @record/@field-star/@paragraph, 33x
   * @param),
   * csrd_stmt_has_kw (spaces before '.', no '.' at EOF),
   * csrd_parse_using_params (BY VALUE + standalone '.'), and @file without
   * @brief! */
  memset(&dst, 0, sizeof(dst));
  CSRD_CHECK(csrd_tool_check_doc_buf("   ", 3u, "*", 1u, &dst) ==
             COBOL_SERDE_ERR_SCHEMA_INVALID);
  CSRD_CHECK(csrd_tool_check_doc_buf("a\0", 2u, "* fixed", 7u, &dst) ==
             COBOL_SERDE_ERR_SCHEMA_INVALID);

  pos = 0u;
  pos += (size_t)sprintf(s_buf + pos, ">>SOURCE FORMAT IS FREE\n"
                                      "*>\n"
                                      "*>\t@file onlyfile.cbl\n"
                                      "*> @module\"\n"
                                      "*> | table |\n"
                                      "*> @module m\n"
                                      "*> @record\n"
                                      "*> @field\n"
                                      "*> @field NOSTAR\n"
                                      "*> @paragraph\n"
                                      "*> @param\n"
                                      "*> @param [in]\n");
  for (i = 0; i < 66; i++) {
    pos += (size_t)sprintf(
        s_buf + pos, "*> @record R%d @field P%d* @paragraph Q%d\n", i, i, i);
  }
  for (i = 0; i < 34; i++) {
    pos += (size_t)sprintf(s_buf + pos, "*> @param A%d\n", i);
  }
  pos += (size_t)sprintf(s_buf + pos, "IDENTIFICATION DIVISION.\n"
                                      "PROGRAM-ID. P1.\n"
                                      "*> @subprogram P1\n"
                                      "*> @return r\n"
                                      "PROCEDURE DIVISION USING BY VALUE A0 .\n"
                                      "PARA-NO-DOT\n"
                                      "    .\n"
                                      "*\n"
                                      "* B\n"
                                      "    PROCEDURE NOTDIV.\n"
                                      "    MOVE 'a''b'. , ; \"unclosed\n"
                                      "END PROGRAM P1.\n"
                                      "IDENTIFICATION DIVISION.\n"
                                      "METHOD-ID. M1.\n"
                                      "*> @method M1\n"
                                      "*> @return r\n"
                                      "*> @errors e\n"
                                      "PROCEDURE DIVISION.\n"
                                      "END METHOD M1.\n"
                                      "IDENTIFICATION DIVISION.\n"
                                      "FUNCTION-ID. F1.\n"
                                      "*> @function F1\n"
                                      "*> @return r\n"
                                      "*> @errors e\n"
                                      "PROCEDURE DIVISION.\n"
                                      "END FUNCTION F1.\n"
                                      "DATA DIVISION.\n"
                                      "01 SP-REC   .\n"
                                      "01 EOF-REC");
  memset(&dst, 0, sizeof(dst));
  CSRD_CHECK(csrd_tool_check_doc_buf("free/edge.cbl", 13u, s_buf,
                                     (unsigned int)pos,
                                     &dst) == COBOL_SERDE_ERR_SCHEMA_INVALID);

  /* Single-line >2100B PROCEDURE DIVISION + Fixed-80 cbl==0 ("000100*\n") +
   * Fixed-80 continuation in div==4 + >64B doubled-quote literal with dot */
  pos = (size_t)sprintf(s_buf,
                        ">>SOURCE FORMAT IS FREE\nIDENTIFICATION DIVISION.\n"
                        "PROGRAM-ID. SL1.\nPROCEDURE DIVISION USING");
  for (i = 0; i < 80; i++) {
    pos += (size_t)sprintf(s_buf + pos, " VERY-LONG-SINGLE-LINE-ARG-%02d", i);
  }
  pos += (size_t)sprintf(
      s_buf + pos,
      ".\n    MOVE "
      "'012345678901234567890123456789012345678901234567890123456789012345''X'."
      "\n");
  memset(&dst, 0, sizeof(dst));
  CSRD_CHECK(csrd_tool_check_doc_buf("free/sl.cbl", 11u, s_buf,
                                     (unsigned int)pos,
                                     &dst) == COBOL_SERDE_ERR_SCHEMA_INVALID);
  memset(&tst, 0, sizeof(tst));
  CSRD_CHECK(csrd_tool_check_type_buf("src/sl.cbl", 10u, s_buf,
                                      (unsigned int)pos,
                                      &tst) == COBOL_SERDE_ERR_SCHEMA_INVALID);

  {
    const char *fx_doc = "000100*\n"
                         "000200 IDENTIFICATION DIVISION.\n"
                         "000300 PROGRAM-ID. FXD.\n"
                         "000400 PROCEDURE DIVISION.\n"
                         "000500 P1.\n"
                         "000600     MOVE \"AB\"\n"
                         "000700-    \"CD\" TO X.\n";
    memset(&dst, 0, sizeof(dst));
    CSRD_CHECK(csrd_tool_check_doc_buf("fxd.cbl", 7u, fx_doc,
                                       (unsigned int)strlen(fx_doc),
                                       &dst) == COBOL_SERDE_ERR_SCHEMA_INVALID);
  }

  /* 2. csrd_tool_check_type_buf edge branches */
  memset(&tst, 0, sizeof(tst));
  CSRD_CHECK(csrd_tool_check_type_buf("a.c", 3u, "0001\n000100/\n", 13u,
                                      &tst) == COBOL_SERDE_OK);
  {
    const char *era_ok =
        "000100 01 A PIC X.                                                    "
        "       EXTRA\n"
        "000200 01 B PIC X.   \n";
    memset(&tst, 0, sizeof(tst));
    CSRD_CHECK(csrd_tool_check_type_buf("copybooks/era/cobol68/ok.cpy", 28u,
                                        era_ok, (unsigned int)strlen(era_ok),
                                        &tst) == COBOL_SERDE_OK);
  }
  {
    const char *hdl_mix = ">>SOURCE FORMAT IS FREE\n"
                          "\n"
                          ">X\n"
                          "01 A PIC X.\n"
                          "01 GOOD-HDL.\n"
                          "   00 ZERO-LVL PIC X.\n"
                          "   05 T PIC X(8).\n"
                          "   05 OTHER-F PIC X.\n"
                          "   88 V VALUE 'A'.\n"
                          "   77 IGN PIC 9.\n"
                          "01 NO88-HDL.\n"
                          "   88 EARLY VALUE 'E'.\n"
                          "   05 T PIC X(8).\n"
                          "01 CSRD-WIRE-OPTS.\n"
                          "   05 T PIC X(8).\n"
                          "   88 V VALUE 'W'.\n"
                          "01 CSRD-DISP-CA.\n"
                          "   05 T PIC X(8).\n"
                          "   88 V VALUE 'D'.\n";
    const char *sdk_nd = ">>SOURCE FORMAT IS FREE\n"
                         "IDENTIFICATION DIVISION.\n"
                         "PROGRAM-ID. PND.\n"
                         "PROCEDURE NOTDIV.\n";
    memset(&tst, 0, sizeof(tst));
    CSRD_CHECK(csrd_tool_check_type_buf("copybooks/free/mix.cpy", 22u, hdl_mix,
                                        (unsigned int)strlen(hdl_mix), &tst) ==
               COBOL_SERDE_ERR_SCHEMA_INVALID);
    CSRD_CHECK(tst.violations == 1u);
    memset(&tst, 0, sizeof(tst));
    CSRD_CHECK(csrd_tool_check_type_buf("src/pnd.cbl", 11u, sdk_nd,
                                        (unsigned int)strlen(sdk_nd),
                                        &tst) == COBOL_SERDE_OK);
  }

  /* 3. csrd_tool_check_lint_buf edge branches */
  {
    const char *lnt_ok = ">>SOURCE FORMAT IS FREE\n"
                         "IF X > 0 CONTINUE END-IF\n"
                         "STOP 'MSG'\n"
                         "GOBACK CONTINUE\n"
                         "EXIT PROGRAM CONTINUE.\n";
    memset(&lst, 0, sizeof(lst));
    CSRD_CHECK(csrd_tool_check_lint_buf("cobol/free/ok.cbl", 17u, lnt_ok,
                                        (unsigned int)strlen(lnt_ok),
                                        &lst) == COBOL_SERDE_OK);
    CSRD_CHECK(csrd_tool_check_lint_buf("cobol/fixed/ok.cbl", 18u, "000100/\n",
                                        8u, &lst) == COBOL_SERDE_OK);
  }

  /* 4. csrd_run_manifest_pass missing manifest + csrd_cov env=="" */
  CSRD_CHECK(csrd_tool_set_manifest("build/no_such_man_999.lst") ==
             COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_check_doc_repo(&dst) == COBOL_SERDE_ERR_IO);
  CSRD_CHECK(csrd_tool_set_manifest(NULL) == COBOL_SERDE_OK);

  csrd_test_setenv("CSRD_COV_DATA_FILE", "");
  csrd_test_setenv("CSRD_COV_PROBES_FILE", "");
  CSRD_CHECK(csrd_cov_set_paths(NULL, NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_check_cov(&cst) != COBOL_SERDE_ERR_INVALID_ARG);
  CSRD_CHECK(csrd_cov_set_paths("build/u_probes.tsv",
                                "build/u_same_hits.bin") == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_cov_hit_str("000009") == COBOL_SERDE_OK);
  csrd_test_setenv("CSRD_COV_DATA_FILE", "build/u_same_hits.bin");
  CSRD_CHECK(csrd_cov_hit_str("000010") == COBOL_SERDE_OK);
  csrd_test_setenv("CSRD_COV_DATA_FILE", NULL);
  csrd_test_setenv("CSRD_COV_PROBES_FILE", NULL);
  CSRD_CHECK(csrd_cov_set_paths(NULL, NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_check_cov(&cst) != COBOL_SERDE_ERR_INVALID_ARG);
  rm_rc = remove("build/u_same_hits.bin");
  (void)rm_rc;

  /* 5. csrd_tool_inst_buf edge branches */
  pos = 0u;
  pos += (size_t)sprintf(s_buf + pos, ">>SOURCE FORMAT IS FREE\n"
                                      "> 1\n"
                                      ">>DEFINE\n"
                                      ">>TURN EC-ALL CHECKING ON\n"
                                      ">>ELSE\n"
                                      ">>END-IF\n");
  for (i = 0; i < 18; i++) {
    pos += (size_t)sprintf(s_buf + pos, ">>DEFINE D%d\n", i);
  }
  pos += (size_t)sprintf(s_buf + pos,
                         "PROGRAM-ID. NO-ID-DIV.\n"
                         "IDENTIFICATION DIVISION.\n"
                         "PROGRAM-ID. INST-EDGE.\n"
                         "PROCEDURE NOTDIV.\n"
                         "PROCEDURE DIVISION\n"
                         "    USING A\n"
                         "    B.\n"
                         "P1.\n"
                         "    ELSE\n"
                         "    END-IF\n"
                         "    IF X > 1 MOVE 'A' TO Y ELSE MOVE 'B' TO Y.\n"
                         "    MOVE 1 TO X   \n"
                         "BARE-AREA-A\n");
  for (i = 0; i < 34; i++) {
    pos += (size_t)sprintf(s_buf + pos, "    IF X = %d\n", i);
  }
  pos += (size_t)sprintf(s_buf + pos, "    CONTINUE.\n"
                                      "END CLASS DUMMY.\n"
                                      "END PROGRAM INST-EDGE.");
  memset(&ist, 0, sizeof(ist));
  next_id = 1u;
  tsv_len = 0u;
  CSRD_CHECK(csrd_tool_inst_buf("cobol/free/ie.cbl", 17u, s_buf,
                                (unsigned int)pos, s_out,
                                (unsigned int)sizeof(s_out), &out_len, &next_id,
                                s_tsv, (unsigned int)sizeof(s_tsv), &tsv_len,
                                &ist) == COBOL_SERDE_OK);

  {
    const char *fx_inst = "000100/\n"
                          "000200 IDENTIFICATION DIVISION.\n"
                          "000300 PROGRAM-ID. FXI.\n"
                          "000400 PROCEDURE DIVISION.\n"
                          "000500 P1.\n"
                          "000600   .\n";
    memset(&ist, 0, sizeof(ist));
    next_id = 1u;
    tsv_len = 0u;
    CSRD_CHECK(csrd_tool_inst_buf("cobol/fixed/fxi.cbl", 19u, fx_inst,
                                  (unsigned int)strlen(fx_inst), s_out,
                                  (unsigned int)sizeof(s_out), &out_len,
                                  &next_id, s_tsv, (unsigned int)sizeof(s_tsv),
                                  &tsv_len, &ist) == COBOL_SERDE_OK);
  }

  /* 6. csrd_tool_inst_repo: empty manifest (0-byte write), free+fixed+comment+
   * copybook manifest, and 35,000-line overflow in csrd_tool_inst_repo */
  CSRD_CHECK(csrd_cov_set_paths("build/u_zero_probes.tsv",
                                "build/u_zero_hits.bin") == COBOL_SERDE_OK);
  CSRD_CHECK(write_text_file("build/u_empty_man.lst", "") == 0);
  CSRD_CHECK(csrd_tool_set_manifest("build/u_empty_man.lst") == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_inst_repo("build", 5u, &ist) == COBOL_SERDE_OK);

  CSRD_CHECK(write_text_file("build/u_mix_man.lst",
                             "# long comment line\n"
                             "copybooks/free/cobol_serde_errors.cpy\n"
                             "cobol/free/cobol_serde_lib.cbl\n"
                             "cobol/fixed/cobol_serde_lib.cbl") == 0);
  CSRD_CHECK(csrd_tool_set_manifest("build/u_mix_man.lst") == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_inst_repo("build", 5u, &ist) == COBOL_SERDE_OK);

  {
    FILE *hfp = fopen("tools/_tmp_huge_inst.cbl", "wb");
    CSRD_CHECK(hfp != NULL);
    fprintf(hfp,
            ">>SOURCE FORMAT IS FREE\nIDENTIFICATION DIVISION.\nPROGRAM-ID. "
            "HUGE.\nPROCEDURE DIVISION.\nP1.\n");
    for (i = 0; i < 35000; i++) {
      fprintf(hfp, "    MOVE 1 TO X\n");
    }
    fprintf(hfp, "    GOBACK.\n");
    fclose(hfp);
    CSRD_CHECK(write_text_file("build/u_huge_man.lst",
                               "tools/_tmp_huge_inst.cbl\n") == 0);
    CSRD_CHECK(csrd_tool_set_manifest("build/u_huge_man.lst") ==
               COBOL_SERDE_OK);
    CSRD_CHECK(csrd_tool_inst_repo("build", 5u, &ist) == COBOL_SERDE_ERR_IO);
    rm_rc = remove("tools/_tmp_huge_inst.cbl");
    (void)rm_rc;
    rm_rc = remove("build/u_huge_man.lst");
    (void)rm_rc;
  }

  /* 7. csrd_tool_check_cov with out-of-range pid row & no trailing '\n' */
  CSRD_CHECK(write_text_file("build/u_oor.tsv", "99999\tF\ta.cbl\t1\tX") == 0);
  CSRD_CHECK(csrd_cov_set_paths("build/u_oor.tsv", "build/no_hits_999.bin") ==
             COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_check_cov(&cst) == COBOL_SERDE_ERR_SCHEMA_INVALID);

  /* 8. Edge tokens for GCC branch completeness: non-XZUN quote prefix,
   * missing @return with @subprogram+@errors, single '>', lvl 00, lone 01 */
  {
    const char *gcc_edge = ">>SOURCE FORMAT IS FREE\n"
                           "*> @file edge_gcc.cbl\n"
                           "*> @module edge_gcc\n"
                           "*> @brief GCC branch completeness snippet.\n"
                           "*> @subprogram EDGEGCC Test missing return.\n"
                           "*> @errors Never.\n"
                           "IDENTIFICATION DIVISION.\n"
                           "PROGRAM-ID. EDGEGCC.\n"
                           "DATA DIVISION.\n"
                           "WORKING-STORAGE SECTION.\n"
                           "00 BAD-LVL PIC X(1).\n"
                           "01\n"
                           "PROCEDURE DIVISION.\n"
                           "*> @paragraph P-EDGE Test edge tokens.\n"
                           "P-EDGE.\n"
                           "> 1\n"
                           "    DISPLAY A\"foo\" END-DISPLAY\n"
                           "    GOBACK.\n"
                           "END PROGRAM EDGEGCC.\n";
    csrd_doc_stats_t edge_ds;
    memset(&edge_ds, 0, sizeof(edge_ds));
    CSRD_CHECK(csrd_tool_check_doc_buf("cobol/free/edge_gcc.cbl", 23u, gcc_edge,
                                       (unsigned int)strlen(gcc_edge),
                                       &edge_ds) ==
               COBOL_SERDE_ERR_SCHEMA_INVALID);
  }

  CSRD_CHECK(csrd_tool_set_manifest(NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_cov_set_paths(NULL, NULL) == COBOL_SERDE_OK);
  CSRD_CHECK(csrd_tool_set_quiet(0) == COBOL_SERDE_OK);

  rm_rc = remove("build/u_zero_probes.tsv");
  (void)rm_rc;
  rm_rc = remove("build/u_empty_man.lst");
  (void)rm_rc;
  rm_rc = remove("build/u_mix_man.lst");
  (void)rm_rc;
  rm_rc = remove("build/cobol_free_cobol_serde_lib.cbl");
  (void)rm_rc;
  rm_rc = remove("build/cobol_fixed_cobol_serde_lib.cbl");
  (void)rm_rc;
  rm_rc = remove("build/u_oor.tsv");
  (void)rm_rc;
  return 0;
}

/**
 * @brief Entry point for `cobol_serde_tool_io.c` unit test suite.
 * @return `0` on full pass, non-zero on failure.
 */
int main(void) {
  int rc = test_manifest_and_quiet_helpers();
  if (rc != 0) {
    return rc;
  }
  rc = test_doc_checker_branches();
  if (rc != 0) {
    return rc;
  }
  rc = test_type_checker_branches();
  if (rc != 0) {
    return rc;
  }
  rc = test_lint_checker_branches();
  if (rc != 0) {
    return rc;
  }
  rc = test_instrumenter_and_coverage_branches();
  if (rc != 0) {
    return rc;
  }
  rc = test_remaining_edge_branches();
  if (rc != 0) {
    return rc;
  }
  rc = puts("PASS: test_tool_io");
  return (rc < 0) ? 1 : 0;
}

/** @} */

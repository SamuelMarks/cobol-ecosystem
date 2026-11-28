/**
 * @file test_generated_shim.c
 * @brief Exercises 100% of functions, lines, and branches in the generated
 * COBOL ABI shim (`src/generated/cobol_serde_cobol_shim.c`).
 * @defgroup cobol_serde_tests_shim Generated Shim Coverage Suite
 * @{
 */

/* clang-format off */
#include "cobol_serde_cobol_shim.h"
#include <stdio.h>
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
 * @brief Entry point exercising every branch of `cdd_cobol_str_to_pic_x`.
 * @return `0` on full pass, non-zero on failure.
 */
int main(void) {
  char buf[8];
  int rc;

  /* 1. NULL cob_buf -> -1 */
  rc = cdd_cobol_str_to_pic_x("abc", NULL, 8u);
  CSRD_CHECK(rc == -1);

  /* 2. cob_len == 0 -> 0 (untouched buffer) */
  memset(buf, 'Z', sizeof(buf));
  rc = cdd_cobol_str_to_pic_x("abc", buf, 0u);
  CSRD_CHECK(rc == 0);
  CSRD_CHECK(buf[0] == 'Z');

  /* 3. NULL c_str -> space-filled cob_buf */
  memset(buf, 'Z', sizeof(buf));
  rc = cdd_cobol_str_to_pic_x(NULL, buf, 8u);
  CSRD_CHECK(rc == 0);
  CSRD_CHECK(memcmp(buf, "        ", 8u) == 0);

  /* 4. Empty c_str (copy_n == 0) -> space-filled cob_buf */
  memset(buf, 'Z', sizeof(buf));
  rc = cdd_cobol_str_to_pic_x("", buf, 8u);
  CSRD_CHECK(rc == 0);
  CSRD_CHECK(memcmp(buf, "        ", 8u) == 0);

  /* 5. Shorter c_str (s_len < cob_len, copy_n > 0) */
  memset(buf, 'Z', sizeof(buf));
  rc = cdd_cobol_str_to_pic_x("HI", buf, 8u);
  CSRD_CHECK(rc == 0);
  CSRD_CHECK(memcmp(buf, "HI      ", 8u) == 0);

  /* 6. Exact length c_str (s_len == cob_len) */
  rc = cdd_cobol_str_to_pic_x("12345678", buf, 8u);
  CSRD_CHECK(rc == 0);
  CSRD_CHECK(memcmp(buf, "12345678", 8u) == 0);

  /* 7. Longer c_str (s_len > cob_len -> clamped to cob_len) */
  rc = cdd_cobol_str_to_pic_x("1234567890ABCDEF", buf, 8u);
  CSRD_CHECK(rc == 0);
  CSRD_CHECK(memcmp(buf, "12345678", 8u) == 0);

  rc = puts("PASS: test_generated_shim");
  return (rc < 0) ? 1 : 0;
}

/** @} */

/**
 * @file cobol_serde_alloc.c
 * @brief Unified heap allocator routing through `c_cdd` memory hooks and
 * `cdd_json_set_allocation_functions` for deterministic OOM fault injection.
 * @ingroup cobol_serde_internal
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <string.h>
/* clang-format on */

/** @brief Monotonic handle generation sequence counter (`>= 1`). */
static cobol_serde_u32_t g_csrd_gen_seq = 1u;

/** @brief Non-zero once `cdd_json_set_allocation_functions` is bound. */
static cobol_serde_i32_t g_csrd_hooks_installed = 0;

/**
 * @brief Custom `JSON_Malloc_Function` forwarding `json_dom` allocations into
 * `c_cdd_do_malloc` so `g_cdd_alloc_fail` covers all JSON DOM allocations.
 *
 * @param[in] sz Number of bytes requested by `json_dom`.
 * @return Allocated memory block, or `NULL` on OOM / injected failure.
 */
static void *csrd_json_malloc_cb(size_t sz) {
  void *ptr = NULL;
  cdd_c_error_t rc = c_cdd_do_malloc(sz, &ptr);
  return (rc == CDD_C_SUCCESS) ? ptr : NULL;
}

/**
 * @brief Custom `JSON_Free_Function` forwarding `json_dom` frees into
 * `c_cdd_do_free`.
 *
 * @param[in] ptr Memory block to release (may be `NULL`).
 */
static void csrd_json_free_cb(void *ptr) {
  g_cdd_last_alloc_err = c_cdd_do_free(ptr);
}

/**
 * @brief Ensures `json_dom` allocation callbacks are bound to `c_cdd_do_*`.
 *
 * @return Always `COBOL_SERDE_OK`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_ensure_hooks(void) {
  if (!g_csrd_hooks_installed) {
    cdd_c_error_t rc = cdd_json_set_allocation_functions(csrd_json_malloc_cb,
                                                         csrd_json_free_cb);
    g_csrd_hooks_installed = 1;
    return cobol_serde_error_from_cdd(rc);
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_ensure_alloc_hooks(void) {
  return csrd_ensure_hooks();
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_test_set_alloc_fail_after(cobol_serde_i32_t fail_after) {
  cobol_serde_error_t hrc = csrd_ensure_hooks();
  if (fail_after < 0) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  g_cdd_alloc_fail = (int)fail_after;
  g_cdd_strdup_fail = 0;
  g_cdd_cst_realloc_fail = 0;
  return hrc;
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_next_generation(cobol_serde_u32_t *out_gen) {
  cobol_serde_u32_t g = g_csrd_gen_seq;
  cobol_serde_u32_t next = g + 1u;
  cobol_serde_u32_t nz = (next | (0u - next)) >> 31;
  g_csrd_gen_seq = next + (1u - nz);
  *out_gen = g;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_malloc(size_t sz,
                                                       void **out_ptr) {
  cobol_serde_error_t hrc = csrd_ensure_hooks();
  cdd_c_error_t rc;
  *out_ptr = NULL;
  rc = c_cdd_do_malloc(sz, out_ptr);
  return cobol_serde_keep_err(hrc, cobol_serde_error_from_cdd(rc));
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_calloc(size_t count, size_t sz,
                                                       void **out_ptr) {
  cobol_serde_error_t hrc = csrd_ensure_hooks();
  cdd_c_error_t rc;
  *out_ptr = NULL;
  rc = c_cdd_do_calloc(count, sz, out_ptr);
  return cobol_serde_keep_err(hrc, cobol_serde_error_from_cdd(rc));
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_realloc(void *ptr,
                                                        size_t new_sz,
                                                        void **out_ptr) {
  cobol_serde_error_t hrc = csrd_ensure_hooks();
  cdd_c_error_t rc;
  *out_ptr = NULL;
  rc = c_cdd_do_realloc(ptr, new_sz, out_ptr);
  return cobol_serde_keep_err(hrc, cobol_serde_error_from_cdd(rc));
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_strndup(const char *src,
                                                        size_t len,
                                                        char **out_str) {
  char *buf = NULL;
  cobol_serde_error_t rc = csrd_malloc(len + 1u, (void **)&buf);
  *out_str = NULL;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (len > 0u) {
    memcpy(buf, src, len);
  }
  buf[len] = '\0';
  *out_str = buf;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_strdup(const char *src,
                                                       char **out_str) {
  size_t len = (src != NULL) ? strlen(src) : 0u;
  return csrd_strndup(src, len, out_str);
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_free(void *ptr) {
  cdd_c_error_t rc = c_cdd_do_free(ptr);
  return cobol_serde_error_from_cdd(rc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_cstr_free(char *cstr) {
  return csrd_free(cstr);
}

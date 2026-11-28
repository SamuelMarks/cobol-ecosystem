/**
 * @file cobol_serde_stream.c
 * @brief Module H — Incremental non-blocking push JSON parser over
 * `cdd_json_push_parser`.
 * @ingroup cobol_serde_ffi
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <string.h>
/* clang-format on */

/**
 * @brief Validates a `cobol_serde_push_t` handle's pointer and magic tag.
 *
 * @param[in] push Handle to inspect.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_HANDLE`, or
 * `STALE_HANDLE`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_push_check(const cobol_serde_push_t *push) {
  if (!push) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (push->magic == CSRD_FREED_MAGIC) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  if (push->magic != COBOL_SERDE_MAGIC_PUSH) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_push_new(cobol_serde_push_t **out_push) {
  cobol_serde_push_t *h = NULL;
  cobol_serde_error_t rc;
  cdd_c_error_t crc;
  if (!out_push) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_push = NULL;
  rc = csrd_calloc(1u, sizeof(*h), (void **)&h);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_push_parser_init(&h->parser);
  h->magic = COBOL_SERDE_MAGIC_PUSH;
  rc = cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                            csrd_next_generation(&h->generation));
  h->slot = 0u;
  h->active = 1;
  *out_push = h;
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_push_feed(cobol_serde_push_t *push, const char *chunk_buf,
                      cobol_serde_u32_t chunk_len) {
  cobol_serde_error_t rc = csrd_push_check(push);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!chunk_buf && chunk_len > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (chunk_len == 0u) {
    return COBOL_SERDE_OK;
  }
  crc = cdd_json_push_parser_feed(&push->parser, chunk_buf, (size_t)chunk_len);
  return cobol_serde_error_from_cdd(crc);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_push_state(const cobol_serde_push_t *push,
                       cobol_serde_i32_t *out_depth,
                       cobol_serde_i32_t *out_in_string) {
  cobol_serde_error_t rc = csrd_push_check(push);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_depth && !out_in_string) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (out_depth) {
    *out_depth = (cobol_serde_i32_t)push->parser.depth;
  }
  if (out_in_string) {
    *out_in_string = (cobol_serde_i32_t)(push->parser.in_string ? 1 : 0);
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_push_finish(cobol_serde_push_t *push, cobol_serde_val_t **out_val) {
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc = csrd_push_check(push);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  if (push->parser.len == 0u || push->parser.depth > 0 ||
      push->parser.in_string) {
    return COBOL_SERDE_ERR_PUSH_INCOMPLETE;
  }
  crc = cdd_json_push_parser_finish(&push->parser, &raw);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  return csrd_val_wrap(raw, 1, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_push_free(cobol_serde_push_t *push) {
  cobol_serde_error_t rc = csrd_push_check(push);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (push->slot != 0u) {
    rc = csrd_legacy_vacate_slot(COBOL_SERDE_HDL_PUSH, push->slot);
  }
  crc = cdd_json_push_parser_free(&push->parser);
  push->magic = CSRD_FREED_MAGIC;
  push->active = 0;
  rc = cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(crc));
  return cobol_serde_keep_err(rc, csrd_free(push));
}

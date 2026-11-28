/**
 * @file cobol_serde_parse.c
 * @brief Module A — JSON parsing, configurable parser options, and structured
 * line/column/offset diagnostics.
 * @ingroup cobol_serde_ffi
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <stdio.h>
#include <string.h>
/* clang-format on */

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_version(char *out_buf, cobol_serde_u32_t buf_cap,
                    cobol_serde_u32_t *out_len) {
  return cobol_serde_cstr_to_picx(COBOL_SERDE_VERSION_STR, out_buf, buf_cap,
                                  out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_json_opts_default(cobol_serde_parse_opts_t *out_opts) {
  if (!out_opts) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  out_opts->allow_comments = 0;
  out_opts->allow_trailing_commas = 0;
  out_opts->reject_duplicate_keys = 0;
  out_opts->max_depth = 0u;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_wire_opts_default(cobol_serde_wire_opts_t *out_opts) {
  if (!out_opts) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  out_opts->codepage = (cobol_serde_i32_t)COBOL_SERDE_CP_UTF8;
  out_opts->big_endian = 0;
  out_opts->round_mode = (cobol_serde_i32_t)COBOL_SERDE_ROUND_HALF_UP;
  out_opts->naming_case = (cobol_serde_i32_t)COBOL_SERDE_CASE_SNAKE;
  return COBOL_SERDE_OK;
}

/**
 * @brief Inspects a parsed JSON tree recursively to detect container depth
 * exceeding `max_depth`.
 *
 * @param[in] node Current `JSON_Value *` node.
 * @param[in] cur_depth Current 0-based container depth.
 * @param[in] max_depth Maximum allowed depth (`>= 1`).
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_DEPTH_LIMIT`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_check_depth(const JSON_Value *node, cobol_serde_u32_t cur_depth,
                 cobol_serde_u32_t max_depth) {
  size_t i;
  if (node->type == JSONObject) {
    const JSON_Object *obj = node->object_val;
    if (cur_depth + 1u > max_depth) {
      return COBOL_SERDE_ERR_DEPTH_LIMIT;
    }
    for (i = 0u; i < obj->count; i++) {
      cobol_serde_error_t rc =
          csrd_check_depth(obj->values[i], cur_depth + 1u, max_depth);
      if (rc != COBOL_SERDE_OK) {
        return rc;
      }
    }
  } else if (node->type == JSONArray) {
    const JSON_Array *arr = node->array_val;
    if (cur_depth + 1u > max_depth) {
      return COBOL_SERDE_ERR_DEPTH_LIMIT;
    }
    for (i = 0u; i < arr->count; i++) {
      cobol_serde_error_t rc =
          csrd_check_depth(arr->items[i], cur_depth + 1u, max_depth);
      if (rc != COBOL_SERDE_OK) {
        return rc;
      }
    }
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_json_parse_opts(const char *json_buf, cobol_serde_u32_t json_len,
                            cobol_serde_i32_t trim_spaces,
                            const cobol_serde_parse_opts_t *opts,
                            cobol_serde_val_t **out_val,
                            cobol_serde_diag_t *out_diag) {
  char *cstr = NULL;
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc;
  struct cdd_json_parse_error perr;

  if (out_diag) {
    memset(out_diag, 0, sizeof(*out_diag));
  }
  if (!out_val || (!json_buf && json_len > 0u)) {
    if (out_diag) {
      out_diag->err_code = (cobol_serde_i32_t)COBOL_SERDE_ERR_NULL_POINTER;
    }
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;

  rc = cobol_serde_picx_to_cstr(json_buf, json_len, trim_spaces, &cstr);
  if (rc != COBOL_SERDE_OK) {
    if (out_diag) {
      out_diag->err_code = (cobol_serde_i32_t)rc;
    }
    return rc;
  }

  memset(&perr, 0, sizeof(perr));
  if (!opts || (!opts->allow_comments && !opts->allow_trailing_commas &&
                !opts->reject_duplicate_keys && opts->max_depth == 0u)) {
    cdd_c_error_t crc = cdd_json_parse_string_ex(cstr, &raw, &perr);
    rc = cobol_serde_error_from_cdd(crc);
    if (rc != COBOL_SERDE_OK && out_diag) {
      out_diag->err_code = (cobol_serde_i32_t)rc;
      out_diag->line = (cobol_serde_u32_t)perr.line;
      out_diag->column = (cobol_serde_u32_t)perr.column;
      out_diag->byte_offset = (cobol_serde_u32_t)perr.byte_offset;
    }
  } else {
    struct cdd_json_parse_options copts;
    cdd_c_error_t crc;
    copts.allow_comments = (int)opts->allow_comments;
    copts.allow_trailing_commas = (int)opts->allow_trailing_commas;
    copts.reject_duplicate_keys = (int)opts->reject_duplicate_keys;
    copts.max_depth = (size_t)opts->max_depth;
    crc = cdd_json_parse_string_with_options(cstr, &copts, &raw);
    if (crc != CDD_C_SUCCESS) {
      rc = cobol_serde_error_from_cdd(crc);
      if (rc == COBOL_SERDE_ERR_PARSE) {
        if (opts->reject_duplicate_keys) {
          struct cdd_json_parse_options probe_opts = copts;
          JSON_Value *probe = NULL;
          probe_opts.reject_duplicate_keys = 0;
          if (cdd_json_parse_string_with_options(cstr, &probe_opts, &probe) ==
              CDD_C_SUCCESS) {
            cdd_c_error_t frc = cdd_json_value_free(probe);
            rc = cobol_serde_keep_err(COBOL_SERDE_ERR_DUP_KEY,
                                      cobol_serde_error_from_cdd(frc));
          }
        }
        if (rc == COBOL_SERDE_ERR_PARSE && opts->max_depth > 0u) {
          struct cdd_json_parse_options probe_opts = copts;
          JSON_Value *probe = NULL;
          probe_opts.max_depth = 0u;
          if (cdd_json_parse_string_with_options(cstr, &probe_opts, &probe) ==
              CDD_C_SUCCESS) {
            cdd_c_error_t frc = cdd_json_value_free(probe);
            rc = cobol_serde_keep_err(COBOL_SERDE_ERR_DEPTH_LIMIT,
                                      cobol_serde_error_from_cdd(frc));
          }
        }
      }
      if (out_diag) {
        out_diag->err_code = (cobol_serde_i32_t)rc;
        out_diag->line = 1u;
        out_diag->column = 1u;
        out_diag->byte_offset = 0u;
      }
    } else if (opts->max_depth > 0u) {
      rc = csrd_check_depth(raw, 0u, opts->max_depth);
      if (rc != COBOL_SERDE_OK) {
        cdd_c_error_t frc = cdd_json_value_free(raw);
        raw = NULL;
        rc = cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(frc));
        if (out_diag) {
          out_diag->err_code = (cobol_serde_i32_t)rc;
        }
      }
    }
  }

  rc = cobol_serde_keep_err(rc, csrd_free(cstr));
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  return csrd_val_wrap(raw, 1, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_json_parse(const char *json_buf, cobol_serde_u32_t json_len,
                       cobol_serde_i32_t trim_spaces,
                       cobol_serde_val_t **out_val,
                       cobol_serde_diag_t *out_diag) {
  return cobol_serde_json_parse_opts(json_buf, json_len, trim_spaces, NULL,
                                     out_val, out_diag);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_json_parse_file(const char *path_buf, cobol_serde_u32_t path_len,
                            cobol_serde_val_t **out_val,
                            cobol_serde_diag_t *out_diag) {
  char *cpath = NULL;
  JSON_Value *raw = NULL;
  cobol_serde_error_t rc;
  cdd_c_error_t crc;

  if (out_diag) {
    memset(out_diag, 0, sizeof(*out_diag));
  }
  if (!out_val || !path_buf || path_len == 0u) {
    if (out_diag) {
      out_diag->err_code = (cobol_serde_i32_t)COBOL_SERDE_ERR_NULL_POINTER;
    }
    return (!out_val || !path_buf) ? COBOL_SERDE_ERR_NULL_POINTER
                                   : COBOL_SERDE_ERR_INVALID_ARG;
  }
  *out_val = NULL;

  rc = cobol_serde_picx_to_cstr(path_buf, path_len, 1, &cpath);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  crc = cdd_json_parse_file(cpath, &raw);
  rc = cobol_serde_keep_err(cobol_serde_error_from_cdd(crc), csrd_free(cpath));
  if (rc != COBOL_SERDE_OK) {
    if (out_diag) {
      out_diag->err_code = (cobol_serde_i32_t)rc;
    }
    return rc;
  }
  return csrd_val_wrap(raw, 1, out_val);
}

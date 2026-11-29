/**
 * @file cobol_serde_record.c
 * @brief Module J — COBOL Copybook / `01` Record / `TYPEDEF` / `CLASS-ID` /
 * `DCLGEN` parser and bidirectional JSON, NDJSON, RFC 6902/7396 Patch, Scalar,
 * Array, and `application/x-www-form-urlencoded` codecs.
 * @ingroup cobol_serde_ffi
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* clang-format on */

/**
 * @brief Validates a `cobol_serde_type_t` handle's pointer and magic tag.
 *
 * @param[in] th Type handle to inspect.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_HANDLE`, or
 * `STALE_HANDLE`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_type_check(const cobol_serde_type_t *th) {
  if (!th) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (th->magic == CSRD_FREED_MAGIC) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  if (th->magic != COBOL_SERDE_MAGIC_TYPE) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  return COBOL_SERDE_OK;
}

/* ========================================================================= *
 * Shared Wire Scalar <-> JSON_Value * Codecs                                *
 * ========================================================================= */

COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_wire_scalar_to_jval(
    cobol_serde_scalar_kind_t kind, const cobol_serde_u8_t *bytes,
    cobol_serde_u32_t byte_len, cobol_serde_u32_t digits,
    cobol_serde_u32_t scale, cobol_serde_i32_t is_signed,
    cobol_serde_i32_t sign_mode, const cobol_serde_wire_opts_t *wire_opts,
    JSON_Value **out_jval) {
  cobol_serde_wire_opts_t wdef;
  const cobol_serde_wire_opts_t *wo = wire_opts ? wire_opts : &wdef;
  cobol_serde_error_t rc = cobol_serde_wire_opts_default(&wdef);
  cdd_c_error_t crc;
  *out_jval = NULL;

  if (kind == COBOL_SERDE_SCALAR_STR || kind == COBOL_SERDE_SCALAR_NATIONAL ||
      kind == COBOL_SERDE_SCALAR_UTF8) {
    cobol_serde_codepage_t cp = (cobol_serde_codepage_t)wo->codepage;
    size_t ucap = (size_t)byte_len * 4u + 4u;
    char *ubuf = NULL;
    cobol_serde_u32_t ulen = 0u;
    if (kind == COBOL_SERDE_SCALAR_UTF8) {
      cp = COBOL_SERDE_CP_UTF8;
    } else if (kind == COBOL_SERDE_SCALAR_NATIONAL &&
               cp != COBOL_SERDE_CP_UTF16BE && cp != COBOL_SERDE_CP_UTF16LE) {
      cp = wo->big_endian ? COBOL_SERDE_CP_UTF16BE : COBOL_SERDE_CP_UTF16LE;
    }
    rc = csrd_malloc(ucap, (void **)&ubuf);
    if (rc != COBOL_SERDE_OK) {
      return rc;
    }
    rc = cobol_serde_transcode_to_utf8((const char *)bytes, byte_len, cp, 1,
                                       ubuf, (cobol_serde_u32_t)ucap, &ulen);
    if (rc == COBOL_SERDE_OK) {
      crc = cdd_json_value_init_string_with_len(ubuf, (size_t)ulen, out_jval);
      rc = cobol_serde_error_from_cdd(crc);
    }
    return cobol_serde_keep_err(rc, csrd_free(ubuf));
  }

  if (kind == COBOL_SERDE_SCALAR_BLOB) {
    static const char k_hex[] = "0123456789abcdef";
    char *hbuf = NULL;
    cobol_serde_u32_t i;
    rc = csrd_malloc((size_t)byte_len * 2u + 1u, (void **)&hbuf);
    if (rc != COBOL_SERDE_OK) {
      return rc;
    }
    for (i = 0u; i < byte_len; i++) {
      hbuf[i * 2u] = k_hex[bytes[i] >> 4];
      hbuf[i * 2u + 1u] = k_hex[bytes[i] & 0x0Fu];
    }
    crc = cdd_json_value_init_string_with_len(hbuf, (size_t)byte_len * 2u,
                                              out_jval);
    rc = cobol_serde_error_from_cdd(crc);
    return cobol_serde_keep_err(rc, csrd_free(hbuf));
  }

  if (kind == COBOL_SERDE_SCALAR_BOOL) {
    int b = 0;
    if (byte_len > 0u) {
      cobol_serde_u8_t v = bytes[0];
      b = (v != 0u && v != (cobol_serde_u8_t)'0' && v != 0xF0u &&
           v != (cobol_serde_u8_t)' ' && v != 0x40u &&
           v != (cobol_serde_u8_t)'N' && v != (cobol_serde_u8_t)'n')
              ? 1
              : 0;
    }
    crc = cdd_json_value_init_boolean(b, out_jval);
    return cobol_serde_error_from_cdd(crc);
  }

  if (kind == COBOL_SERDE_SCALAR_F64) {
    double dv = 0.0;
    if (byte_len == 4u) {
      float fv = 0.0f;
      memcpy(&fv, bytes, 4u);
      dv = (double)fv;
    } else if (byte_len == 8u) {
      memcpy(&dv, bytes, 8u);
    } else {
      return COBOL_SERDE_ERR_INVALID_ARG;
    }
    crc = cdd_json_value_init_number(dv, out_jval);
    return cobol_serde_error_from_cdd(crc);
  }

  if (kind == COBOL_SERDE_SCALAR_I32 || kind == COBOL_SERDE_SCALAR_I64 ||
      kind == COBOL_SERDE_SCALAR_COMP) {
    cobol_serde_i64_t iv = 0;
    int be = (kind == COBOL_SERDE_SCALAR_COMP) ? 1 : (wo->big_endian ? 1 : 0);
    rc = cobol_serde_comp_unpack_i64(bytes, byte_len, is_signed, be, &iv);
    if (rc != COBOL_SERDE_OK) {
      return rc;
    }
    if (scale > 0u) {
      cobol_serde_decimal_t dec;
      char dstr[48];
      cobol_serde_u32_t dlen = 0u;
      rc = cobol_serde_decimal_from_i64(iv, 0u, &dec);
      dec.scale = (cobol_serde_u8_t)scale;
      rc = cobol_serde_keep_err(
          rc, cobol_serde_decimal_to_str(&dec, dstr, 47u, &dlen));
      if (rc != COBOL_SERDE_OK) {
        return rc;
      }
      dstr[dlen] = '\0';
      rc = csrd_ensure_alloc_hooks();
      crc = cdd_json_parse_string(dstr, out_jval);
      if (crc == CDD_C_SUCCESS) {
        rc = csrd_strndup(dstr, (size_t)dlen, &(*out_jval)->raw_num_str);
        if (rc != COBOL_SERDE_OK) {
          cdd_c_error_t frc = cdd_json_value_free(*out_jval);
          *out_jval = NULL;
          return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(frc));
        }
      }
      return cobol_serde_keep_err(cobol_serde_error_from_cdd(crc), rc);
    }
    if (digits > 38u) {
      return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
    }
    crc = cdd_json_value_init_int64((int64_t)iv, out_jval);
    return cobol_serde_error_from_cdd(crc);
  }

  if (kind == COBOL_SERDE_SCALAR_COMP3 || kind == COBOL_SERDE_SCALAR_ZONED) {
    cobol_serde_decimal_t dec;
    char dstr[48];
    cobol_serde_u32_t dlen = 0u;
    if (kind == COBOL_SERDE_SCALAR_COMP3) {
      rc = cobol_serde_comp3_unpack(bytes, byte_len, scale, &dec);
    } else {
      rc =
          cobol_serde_zoned_unpack(bytes, byte_len, scale, is_signed, sign_mode,
                                   (cobol_serde_codepage_t)wo->codepage, &dec);
    }
    if (rc != COBOL_SERDE_OK) {
      return rc;
    }
    rc = cobol_serde_decimal_to_str(&dec, dstr, 47u, &dlen);
    dstr[dlen] = '\0';
    rc = cobol_serde_keep_err(rc, csrd_ensure_alloc_hooks());
    crc = cdd_json_parse_string(dstr, out_jval);
    if (crc == CDD_C_SUCCESS && !(*out_jval)->raw_num_str) {
      rc = csrd_strndup(dstr, (size_t)dlen, &(*out_jval)->raw_num_str);
      if (rc != COBOL_SERDE_OK) {
        cdd_c_error_t frc = cdd_json_value_free(*out_jval);
        *out_jval = NULL;
        return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(frc));
      }
    }
    return cobol_serde_keep_err(cobol_serde_error_from_cdd(crc), rc);
  }

  return COBOL_SERDE_ERR_INVALID_ARG;
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_wire_scalar_from_jval(
    const JSON_Value *jval, cobol_serde_scalar_kind_t kind,
    cobol_serde_u32_t digits, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, cobol_serde_i32_t sign_mode,
    const cobol_serde_wire_opts_t *wire_opts, cobol_serde_u8_t *out_bytes,
    cobol_serde_u32_t byte_cap) {
  cobol_serde_wire_opts_t wdef;
  const cobol_serde_wire_opts_t *wo = wire_opts ? wire_opts : &wdef;
  cobol_serde_round_mode_t rmode;
  cobol_serde_error_t rc = cobol_serde_wire_opts_default(&wdef);

  if (jval->type == JSONNull) {
    return COBOL_SERDE_ERR_NULL_VALUE;
  }
  rmode = (cobol_serde_round_mode_t)wo->round_mode;

  if (kind == COBOL_SERDE_SCALAR_STR || kind == COBOL_SERDE_SCALAR_NATIONAL ||
      kind == COBOL_SERDE_SCALAR_UTF8) {
    cobol_serde_codepage_t cp = (cobol_serde_codepage_t)wo->codepage;
    cobol_serde_u32_t wlen = 0u;
    if (jval->type != JSONString) {
      return COBOL_SERDE_ERR_TYPE_MISMATCH;
    }
    if (kind == COBOL_SERDE_SCALAR_UTF8) {
      cp = COBOL_SERDE_CP_UTF8;
    } else if (kind == COBOL_SERDE_SCALAR_NATIONAL &&
               cp != COBOL_SERDE_CP_UTF16BE && cp != COBOL_SERDE_CP_UTF16LE) {
      cp = wo->big_endian ? COBOL_SERDE_CP_UTF16BE : COBOL_SERDE_CP_UTF16LE;
    }
    return cobol_serde_transcode_from_utf8(
        jval->string_val, (cobol_serde_u32_t)jval->string_len, cp,
        (char *)out_bytes, byte_cap, &wlen);
  }

  if (kind == COBOL_SERDE_SCALAR_BLOB) {
    size_t slen;
    size_t i;
    if (jval->type != JSONString) {
      return COBOL_SERDE_ERR_TYPE_MISMATCH;
    }
    slen = jval->string_len;
    if ((slen & 1u) != 0u) {
      return COBOL_SERDE_ERR_PARSE;
    }
    if (slen / 2u > (size_t)byte_cap) {
      return COBOL_SERDE_ERR_TRUNCATION;
    }
    memset(out_bytes, 0, (size_t)byte_cap);
    for (i = 0u; i < slen / 2u; i++) {
      char hi = jval->string_val[i * 2u];
      char lo = jval->string_val[i * 2u + 1u];
      unsigned int hv;
      unsigned int lv;
      if (hi >= '0' && hi <= '9') {
        hv = (unsigned int)(hi - '0');
      } else if (hi >= 'a' && hi <= 'f') {
        hv = (unsigned int)(hi - 'a' + 10);
      } else if (hi >= 'A' && hi <= 'F') {
        hv = (unsigned int)(hi - 'A' + 10);
      } else {
        return COBOL_SERDE_ERR_PARSE;
      }
      if (lo >= '0' && lo <= '9') {
        lv = (unsigned int)(lo - '0');
      } else if (lo >= 'a' && lo <= 'f') {
        lv = (unsigned int)(lo - 'a' + 10);
      } else if (lo >= 'A' && lo <= 'F') {
        lv = (unsigned int)(lo - 'A' + 10);
      } else {
        return COBOL_SERDE_ERR_PARSE;
      }
      out_bytes[i] = (cobol_serde_u8_t)((hv << 4) | lv);
    }
    return COBOL_SERDE_OK;
  }

  if (kind == COBOL_SERDE_SCALAR_BOOL) {
    int b = 0;
    if (jval->type == JSONBoolean) {
      b = jval->boolean_val ? 1 : 0;
    } else if (jval->type == JSONString) {
      b = (strcmp(jval->string_val, "true") == 0 ||
           strcmp(jval->string_val, "1") == 0 ||
           strcmp(jval->string_val, "Y") == 0)
              ? 1
              : 0;
    } else {
      return COBOL_SERDE_ERR_TYPE_MISMATCH;
    }
    if (byte_cap == 0u) {
      return COBOL_SERDE_ERR_BUFFER_TOO_SMALL;
    }
    memset(out_bytes, 0, (size_t)byte_cap);
    out_bytes[0] = (cobol_serde_u8_t)(b ? 1u : 0u);
    return COBOL_SERDE_OK;
  }

  if (kind == COBOL_SERDE_SCALAR_F64) {
    double dv = 0.0;
    if (jval->type == JSONNumber) {
      dv = jval->number_val;
    } else if (jval->type == JSONString) {
      char *endp = NULL;
      dv = strtod(jval->string_val, &endp);
      if (endp == jval->string_val) {
        return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
      }
    } else {
      return COBOL_SERDE_ERR_TYPE_MISMATCH;
    }
    if (byte_cap == 4u) {
      float fv = (float)dv;
      memcpy(out_bytes, &fv, 4u);
      return COBOL_SERDE_OK;
    }
    if (byte_cap == 8u) {
      memcpy(out_bytes, &dv, 8u);
      return COBOL_SERDE_OK;
    }
    return COBOL_SERDE_ERR_INVALID_ARG;
  }

  /* Numeric integer / fixed-decimal kinds (I32, I64, COMP, COMP3, ZONED) */
  {
    cobol_serde_decimal_t dec;
    if (jval->type == JSONNumber) {
      if (jval->raw_num_str) {
        rc = cobol_serde_decimal_from_str(
            jval->raw_num_str, (cobol_serde_u32_t)strlen(jval->raw_num_str),
            &dec);
      } else if (jval->num_kind == 1) {
        rc = cobol_serde_decimal_from_i64((cobol_serde_i64_t)jval->int64_val,
                                          0u, &dec);
      } else {
        char fbuf[64];
        sprintf(fbuf, "%.15g", jval->number_val);
        rc = cobol_serde_decimal_from_str(fbuf, (cobol_serde_u32_t)strlen(fbuf),
                                          &dec);
      }
    } else if (jval->type == JSONString) {
      rc = cobol_serde_decimal_from_str(
          jval->string_val, (cobol_serde_u32_t)jval->string_len, &dec);
    } else {
      return COBOL_SERDE_ERR_TYPE_MISMATCH;
    }
    if (rc != COBOL_SERDE_OK) {
      return rc;
    }

    if (kind == COBOL_SERDE_SCALAR_COMP3) {
      cobol_serde_u32_t written = 0u;
      cobol_serde_u32_t dig = (digits > 0u) ? digits : (byte_cap * 2u - 1u);
      return cobol_serde_comp3_pack(&dec, dig, scale, is_signed, rmode,
                                    out_bytes, byte_cap, &written);
    }
    if (kind == COBOL_SERDE_SCALAR_ZONED) {
      cobol_serde_u32_t written = 0u;
      cobol_serde_u32_t dig = (digits > 0u) ? digits : byte_cap;
      return cobol_serde_zoned_pack(&dec, dig, scale, is_signed, sign_mode,
                                    (cobol_serde_codepage_t)wo->codepage, rmode,
                                    out_bytes, byte_cap, &written);
    }
    if (kind == COBOL_SERDE_SCALAR_I32 || kind == COBOL_SERDE_SCALAR_I64 ||
        kind == COBOL_SERDE_SCALAR_COMP) {
      cobol_serde_decimal_t rescaled;
      cobol_serde_i64_t iv = 0;
      int be = (kind == COBOL_SERDE_SCALAR_COMP) ? 1 : (wo->big_endian ? 1 : 0);
      rc = cobol_serde_decimal_rescale(&dec, scale, rmode, &rescaled);
      if (rc == COBOL_SERDE_OK) {
        rescaled.scale = 0u;
        rc = cobol_serde_decimal_to_i64(&rescaled, rmode, &iv);
      }
      if (rc != COBOL_SERDE_OK) {
        return rc;
      }
      return cobol_serde_comp_pack_i64(iv, byte_cap, is_signed, be, out_bytes);
    }
  }
  return COBOL_SERDE_ERR_INVALID_ARG;
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_match_cond88(
    const csrd_cond88_range_t *conds, size_t n_conds,
    cobol_serde_scalar_kind_t kind, const cobol_serde_u8_t *bytes,
    cobol_serde_u32_t byte_len, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, cobol_serde_i32_t sign_mode,
    const cobol_serde_wire_opts_t *wire_opts, size_t *out_matched_idx) {
  JSON_Value *jv = NULL;
  cobol_serde_error_t rc = csrd_wire_scalar_to_jval(
      kind, bytes, byte_len, 0u, scale, is_signed, sign_mode, wire_opts, &jv);
  size_t i;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  for (i = 0u; i < n_conds; i++) {
    const csrd_cond88_range_t *c = &conds[i];
    if (c->is_numeric && jv->type == JSONNumber) {
      cobol_serde_decimal_t dv;
      cobol_serde_i32_t lo = 0;
      if (jv->raw_num_str) {
        rc = cobol_serde_decimal_from_str(
            jv->raw_num_str, (cobol_serde_u32_t)strlen(jv->raw_num_str), &dv);
      } else {
        char fbuf[64];
        sprintf(fbuf, "%.15g", jv->number_val);
        rc = cobol_serde_decimal_from_str(fbuf, (cobol_serde_u32_t)strlen(fbuf),
                                          &dv);
      }
      rc = cobol_serde_keep_err(rc,
                                cobol_serde_decimal_cmp(&dv, &c->low_dec, &lo));
      if (c->high_lit) {
        cobol_serde_i32_t hi = 0;
        rc = cobol_serde_keep_err(
            rc, cobol_serde_decimal_cmp(&dv, &c->high_dec, &hi));
        if (lo >= 0 && hi <= 0) {
          cdd_c_error_t frc = cdd_json_value_free(jv);
          if (out_matched_idx) {
            *out_matched_idx = i;
          }
          return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(frc));
        }
      } else if (lo == 0) {
        cdd_c_error_t frc = cdd_json_value_free(jv);
        if (out_matched_idx) {
          *out_matched_idx = i;
        }
        return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(frc));
      }
    } else if (jv->type == JSONString) {
      const char *sv = jv->string_val;
      if (c->high_lit) {
        if (strcmp(sv, c->low_lit) >= 0 && strcmp(sv, c->high_lit) <= 0) {
          cdd_c_error_t frc = cdd_json_value_free(jv);
          if (out_matched_idx) {
            *out_matched_idx = i;
          }
          return cobol_serde_error_from_cdd(frc);
        }
      } else if (strcmp(sv, c->low_lit) == 0) {
        cdd_c_error_t frc = cdd_json_value_free(jv);
        if (out_matched_idx) {
          *out_matched_idx = i;
        }
        return cobol_serde_error_from_cdd(frc);
      }
    }
  }
  {
    cdd_c_error_t frc = cdd_json_value_free(jv);
    return cobol_serde_keep_err(COBOL_SERDE_ERR_ENUM_UNKNOWN,
                                cobol_serde_error_from_cdd(frc));
  }
}

/* ========================================================================= *
 * COBOL Copybook / TYPEDEF / CLASS-ID / DCLGEN Lexer & Parser               *
 * ========================================================================= */

/**
 * @brief Strips comments & Fixed-80 sequence margins into clean source text.
 *
 * @param[in] src Raw Copybook bytes.
 * @param[in] len Byte length of `src`.
 * @param[in] fmt Format hint (`AUTO`, `FIXED`, `FREE`).
 * @param[out] out_clean Receives newly allocated preprocessed source text.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_MEMORY`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_cpy_preprocess(const char *src, size_t len, cobol_serde_cpy_format_t fmt,
                    char **out_clean) {
  char *buf = NULL;
  size_t w = 0u;
  size_t pos = 0u;
  int use_fixed = (fmt == COBOL_SERDE_CPY_FIXED) ? 1 : 0;
  cobol_serde_error_t rc;

  if (fmt == COBOL_SERDE_CPY_AUTO) {
    size_t k = 0u;
    while (k < len && (src[k] == '\r' || src[k] == '\n')) {
      k++;
    }
    if (k + 7u <= len &&
        (src[k + 6u] == '*' || (memcmp(src + k, "      ", 6u) == 0 &&
                                (src[k + 6u] == ' ' || src[k + 6u] == '-')))) {
      use_fixed = 1;
    }
  }
  rc = csrd_malloc(len + 4u, (void **)&buf);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }

  while (pos < len) {
    size_t eol = pos;
    size_t lstart = pos;
    size_t lend;
    while (eol < len && src[eol] != '\n') {
      eol++;
    }
    lend = (eol > pos && src[eol - 1u] == '\r') ? (eol - 1u) : eol;
    pos = (eol < len) ? (eol + 1u) : eol;

    if (use_fixed) {
      if (lend - lstart < 7u) {
        continue;
      }
      {
        char ind = src[lstart + 6u];
        size_t stop = (lend - lstart > 72u) ? (lstart + 72u) : lend;
        if (ind == '*' || ind == '/' || ind == 'D' || ind == 'd') {
          continue;
        }
        lstart += 7u;
        lend = stop;
      }
    }
    {
      size_t k = lstart;
      int in_q = 0;
      char qc = '\0';
      while (k < lend && (src[k] == ' ' || src[k] == '\t')) {
        k++;
      }
      if (k + 1u < lend && src[k] == '>' && src[k + 1u] == '>') {
        continue;
      }
      for (; k < lend; k++) {
        char ch = src[k];
        if (in_q) {
          if (ch == qc) {
            in_q = 0;
          }
          buf[w++] = ch;
        } else {
          if (ch == '\'' || ch == '"') {
            in_q = 1;
            qc = ch;
            buf[w++] = ch;
          } else if (ch == '*' && k + 1u < lend && src[k + 1u] == '>') {
            break;
          } else {
            buf[w++] = ch;
          }
        }
      }
      if (pos < len) {
        buf[w++] = ' ';
      }
    }
  }
  buf[w] = '\0';
  *out_clean = buf;
  return COBOL_SERDE_OK;
}

/**
 * @brief Reads next COBOL token or period from `txt[*pos]`.
 *
 * @param[in] txt Preprocessed Copybook text.
 * @param[in,out] pos Cursor index.
 * @param[out] tok Destination token buffer (`>= 256` bytes).
 * @param[out] is_quoted Set to `1` if token was a quoted string literal.
 * @return Always `COBOL_SERDE_OK`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_next_tok(const char *txt, size_t *pos, char tok[256], int *is_quoted) {
  size_t p = *pos;
  size_t n = 0u;
  *is_quoted = 0;
  tok[0] = '\0';
  while (txt[p] != '\0' &&
         (txt[p] == ' ' || txt[p] == '\t' || txt[p] == ',' || txt[p] == ';')) {
    p++;
  }
  if (txt[p] == '\0') {
    *pos = p;
    return COBOL_SERDE_OK;
  }
  if (txt[p] == '.') {
    tok[0] = '.';
    tok[1] = '\0';
    *pos = p + 1u;
    return COBOL_SERDE_OK;
  }
  if (txt[p] == '\'' || txt[p] == '"') {
    char q = txt[p++];
    *is_quoted = 1;
    while (txt[p] != '\0') {
      if (txt[p] == q) {
        if (txt[p + 1u] == q) {
          if (n < 254u) {
            tok[n++] = q;
          }
          p += 2u;
          continue;
        }
        p++;
        break;
      }
      if (n < 254u) {
        tok[n++] = txt[p];
      }
      p++;
    }
    tok[n] = '\0';
    *pos = p;
    return COBOL_SERDE_OK;
  }
  while (txt[p] != '\0' && txt[p] != ' ' && txt[p] != '\t' && txt[p] != ',' &&
         txt[p] != ';') {
    if (txt[p] == '.' &&
        (txt[p + 1u] == '\0' || txt[p + 1u] == ' ' || txt[p + 1u] == '\t')) {
      break;
    }
    if (n < 254u) {
      tok[n++] = txt[p];
    }
    p++;
  }
  tok[n] = '\0';
  *pos = p;
  return COBOL_SERDE_OK;
}

/**
 * @brief Uppercases a C string in place.
 *
 * @param[in,out] s Mutable ASCII string.
 * @return Always `COBOL_SERDE_OK`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_upcase_ip(char *s) {
  size_t i;
  for (i = 0u; s[i] != '\0'; i++) {
    if (s[i] >= 'a' && s[i] <= 'z') {
      s[i] = (char)(s[i] - ('a' - 'A'));
    }
  }
  return COBOL_SERDE_OK;
}

/**
 * @brief Parses a COBOL `PIC` string (e.g. `S9(7)V99`, `X(16)`, `N(8)`,
 * `U(12)`).
 *
 * @param[in] pic Uppercase `PIC` clause string.
 * @param[out] out_kind Inferred base scalar kind.
 * @param[out] out_chars Character/byte count for alpha/national/utf8.
 * @param[out] out_digits Total numeric digits.
 * @param[out] out_scale Fractional digits after `V`.
 * @param[out] out_signed `1` if `S` present.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_TYPE_DEF_SYNTAX`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_parse_pic(const char *pic, cobol_serde_scalar_kind_t *out_kind,
               cobol_serde_u32_t *out_chars, cobol_serde_u8_t *out_digits,
               cobol_serde_u8_t *out_scale, cobol_serde_i32_t *out_signed) {
  size_t i = 0u;
  int seen_v = 0;
  char base = '\0';
  cobol_serde_u32_t count_all = 0u;
  cobol_serde_u32_t count_frac = 0u;
  *out_signed = 0;
  *out_chars = 0u;
  *out_digits = 0u;
  *out_scale = 0u;

  if (pic[i] == 'S') {
    *out_signed = 1;
    i++;
  }
  while (pic[i] != '\0') {
    char c = pic[i++];
    cobol_serde_u32_t rep = 1u;
    if (c == 'V') {
      seen_v = 1;
      continue;
    }
    if (pic[i] == '(') {
      char *endp = NULL;
      unsigned long rv = strtoul(pic + i + 1u, &endp, 10);
      if (*endp != ')' || rv == 0ul) {
        return COBOL_SERDE_ERR_TYPE_DEF_SYNTAX;
      }
      rep = (cobol_serde_u32_t)rv;
      i = (size_t)(endp - pic) + 1u;
    }
    if (c == 'X' || c == 'A' || c == 'N' || c == 'U' || c == 'G') {
      base = (c == 'G') ? 'N' : c;
      count_all += rep;
    } else if (c == '9' || c == 'Z' || c == '+') {
      if (base == '\0') {
        base = '9';
      }
      count_all += rep;
      if (seen_v) {
        count_frac += rep;
      }
    } else {
      return COBOL_SERDE_ERR_TYPE_DEF_SYNTAX;
    }
  }
  if (count_all == 0u) {
    return COBOL_SERDE_ERR_TYPE_DEF_SYNTAX;
  }
  if (base == 'N') {
    *out_kind = COBOL_SERDE_SCALAR_NATIONAL;
    *out_chars = count_all * 2u;
  } else if (base == 'U') {
    *out_kind = COBOL_SERDE_SCALAR_UTF8;
    *out_chars = count_all;
  } else if (base == 'X' || base == 'A') {
    *out_kind = COBOL_SERDE_SCALAR_STR;
    *out_chars = count_all;
  } else {
    if (count_all > 38u) {
      return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
    }
    *out_kind = COBOL_SERDE_SCALAR_ZONED;
    *out_digits = (cobol_serde_u8_t)count_all;
    *out_scale = (cobol_serde_u8_t)count_frac;
    *out_chars = count_all;
  }
  return COBOL_SERDE_OK;
}

/**
 * @brief Group-stack entry tracking nested COBOL record hierarchy (`01..49`).
 */
typedef struct csrd_grp_frame {
  /** @brief COBOL level number (`1..49`). */
  int level;
  /** @brief Starting byte offset of this group. */
  cobol_serde_u32_t start_off;
  /** @brief Starting index in `fields` array. */
  size_t first_field;
  /** @brief Group `OCCURS` multiplier (`1` if non-array). */
  cobol_serde_u32_t occurs;
  /** @brief Non-zero if inside a `REDEFINES` group. */
  int is_redefines;
  /** @brief Saved high-water offset before `REDEFINES`. */
  cobol_serde_u32_t saved_hwm;
} csrd_grp_frame_t;

/**
 * @brief Closes completed group frames whose level `>= next_level`.
 *
 * @param[in,out] stack Group stack array.
 * @param[in,out] sp Active stack pointer.
 * @param[in] next_level Incoming COBOL level (`0` at EOF).
 * @param[in,out] fields Elementary field array.
 * @param[in] n_fields Count of `fields`.
 * @param[in,out] cur_off Current wire record byte cursor.
 * @param[in,out] max_off High-water wire record byte size.
 * @return Always `COBOL_SERDE_OK`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_close_groups(csrd_grp_frame_t *stack, size_t *sp, int next_level,
                  csrd_rec_field_t *fields, size_t n_fields,
                  cobol_serde_u32_t *cur_off, cobol_serde_u32_t *max_off) {
  while (*sp > 0u && stack[*sp - 1u].level >= next_level) {
    csrd_grp_frame_t g = stack[--(*sp)];
    cobol_serde_u32_t g_body = *cur_off - g.start_off;
    if (g.occurs > 1u && g_body > 0u) {
      size_t k;
      for (k = g.first_field; k < n_fields; k++) {
        if (fields[k].occurs_count == 1u) {
          fields[k].occurs_count = g.occurs;
          fields[k].occurs_stride = g_body;
        }
      }
      *cur_off = g.start_off + g_body * g.occurs;
    }
    if (*cur_off > *max_off) {
      *max_off = *cur_off;
    }
    if (g.is_redefines && g.saved_hwm > *cur_off) {
      *cur_off = g.saved_hwm;
    }
  }
  return COBOL_SERDE_OK;
}

/**
 * @brief Builds `c_cdd` `cdd_type_info` reflection tables on `th`.
 *
 * @param[in,out] th Parsed Copybook type handle.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_MEMORY`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_type_sync_cdd(cobol_serde_type_t *th) {
  size_t active_n = 0u;
  size_t i;
  size_t w = 0u;
  cobol_serde_error_t rc;

  for (i = 0u; i < th->n_fields; i++) {
    if (!th->fields[i].is_redefines) {
      active_n++;
    }
  }
  if (active_n > 0u) {
    rc = csrd_calloc(active_n, sizeof(struct cdd_field_info),
                     (void **)&th->cdd_fields);
    if (rc != COBOL_SERDE_OK) {
      return rc;
    }
    rc = csrd_calloc(active_n, sizeof(char *), (void **)&th->cdd_formats);
    if (rc != COBOL_SERDE_OK) {
      return rc;
    }
  }
  for (i = 0u; i < th->n_fields; i++) {
    const csrd_rec_field_t *f = &th->fields[i];
    struct cdd_field_info *cf;
    enum CddFieldTypeKind lk = CDD_FIELD_KIND_STRING;
    if (f->is_redefines) {
      continue;
    }
    cf = &th->cdd_fields[w];
    if (f->kind == COBOL_SERDE_SCALAR_BOOL) {
      lk = CDD_FIELD_KIND_BOOLEAN;
    } else if (f->kind == COBOL_SERDE_SCALAR_I32 ||
               f->kind == COBOL_SERDE_SCALAR_I64 ||
               (f->kind == COBOL_SERDE_SCALAR_COMP && f->scale == 0u) ||
               ((f->kind == COBOL_SERDE_SCALAR_COMP3 ||
                 f->kind == COBOL_SERDE_SCALAR_ZONED) &&
                f->scale == 0u && f->digits <= 18u)) {
      lk = CDD_FIELD_KIND_INTEGER;
    } else if (f->kind == COBOL_SERDE_SCALAR_F64 ||
               f->kind == COBOL_SERDE_SCALAR_COMP3 ||
               f->kind == COBOL_SERDE_SCALAR_ZONED ||
               f->kind == COBOL_SERDE_SCALAR_COMP) {
      lk = CDD_FIELD_KIND_NUMBER;
    }
    cf->name = f->cobol_name;
    cf->wire_name = f->wire_name;
    cf->de_wire_name = f->wire_name;
    cf->offset = (size_t)f->byte_offset;
    cf->size = (size_t)f->elem_byte_size;
    cf->required = f->is_pk ? 1 : 0;
    if (f->occurs_count > 1u) {
      cf->kind = CDD_FIELD_KIND_ARRAY;
      cf->elem_kind = lk;
      cf->elem_size = (size_t)f->elem_byte_size;
      cf->fixed_array_len = (size_t)f->occurs_count;
    } else {
      cf->kind = lk;
    }
    if (lk == CDD_FIELD_KIND_STRING && (f->kind == COBOL_SERDE_SCALAR_STR ||
                                        f->kind == COBOL_SERDE_SCALAR_UTF8)) {
      cf->has_max_len = 1;
      cf->max_len = (size_t)(f->is_varchar49 ? (f->elem_byte_size - 2u)
                                             : f->elem_byte_size);
    }
    w++;
  }
  th->cdd_ti.name = th->name;
  th->cdd_ti.size = (size_t)th->record_byte_size;
  th->cdd_ti.fields = th->cdd_fields;
  th->cdd_ti.n_fields = active_n;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_type_parse_cpy(const char *cpy_src, cobol_serde_u32_t src_len,
                           cobol_serde_cpy_format_t fmt,
                           const cobol_serde_wire_opts_t *wire_opts,
                           cobol_serde_type_t **out_type) {
  char *clean = NULL;
  cobol_serde_type_t *th = NULL;
  csrd_grp_frame_t gstack[32];
  size_t gsp = 0u;
  size_t cap_fields = 0u;
  size_t pos = 0u;
  cobol_serde_u32_t cur_off = 0u;
  cobol_serde_u32_t max_off = 0u;
  int seen_root = 0;
  cobol_serde_error_t rc;

  if (!out_type || !cpy_src) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_type = NULL;
  if (src_len == 0u) {
    return COBOL_SERDE_ERR_TYPE_DEF_SYNTAX;
  }

  rc = csrd_cpy_preprocess(cpy_src, (size_t)src_len, fmt, &clean);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_calloc(1u, sizeof(*th), (void **)&th);
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, csrd_free(clean));
  }
  th->magic = COBOL_SERDE_MAGIC_TYPE;
  rc = csrd_next_generation(&th->generation);
  th->occurs_max = 1u;
  if (wire_opts) {
    th->default_wire = *wire_opts;
  } else {
    rc = cobol_serde_wire_opts_default(&th->default_wire);
  }

  while (rc == COBOL_SERDE_OK) {
    char tok[256];
    char utok[256];
    int q = 0;
    rc = csrd_next_tok(clean, &pos, tok, &q);
    if (tok[0] == '\0') {
      break;
    }
    strcpy(utok, tok);
    rc = csrd_upcase_ip(utok);

    /* Handle EXEC SQL DECLARE <table> TABLE (...) END-EXEC */
    if (strcmp(utok, "EXEC") == 0) {
      th->flags |= 1u;
      while (tok[0] != '\0') {
        rc = csrd_next_tok(clean, &pos, tok, &q);
        strcpy(utok, tok);
        rc = csrd_upcase_ip(utok);
        if (strcmp(utok, "DECLARE") == 0) {
          rc = csrd_next_tok(clean, &pos, tok, &q);
          if (!th->dclgen_table && tok[0] != '\0') {
            rc = csrd_strdup(tok, &th->dclgen_table);
          }
        } else if (strcmp(utok, "END-EXEC") == 0) {
          size_t save = pos;
          rc = csrd_next_tok(clean, &pos, tok, &q);
          if (strcmp(tok, ".") != 0) {
            pos = save;
          }
          break;
        }
      }
      continue;
    }

    /* Handle CLASS-ID. <ClassName>. */
    if (strcmp(utok, "CLASS-ID") == 0) {
      th->flags |= 4u;
      rc = csrd_next_tok(clean, &pos, tok, &q);
      if (strcmp(tok, ".") == 0) {
        rc = csrd_next_tok(clean, &pos, tok, &q);
      }
      if (!th->name && tok[0] != '\0' && strcmp(tok, ".") != 0) {
        rc = csrd_strdup(tok, &th->name);
      }
      while (tok[0] != '\0' && strcmp(tok, ".") != 0) {
        rc = csrd_next_tok(clean, &pos, tok, &q);
      }
      continue;
    }

    /* Skip division/section headers in full CLASS-ID / OBJECT blocks */
    if (strcmp(utok, "IDENTIFICATION") == 0 ||
        strcmp(utok, "ENVIRONMENT") == 0 || strcmp(utok, "DATA") == 0 ||
        strcmp(utok, "OBJECT") == 0 || strcmp(utok, "WORKING-STORAGE") == 0 ||
        strcmp(utok, "LOCAL-STORAGE") == 0 || strcmp(utok, "LINKAGE") == 0 ||
        strcmp(utok, "END") == 0 || strcmp(utok, "METHOD-ID") == 0 ||
        strcmp(utok, "PROCEDURE") == 0) {
      if (strcmp(utok, "PROCEDURE") == 0 || strcmp(utok, "METHOD-ID") == 0) {
        break;
      }
      while (tok[0] != '\0' && strcmp(tok, ".") != 0) {
        rc = csrd_next_tok(clean, &pos, tok, &q);
      }
      continue;
    }

    /* Parse level number */
    {
      char *endp = NULL;
      long lvl = strtol(utok, &endp, 10);
      if (*endp != '\0' ||
          !((lvl >= 1 && lvl <= 49) || lvl == 66 || lvl == 77 || lvl == 88)) {
        rc = COBOL_SERDE_ERR_TYPE_DEF_SYNTAX;
        break;
      }

      if (lvl == 66) {
        while (tok[0] != '\0' && strcmp(tok, ".") != 0) {
          rc = csrd_next_tok(clean, &pos, tok, &q);
        }
        continue;
      }

      if (lvl == 88) {
        char cname[256];
        char vtok[256];
        if (th->n_fields == 0u) {
          rc = COBOL_SERDE_ERR_TYPE_DEF_SYNTAX;
          break;
        }
        rc = csrd_next_tok(clean, &pos, cname, &q);
        if (cname[0] == '\0' || strcmp(cname, ".") == 0) {
          rc = COBOL_SERDE_ERR_TYPE_DEF_SYNTAX;
          break;
        }
        while (rc == COBOL_SERDE_OK) {
          rc = csrd_next_tok(clean, &pos, vtok, &q);
          if (vtok[0] == '\0' || strcmp(vtok, ".") == 0) {
            break;
          }
          strcpy(utok, vtok);
          rc = csrd_upcase_ip(utok);
          if (strcmp(utok, "VALUE") == 0 || strcmp(utok, "VALUES") == 0 ||
              strcmp(utok, "IS") == 0 || strcmp(utok, "ARE") == 0) {
            continue;
          }
          {
            char low_s[256];
            char high_s[256];
            int low_q = q;
            int has_thru = 0;
            size_t save_p;
            csrd_rec_field_t *pf = &th->fields[th->n_fields - 1u];
            csrd_cond88_range_t *grown = NULL;
            strcpy(low_s, vtok);
            high_s[0] = '\0';
            save_p = pos;
            rc = csrd_next_tok(clean, &pos, vtok, &q);
            strcpy(utok, vtok);
            rc = csrd_upcase_ip(utok);
            if (!q &&
                (strcmp(utok, "THRU") == 0 || strcmp(utok, "THROUGH") == 0)) {
              has_thru = 1;
              rc = csrd_next_tok(clean, &pos, high_s, &q);
            } else {
              pos = save_p;
            }
            rc = csrd_realloc(pf->conds,
                              (pf->n_conds + 1u) * sizeof(csrd_cond88_range_t),
                              (void **)&grown);
            if (rc != COBOL_SERDE_OK) {
              break;
            }
            pf->conds = grown;
            {
              csrd_cond88_range_t *cr = &pf->conds[pf->n_conds];
              memset(cr, 0, sizeof(*cr));
              rc = csrd_strdup(cname, &cr->cond_name);
              if (rc == COBOL_SERDE_OK) {
                rc = csrd_strdup(cname, &cr->wire_name);
              }
              if (rc == COBOL_SERDE_OK) {
                rc = csrd_strdup(low_s, &cr->low_lit);
              }
              if (rc == COBOL_SERDE_OK && has_thru) {
                rc = csrd_strdup(high_s, &cr->high_lit);
              }
              if (!low_q) {
                cobol_serde_error_t drc = cobol_serde_decimal_from_str(
                    low_s, (cobol_serde_u32_t)strlen(low_s), &cr->low_dec);
                if (drc == COBOL_SERDE_OK) {
                  cr->is_numeric = 1;
                  if (has_thru) {
                    rc = cobol_serde_keep_err(
                        rc, cobol_serde_decimal_from_str(
                                high_s, (cobol_serde_u32_t)strlen(high_s),
                                &cr->high_dec));
                  }
                }
              }
              pf->n_conds++;
            }
          }
        }
        continue;
      }

      /* Level 01..49 or 77 */
      {
        int eff_lvl = (lvl == 77) ? 1 : (int)lvl;
        char fname[256];
        char pic_str[256];
        char redef_target[256];
        char dep_name[256];
        int has_pic = 0;
        int is_filler = 0;
        int is_redef = 0;
        int usage_code =
            0; /* 0=disp,1=comp,2=comp5,3=comp3,4=f32,5=f64,6=nat,7=bool */
        int sign_mode = 0;
        int sign_lead = 0;
        int sign_sep = 0;
        int is_pk = 0;
        cobol_serde_u32_t occurs_n = 1u;

        if (eff_lvl == 1 && seen_root) {
          /* Stop at a second top-level 01 (e.g. DCLGEN indicator table) */
          while (tok[0] != '\0') {
            rc = csrd_next_tok(clean, &pos, tok, &q);
          }
          break;
        }
        rc = csrd_close_groups(gstack, &gsp, eff_lvl, th->fields, th->n_fields,
                               &cur_off, &max_off);

        fname[0] = '\0';
        pic_str[0] = '\0';
        redef_target[0] = '\0';
        dep_name[0] = '\0';

        rc = csrd_next_tok(clean, &pos, fname, &q);
        if (fname[0] == '\0' || strcmp(fname, ".") == 0) {
          rc = COBOL_SERDE_ERR_TYPE_DEF_SYNTAX;
          break;
        }
        strcpy(utok, fname);
        rc = csrd_upcase_ip(utok);
        if (strcmp(utok, "FILLER") == 0) {
          is_filler = 1;
        } else if (strcmp(utok, "PIC") == 0 || strcmp(utok, "PICTURE") == 0) {
          is_filler = 1;
          has_pic = 1;
          rc = csrd_next_tok(clean, &pos, pic_str, &q);
          strcpy(utok, pic_str);
          rc = csrd_upcase_ip(utok);
          if (strcmp(utok, "IS") == 0) {
            rc = csrd_next_tok(clean, &pos, pic_str, &q);
          }
        }

        for (;;) {
          rc = csrd_next_tok(clean, &pos, tok, &q);
          if (tok[0] == '\0' || strcmp(tok, ".") == 0) {
            break;
          }
          strcpy(utok, tok);
          rc = csrd_upcase_ip(utok);
          if (strcmp(utok, "TYPEDEF") == 0) {
            th->flags |= 2u;
          } else if (strcmp(utok, "REDEFINES") == 0) {
            is_redef = 1;
            rc = csrd_next_tok(clean, &pos, redef_target, &q);
          } else if (strcmp(utok, "PIC") == 0 || strcmp(utok, "PICTURE") == 0) {
            has_pic = 1;
            rc = csrd_next_tok(clean, &pos, pic_str, &q);
            strcpy(utok, pic_str);
            rc = csrd_upcase_ip(utok);
            if (strcmp(utok, "IS") == 0) {
              rc = csrd_next_tok(clean, &pos, pic_str, &q);
            }
          } else if (strcmp(utok, "COMP-3") == 0 ||
                     strcmp(utok, "COMPUTATIONAL-3") == 0 ||
                     strcmp(utok, "PACKED-DECIMAL") == 0) {
            usage_code = 3;
          } else if (strcmp(utok, "COMP-5") == 0 ||
                     strcmp(utok, "COMPUTATIONAL-5") == 0) {
            usage_code = 2;
          } else if (strcmp(utok, "BINARY-LONG") == 0) {
            usage_code = 2;
            has_pic = 1;
            strcpy(pic_str, "S9(9)");
          } else if (strcmp(utok, "BINARY-DOUBLE") == 0) {
            usage_code = 2;
            has_pic = 1;
            strcpy(pic_str, "S9(18)");
          } else if (strcmp(utok, "BINARY-SHORT") == 0) {
            usage_code = 2;
            has_pic = 1;
            strcpy(pic_str, "S9(4)");
          } else if (strcmp(utok, "BINARY-CHAR") == 0) {
            usage_code = 7;
            has_pic = 1;
            strcpy(pic_str, "9(1)");
          } else if (strcmp(utok, "COMP-1") == 0 ||
                     strcmp(utok, "FLOAT-SHORT") == 0) {
            usage_code = 4;
            has_pic = 1;
          } else if (strcmp(utok, "COMP-2") == 0 ||
                     strcmp(utok, "FLOAT-LONG") == 0) {
            usage_code = 5;
            has_pic = 1;
          } else if (strcmp(utok, "COMP") == 0 || strcmp(utok, "COMP-4") == 0 ||
                     strcmp(utok, "COMPUTATIONAL") == 0 ||
                     strcmp(utok, "BINARY") == 0) {
            usage_code = 1;
          } else if (strcmp(utok, "NATIONAL") == 0 ||
                     strcmp(utok, "DISPLAY-1") == 0) {
            usage_code = 6;
          } else if (strcmp(utok, "LEADING") == 0) {
            sign_lead = 1;
          } else if (strcmp(utok, "SEPARATE") == 0) {
            sign_sep = 1;
          } else if (strcmp(utok, "OCCURS") == 0) {
            rc = csrd_next_tok(clean, &pos, tok, &q);
            occurs_n = (cobol_serde_u32_t)strtoul(tok, NULL, 10);
            {
              size_t sp2 = pos;
              rc = csrd_next_tok(clean, &pos, tok, &q);
              strcpy(utok, tok);
              rc = csrd_upcase_ip(utok);
              if (strcmp(utok, "TO") == 0) {
                rc = csrd_next_tok(clean, &pos, tok, &q);
                occurs_n = (cobol_serde_u32_t)strtoul(tok, NULL, 10);
              } else {
                pos = sp2;
              }
            }
            if (occurs_n > th->occurs_max) {
              th->occurs_max = occurs_n;
            }
          } else if (strcmp(utok, "DEPENDING") == 0) {
            rc = csrd_next_tok(clean, &pos, tok, &q);
            strcpy(utok, tok);
            rc = csrd_upcase_ip(utok);
            if (strcmp(utok, "ON") == 0) {
              rc = csrd_next_tok(clean, &pos, dep_name, &q);
            } else {
              strcpy(dep_name, tok);
            }
          } else if (strcmp(utok, "PRIMARY") == 0) {
            is_pk = 1;
          } else if (strcmp(utok, "VALUE") == 0) {
            rc = csrd_next_tok(clean, &pos, tok, &q);
            strcpy(utok, tok);
            rc = csrd_upcase_ip(utok);
            if (!q && strcmp(utok, "IS") == 0) {
              rc = csrd_next_tok(clean, &pos, tok, &q);
            }
          }
        }

        if (eff_lvl == 1) {
          seen_root = 1;
          if (!th->name && !is_filler) {
            rc = csrd_strdup(fname, &th->name);
          }
        }
        sign_mode = sign_sep ? (sign_lead ? 3 : 2) : (sign_lead ? 1 : 0);

        /* Rewind offset on REDEFINES */
        {
          cobol_serde_u32_t saved_hwm = cur_off;
          if (is_redef && redef_target[0] != '\0') {
            size_t k;
            for (k = 0u; k < th->n_fields; k++) {
              if (strcmp(th->fields[k].cobol_name, redef_target) == 0) {
                cur_off = th->fields[k].byte_offset;
                break;
              }
            }
          }

          if (!has_pic) {
            if (gsp < 32u) {
              gstack[gsp].level = eff_lvl;
              gstack[gsp].start_off = cur_off;
              gstack[gsp].first_field = th->n_fields;
              gstack[gsp].occurs = occurs_n;
              gstack[gsp].is_redefines =
                  is_redef || (gsp > 0u && gstack[gsp - 1u].is_redefines);
              gstack[gsp].saved_hwm = saved_hwm;
              gsp++;
            }
            continue;
          }

          /* Elementary item */
          {
            cobol_serde_scalar_kind_t sk = COBOL_SERDE_SCALAR_STR;
            cobol_serde_u32_t bsz = 0u;
            cobol_serde_u8_t dig = 0u;
            cobol_serde_u8_t scl = 0u;
            cobol_serde_i32_t sgn = 0;

            if (usage_code == 4) {
              sk = COBOL_SERDE_SCALAR_F64;
              bsz = 4u;
            } else if (usage_code == 5) {
              sk = COBOL_SERDE_SCALAR_F64;
              bsz = 8u;
            } else {
              rc = csrd_upcase_ip(pic_str);
              rc = cobol_serde_keep_err(
                  rc, csrd_parse_pic(pic_str, &sk, &bsz, &dig, &scl, &sgn));
              if (rc != COBOL_SERDE_OK) {
                break;
              }
              if (usage_code == 6 && sk == COBOL_SERDE_SCALAR_STR) {
                sk = COBOL_SERDE_SCALAR_NATIONAL;
                bsz *= 2u;
              } else if (usage_code == 7) {
                sk = COBOL_SERDE_SCALAR_BOOL;
                bsz = 1u;
              } else if (usage_code == 3) {
                sk = COBOL_SERDE_SCALAR_COMP3;
                bsz = ((cobol_serde_u32_t)dig / 2u) + 1u;
              } else if (usage_code == 1 || usage_code == 2) {
                if (dig <= 4u) {
                  bsz = 2u;
                } else if (dig <= 9u) {
                  bsz = 4u;
                } else {
                  bsz = 8u;
                }
                sk = (usage_code == 1)
                         ? COBOL_SERDE_SCALAR_COMP
                         : ((bsz == 4u && scl == 0u) ? COBOL_SERDE_SCALAR_I32
                                                     : COBOL_SERDE_SCALAR_I64);
              } else if (sk == COBOL_SERDE_SCALAR_ZONED && sgn && sign_sep) {
                bsz += 1u;
              }
            }

            /* Collapse DCLGEN 49-level <GRP>-LEN + <GRP>-TEXT pair */
            if (eff_lvl == 49 && th->n_fields > 0u &&
                (sk == COBOL_SERDE_SCALAR_STR ||
                 sk == COBOL_SERDE_SCALAR_NATIONAL ||
                 sk == COBOL_SERDE_SCALAR_UTF8)) {
              csrd_rec_field_t *prev = &th->fields[th->n_fields - 1u];
              if (prev->elem_byte_size == 2u &&
                  (prev->kind == COBOL_SERDE_SCALAR_COMP ||
                   prev->kind == COBOL_SERDE_SCALAR_I64) &&
                  prev->byte_offset + 2u == cur_off) {
                size_t nl = strlen(prev->cobol_name);
                if (nl > 4u &&
                    (strcmp(prev->cobol_name + nl - 4u, "-LEN") == 0 ||
                     strcmp(prev->cobol_name + nl - 4u, "_LEN") == 0)) {
                  prev->cobol_name[nl - 4u] = '\0';
                  rc = csrd_free(prev->wire_name);
                  rc = cobol_serde_keep_err(rc, csrd_free(prev->sql_name));
                  {
                    char wtmp[128];
                    char stmp[128];
                    cobol_serde_u32_t wl = 0u;
                    cobol_serde_u32_t sl = 0u;
                    rc = cobol_serde_keep_err(
                        rc, cobol_serde_convert_case(
                                prev->cobol_name, (cobol_serde_u32_t)(nl - 4u),
                                (cobol_serde_case_style_t)
                                    th->default_wire.naming_case,
                                wtmp, 128u, &wl));
                    rc = cobol_serde_keep_err(
                        rc, cobol_serde_convert_case(
                                prev->cobol_name, (cobol_serde_u32_t)(nl - 4u),
                                COBOL_SERDE_CASE_SNAKE, stmp, 128u, &sl));
                    rc = cobol_serde_keep_err(
                        rc, csrd_strndup(wtmp, (size_t)wl, &prev->wire_name));
                    rc = cobol_serde_keep_err(
                        rc, csrd_strndup(stmp, (size_t)sl, &prev->sql_name));
                  }
                  prev->kind = sk;
                  prev->elem_byte_size = 2u + bsz;
                  prev->occurs_stride = 2u + bsz;
                  prev->is_varchar49 = 1;
                  cur_off += bsz;
                  if (cur_off > max_off) {
                    max_off = cur_off;
                  }
                  continue;
                }
              }
            }

            if (!is_filler) {
              if (th->n_fields == cap_fields) {
                size_t ncap = (cap_fields == 0u) ? 8u : (cap_fields * 2u);
                csrd_rec_field_t *grown = NULL;
                rc = csrd_realloc(th->fields, ncap * sizeof(*grown),
                                  (void **)&grown);
                if (rc != COBOL_SERDE_OK) {
                  break;
                }
                memset(grown + cap_fields, 0,
                       (ncap - cap_fields) * sizeof(*grown));
                th->fields = grown;
                cap_fields = ncap;
              }
              {
                csrd_rec_field_t *fld = &th->fields[th->n_fields];
                char wtmp[128];
                char stmp[128];
                cobol_serde_u32_t wl = 0u;
                cobol_serde_u32_t sl = 0u;
                memset(fld, 0, sizeof(*fld));
                rc = csrd_strdup(fname, &fld->cobol_name);
                rc = cobol_serde_keep_err(
                    rc,
                    cobol_serde_convert_case(
                        fname, (cobol_serde_u32_t)strlen(fname),
                        (cobol_serde_case_style_t)th->default_wire.naming_case,
                        wtmp, 128u, &wl));
                rc = cobol_serde_keep_err(
                    rc, cobol_serde_convert_case(
                            fname, (cobol_serde_u32_t)strlen(fname),
                            COBOL_SERDE_CASE_SNAKE, stmp, 128u, &sl));
                if (rc == COBOL_SERDE_OK) {
                  rc = csrd_strndup(wtmp, (size_t)wl, &fld->wire_name);
                }
                if (rc == COBOL_SERDE_OK) {
                  rc = csrd_strndup(stmp, (size_t)sl, &fld->sql_name);
                }
                fld->byte_offset = cur_off;
                fld->elem_byte_size = bsz;
                fld->occurs_stride = bsz;
                fld->occurs_count = occurs_n;
                fld->depending_on_idx = -1;
                if (dep_name[0] != '\0') {
                  size_t dk;
                  for (dk = 0u; dk < th->n_fields; dk++) {
                    if (strcmp(th->fields[dk].cobol_name, dep_name) == 0) {
                      fld->depending_on_idx = (cobol_serde_i32_t)dk;
                      break;
                    }
                  }
                }
                fld->kind = sk;
                fld->digits = dig;
                fld->scale = scl;
                fld->is_signed = sgn;
                fld->sign_mode = sign_mode;
                fld->is_redefines =
                    is_redef || (gsp > 0u && gstack[gsp - 1u].is_redefines);
                fld->is_pk = is_pk || (th->n_fields == 0u ? 1 : 0);
                th->n_fields++;
              }
            }
            cur_off += bsz * occurs_n;
            if (cur_off > max_off) {
              max_off = cur_off;
            }
            if (is_redef && saved_hwm > cur_off) {
              cur_off = saved_hwm;
            }
          }
        }
      }
    }
  }

  if (rc == COBOL_SERDE_OK) {
    rc = csrd_close_groups(gstack, &gsp, 0, th->fields, th->n_fields, &cur_off,
                           &max_off);
  }
  th->record_byte_size = max_off;
  if (rc == COBOL_SERDE_OK &&
      (th->record_byte_size == 0u || th->n_fields == 0u)) {
    rc = COBOL_SERDE_ERR_TYPE_DEF_SYNTAX;
  }
  if (rc == COBOL_SERDE_OK && !th->name) {
    rc = csrd_strdup("COBOL-RECORD", &th->name);
  }
  if (rc == COBOL_SERDE_OK) {
    rc = csrd_type_sync_cdd(th);
  }
  rc = cobol_serde_keep_err(rc, csrd_free(clean));
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, cobol_serde_type_free(th));
  }
  *out_type = th;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_type_parse_file(const char *path_buf, cobol_serde_u32_t path_len,
                            cobol_serde_cpy_format_t fmt,
                            const cobol_serde_wire_opts_t *wire_opts,
                            cobol_serde_type_t **out_type) {
  char *cpath = NULL;
  FILE *fp = NULL;
  char *fbuf = NULL;
  size_t total = 0u;
  size_t cap = 256u;
  cobol_serde_error_t rc;

  if (!out_type || !path_buf || path_len == 0u) {
    return (!out_type || !path_buf) ? COBOL_SERDE_ERR_NULL_POINTER
                                    : COBOL_SERDE_ERR_INVALID_ARG;
  }
  *out_type = NULL;
  rc = cobol_serde_picx_to_cstr(path_buf, path_len, 1, &cpath);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  fp = fopen(cpath, "rb");
  rc = csrd_free(cpath);
  if (!fp) {
    return cobol_serde_keep_err(COBOL_SERDE_ERR_IO, rc);
  }
  rc = csrd_malloc(cap, (void **)&fbuf);
  while (rc == COBOL_SERDE_OK) {
    size_t got = fread(fbuf + total, 1u, cap - total, fp);
    total += got;
    if (got == 0u) {
      if (ferror(fp)) {
        rc = COBOL_SERDE_ERR_IO;
      }
      break;
    }
    if (total == cap) {
      char *grown = NULL;
      cap *= 2u;
      rc = csrd_realloc(fbuf, cap, (void **)&grown);
      if (rc == COBOL_SERDE_OK) {
        fbuf = grown;
      }
    }
  }
  fclose(fp);
  if (rc == COBOL_SERDE_OK) {
    rc = cobol_serde_type_parse_cpy(fbuf, (cobol_serde_u32_t)total, fmt,
                                    wire_opts, out_type);
  }
  return cobol_serde_keep_err(rc, csrd_free(fbuf));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_type_info(const cobol_serde_type_t *type_hdl,
                      cobol_serde_type_info_t *out_info) {
  cobol_serde_error_t rc = csrd_type_check(type_hdl);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_info) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  out_info->record_byte_size = type_hdl->record_byte_size;
  out_info->field_count = (cobol_serde_u32_t)type_hdl->cdd_ti.n_fields;
  out_info->occurs_max = type_hdl->occurs_max;
  out_info->flags = type_hdl->flags;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_type_free(cobol_serde_type_t *type_hdl) {
  size_t i;
  size_t j;
  cobol_serde_error_t rc = csrd_type_check(type_hdl);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (type_hdl->slot != 0u) {
    rc = csrd_legacy_vacate_slot(COBOL_SERDE_HDL_TYPE, type_hdl->slot);
  }
  for (i = 0u; i < type_hdl->n_fields; i++) {
    csrd_rec_field_t *f = &type_hdl->fields[i];
    rc = cobol_serde_keep_err(rc, csrd_free(f->cobol_name));
    rc = cobol_serde_keep_err(rc, csrd_free(f->wire_name));
    rc = cobol_serde_keep_err(rc, csrd_free(f->sql_name));
    for (j = 0u; j < f->n_conds; j++) {
      rc = cobol_serde_keep_err(rc, csrd_free(f->conds[j].cond_name));
      rc = cobol_serde_keep_err(rc, csrd_free(f->conds[j].wire_name));
      rc = cobol_serde_keep_err(rc, csrd_free(f->conds[j].low_lit));
      rc = cobol_serde_keep_err(rc, csrd_free(f->conds[j].high_lit));
    }
    rc = cobol_serde_keep_err(rc, csrd_free(f->conds));
  }
  rc = cobol_serde_keep_err(rc, csrd_free(type_hdl->fields));
  rc = cobol_serde_keep_err(rc, csrd_free(type_hdl->cdd_fields));
  rc = cobol_serde_keep_err(rc, csrd_free(type_hdl->cdd_formats));
  rc = cobol_serde_keep_err(rc, csrd_free(type_hdl->dclgen_table));
  rc = cobol_serde_keep_err(rc, csrd_free(type_hdl->name));
  type_hdl->magic = CSRD_FREED_MAGIC;
  return cobol_serde_keep_err(rc, csrd_free(type_hdl));
}

/**
 * @brief Reads one wire field element (handling `49`-level VARCHAR length
 * prefix).
 *
 * @param[in] fld Field descriptor.
 * @param[in] base Pointer to element start inside wire record.
 * @param[in] wo Effective wire options.
 * @param[out] out_jval Receives newly allocated `JSON_Value *`.
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_rec_elem_to_jval(
    const csrd_rec_field_t *fld, const cobol_serde_u8_t *base,
    const cobol_serde_wire_opts_t *wo, JSON_Value **out_jval) {
  if (fld->is_varchar49) {
    cobol_serde_i64_t vlen = 0;
    cobol_serde_u32_t max_data = fld->elem_byte_size - 2u;
    cobol_serde_error_t rc =
        cobol_serde_comp_unpack_i64(base, 2u, 1, wo->big_endian, &vlen);
    if (vlen < 0) {
      vlen = 0;
    }
    if (fld->kind == COBOL_SERDE_SCALAR_NATIONAL) {
      vlen *= 2;
    }
    if ((cobol_serde_u32_t)vlen > max_data) {
      vlen = (cobol_serde_i64_t)max_data;
    }
    return cobol_serde_keep_err(
        rc,
        csrd_wire_scalar_to_jval(fld->kind, base + 2u, (cobol_serde_u32_t)vlen,
                                 0u, 0u, 0, 0, wo, out_jval));
  }
  return csrd_wire_scalar_to_jval(fld->kind, base, fld->elem_byte_size,
                                  fld->digits, fld->scale, fld->is_signed,
                                  fld->sign_mode, wo, out_jval);
}

/**
 * @brief Writes one `JSON_Value *` into a wire field element (handling
 * VARCHAR49).
 *
 * @param[in] fld Field descriptor.
 * @param[in] jval Source `JSON_Value *`.
 * @param[in] wo Effective wire options.
 * @param[out] base Mutable pointer to element start inside wire record.
 * @return `COBOL_SERDE_OK` or error code.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_rec_elem_from_jval(
    const csrd_rec_field_t *fld, const JSON_Value *jval,
    const cobol_serde_wire_opts_t *wo, cobol_serde_u8_t *base) {
  if (fld->is_varchar49) {
    cobol_serde_u32_t max_data = fld->elem_byte_size - 2u;
    cobol_serde_u32_t wlen = 0u;
    cobol_serde_codepage_t cp = (cobol_serde_codepage_t)wo->codepage;
    cobol_serde_error_t rc;
    if (jval->type != JSONString) {
      return (jval->type == JSONNull) ? COBOL_SERDE_ERR_NULL_VALUE
                                      : COBOL_SERDE_ERR_TYPE_MISMATCH;
    }
    if (fld->kind == COBOL_SERDE_SCALAR_NATIONAL &&
        cp != COBOL_SERDE_CP_UTF16BE && cp != COBOL_SERDE_CP_UTF16LE) {
      cp = wo->big_endian ? COBOL_SERDE_CP_UTF16BE : COBOL_SERDE_CP_UTF16LE;
    } else if (fld->kind == COBOL_SERDE_SCALAR_UTF8) {
      cp = COBOL_SERDE_CP_UTF8;
    }
    rc = cobol_serde_transcode_from_utf8(
        jval->string_val, (cobol_serde_u32_t)jval->string_len, cp,
        (char *)(base + 2u), max_data, &wlen);
    if (rc != COBOL_SERDE_OK) {
      return rc;
    }
    if (fld->kind == COBOL_SERDE_SCALAR_NATIONAL) {
      wlen /= 2u;
    }
    return cobol_serde_comp_pack_i64((cobol_serde_i64_t)wlen, 2u, 1,
                                     wo->big_endian, base);
  }
  return csrd_wire_scalar_from_jval(jval, fld->kind, fld->digits, fld->scale,
                                    fld->is_signed, fld->sign_mode, wo, base,
                                    fld->elem_byte_size);
}

COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_init_wire_rec(const cobol_serde_type_t *th,
                   const cobol_serde_wire_opts_t *wo, cobol_serde_u8_t *buf) {
  int ebcdic = (wo->codepage == (cobol_serde_i32_t)COBOL_SERDE_CP_IBM037 ||
                wo->codepage == (cobol_serde_i32_t)COBOL_SERDE_CP_IBM1047 ||
                wo->codepage == (cobol_serde_i32_t)COBOL_SERDE_CP_IBM500 ||
                wo->codepage == (cobol_serde_i32_t)COBOL_SERDE_CP_IBM1140);
  size_t i;
  cobol_serde_u32_t k;
  cobol_serde_error_t rc = COBOL_SERDE_OK;
  memset(buf, ebcdic ? 0x40 : 0x20, (size_t)th->record_byte_size);
  for (i = 0u; i < th->n_fields; i++) {
    const csrd_rec_field_t *f = &th->fields[i];
    if (f->is_redefines) {
      continue;
    }
    for (k = 0u; k < f->occurs_count; k++) {
      cobol_serde_u8_t *p = buf + f->byte_offset + k * f->occurs_stride;
      if (f->is_varchar49) {
        memset(p, 0, 2u);
      } else if (f->kind == COBOL_SERDE_SCALAR_COMP3) {
        memset(p, 0, (size_t)f->elem_byte_size);
        p[f->elem_byte_size - 1u] = f->is_signed ? 0x0Cu : 0x0Fu;
      } else if (f->kind == COBOL_SERDE_SCALAR_ZONED) {
        cobol_serde_decimal_t zdec;
        cobol_serde_u32_t wb = 0u;
        memset(&zdec, 0, sizeof(zdec));
        zdec.precision = 1u;
        zdec.scale = (cobol_serde_u8_t)f->scale;
        rc = cobol_serde_keep_err(
            rc, cobol_serde_zoned_pack(
                    &zdec, f->digits, f->scale, f->is_signed, f->sign_mode,
                    (cobol_serde_codepage_t)wo->codepage,
                    COBOL_SERDE_ROUND_TRUNCATE, p, f->elem_byte_size, &wb));
      } else if (f->kind == COBOL_SERDE_SCALAR_I32 ||
                 f->kind == COBOL_SERDE_SCALAR_I64 ||
                 f->kind == COBOL_SERDE_SCALAR_COMP ||
                 f->kind == COBOL_SERDE_SCALAR_F64 ||
                 f->kind == COBOL_SERDE_SCALAR_BOOL ||
                 f->kind == COBOL_SERDE_SCALAR_BLOB) {
        memset(p, 0, (size_t)f->elem_byte_size);
      }
    }
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_type_validate_88(const cobol_serde_type_t *type_hdl,
                             const cobol_serde_u8_t *rec_buf,
                             cobol_serde_u32_t rec_len,
                             const cobol_serde_wire_opts_t *wire_opts) {
  const cobol_serde_wire_opts_t *wo;
  size_t i;
  cobol_serde_error_t rc = csrd_type_check(type_hdl);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!rec_buf) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (rec_len < type_hdl->record_byte_size) {
    return COBOL_SERDE_ERR_BUFFER_TOO_SMALL;
  }
  wo = wire_opts ? wire_opts : &type_hdl->default_wire;
  for (i = 0u; i < type_hdl->n_fields; i++) {
    const csrd_rec_field_t *f = &type_hdl->fields[i];
    cobol_serde_u32_t k;
    if (f->is_redefines || f->n_conds == 0u) {
      continue;
    }
    for (k = 0u; k < f->occurs_count; k++) {
      rc = csrd_match_cond88(f->conds, f->n_conds, f->kind,
                             rec_buf + f->byte_offset + k * f->occurs_stride,
                             f->elem_byte_size, f->scale, f->is_signed,
                             f->sign_mode, wo, NULL);
      if (rc != COBOL_SERDE_OK) {
        return rc;
      }
    }
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_to_json_val(const cobol_serde_type_t *type_hdl,
                            const cobol_serde_u8_t *rec_buf,
                            cobol_serde_u32_t rec_len,
                            const cobol_serde_i16_t *ind_buf,
                            cobol_serde_u32_t ind_count,
                            const cobol_serde_wire_opts_t *wire_opts,
                            cobol_serde_val_t **out_val) {
  const cobol_serde_wire_opts_t *wo;
  JSON_Value *root = NULL;
  JSON_Object *jobj = NULL;
  size_t i;
  size_t act_idx = 0u;
  cobol_serde_error_t rc = csrd_type_check(type_hdl);
  cdd_c_error_t crc;

  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!rec_buf || !out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  if (rec_len < type_hdl->record_byte_size) {
    return COBOL_SERDE_ERR_BUFFER_TOO_SMALL;
  }
  wo = wire_opts ? wire_opts : &type_hdl->default_wire;

  crc = cdd_json_value_init_object(&root);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  jobj = root->object_val;

  for (i = 0u; i < type_hdl->n_fields && rc == COBOL_SERDE_OK; i++) {
    const csrd_rec_field_t *f = &type_hdl->fields[i];
    JSON_Value *fv = NULL;
    char key_buf[128];
    const char *key = f->wire_name;
    if (f->is_redefines) {
      continue;
    }
    if (wire_opts &&
        wire_opts->naming_case != type_hdl->default_wire.naming_case) {
      cobol_serde_u32_t kl = 0u;
      rc = cobol_serde_convert_case(
          f->cobol_name, (cobol_serde_u32_t)strlen(f->cobol_name),
          (cobol_serde_case_style_t)wire_opts->naming_case, key_buf, 127u, &kl);
      if (rc == COBOL_SERDE_OK) {
        key_buf[kl] = '\0';
        key = key_buf;
      }
    }
    if (rc == COBOL_SERDE_OK && ind_buf && act_idx < (size_t)ind_count &&
        ind_buf[act_idx] < 0) {
      crc = cdd_json_value_init_null(&fv);
      rc = cobol_serde_error_from_cdd(crc);
    } else if (rc == COBOL_SERDE_OK && f->occurs_count > 1u) {
      cobol_serde_u32_t eff_cnt = f->occurs_count;
      cobol_serde_u32_t k;
      if (f->depending_on_idx >= 0) {
        const csrd_rec_field_t *df = &type_hdl->fields[f->depending_on_idx];
        JSON_Value *dj = NULL;
        if (csrd_rec_elem_to_jval(df, rec_buf + df->byte_offset, wo, &dj) ==
            COBOL_SERDE_OK) {
          int64_t dv = 0;
          if (cdd_json_value_get_int64(dj, &dv) == CDD_C_SUCCESS && dv >= 0 &&
              (cobol_serde_u32_t)dv <= f->occurs_count) {
            eff_cnt = (cobol_serde_u32_t)dv;
          }
          crc = cdd_json_value_free(dj);
          rc = cobol_serde_error_from_cdd(crc);
        }
      }
      crc = cdd_json_value_init_array(&fv);
      rc = cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(crc));
      for (k = 0u; k < eff_cnt && rc == COBOL_SERDE_OK; k++) {
        JSON_Value *ev = NULL;
        rc = csrd_rec_elem_to_jval(
            f, rec_buf + f->byte_offset + k * f->occurs_stride, wo, &ev);
        if (rc == COBOL_SERDE_OK) {
          crc = cdd_json_array_append_value(fv->array_val, ev);
          if (crc != CDD_C_SUCCESS) {
            cdd_c_error_t frc = cdd_json_value_free(ev);
            rc = cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                                      cobol_serde_error_from_cdd(frc));
          }
        }
      }
    } else if (rc == COBOL_SERDE_OK) {
      rc = csrd_rec_elem_to_jval(f, rec_buf + f->byte_offset, wo, &fv);
    }
    if (rc == COBOL_SERDE_OK) {
      crc = cdd_json_object_set_value(jobj, key, fv);
      if (crc != CDD_C_SUCCESS) {
        cdd_c_error_t frc = cdd_json_value_free(fv);
        rc = cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                                  cobol_serde_error_from_cdd(frc));
      }
    } else if (fv != NULL) {
      cdd_c_error_t frc = cdd_json_value_free(fv);
      rc = cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(frc));
    }
    act_idx++;
  }

  if (rc != COBOL_SERDE_OK) {
    crc = cdd_json_value_free(root);
    return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(crc));
  }
  return csrd_val_wrap(root, 1, out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_from_json_val(
    const cobol_serde_type_t *type_hdl, const cobol_serde_val_t *val,
    const cobol_serde_wire_opts_t *wire_opts, cobol_serde_i32_t validate_88,
    cobol_serde_u8_t *out_rec_buf, cobol_serde_u32_t rec_cap,
    cobol_serde_i16_t *out_ind_buf, cobol_serde_u32_t ind_cap) {
  const cobol_serde_wire_opts_t *wo;
  const JSON_Object *jobj;
  size_t i;
  size_t act_idx = 0u;
  cobol_serde_error_t rc = csrd_type_check(type_hdl);

  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_val_check(val);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_rec_buf) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (rec_cap < type_hdl->record_byte_size) {
    return COBOL_SERDE_ERR_BUFFER_TOO_SMALL;
  }
  if (val->raw->type != JSONObject) {
    return COBOL_SERDE_ERR_TYPE_MISMATCH;
  }
  wo = wire_opts ? wire_opts : &type_hdl->default_wire;
  jobj = val->raw->object_val;

  rc = csrd_init_wire_rec(type_hdl, wo, out_rec_buf);
  if (out_ind_buf && ind_cap > 0u) {
    memset(out_ind_buf, 0, (size_t)ind_cap * sizeof(cobol_serde_i16_t));
  }

  for (i = 0u; i < type_hdl->n_fields && rc == COBOL_SERDE_OK; i++) {
    const csrd_rec_field_t *f = &type_hdl->fields[i];
    JSON_Value *fv = NULL;
    char key_buf[128];
    const char *key = f->wire_name;
    if (f->is_redefines) {
      continue;
    }
    if (wire_opts &&
        wire_opts->naming_case != type_hdl->default_wire.naming_case) {
      cobol_serde_u32_t kl = 0u;
      rc = cobol_serde_convert_case(
          f->cobol_name, (cobol_serde_u32_t)strlen(f->cobol_name),
          (cobol_serde_case_style_t)wire_opts->naming_case, key_buf, 127u, &kl);
      if (rc == COBOL_SERDE_OK) {
        key_buf[kl] = '\0';
        key = key_buf;
      }
    }
    if (cdd_json_object_get_value(jobj, key, &fv) != CDD_C_SUCCESS) {
      if (cdd_json_object_get_value(jobj, f->cobol_name, &fv) !=
          CDD_C_SUCCESS) {
        if (cdd_json_object_get_value(jobj, f->sql_name, &fv) !=
            CDD_C_SUCCESS) {
          char camel_buf[128];
          cobol_serde_u32_t clen = 0u;
          fv = NULL;
          if (cobol_serde_convert_case(f->cobol_name,
                                       (cobol_serde_u32_t)strlen(f->cobol_name),
                                       COBOL_SERDE_CASE_CAMEL, camel_buf, 127u,
                                       &clen) == COBOL_SERDE_OK) {
            camel_buf[clen] = '\0';
            if (cdd_json_object_get_value(jobj, camel_buf, &fv) !=
                CDD_C_SUCCESS) {
              fv = NULL;
            }
          }
        }
      }
    }
    if (fv) {
      if (fv->type == JSONNull) {
        if (out_ind_buf && act_idx < (size_t)ind_cap) {
          out_ind_buf[act_idx] = -1;
        } else {
          rc = COBOL_SERDE_ERR_NULL_VALUE;
        }
      } else if (f->occurs_count > 1u) {
        size_t k;
        if (fv->type != JSONArray) {
          rc = COBOL_SERDE_ERR_TYPE_MISMATCH;
        } else if (fv->array_val->count > (size_t)f->occurs_count) {
          rc = COBOL_SERDE_ERR_TRUNCATION;
        } else {
          for (k = 0u; k < fv->array_val->count && rc == COBOL_SERDE_OK; k++) {
            rc = csrd_rec_elem_from_jval(f, fv->array_val->items[k], wo,
                                         out_rec_buf + f->byte_offset +
                                             (cobol_serde_u32_t)k *
                                                 f->occurs_stride);
          }
          if (rc == COBOL_SERDE_OK && f->depending_on_idx >= 0) {
            const csrd_rec_field_t *df = &type_hdl->fields[f->depending_on_idx];
            JSON_Value dj;
            memset(&dj, 0, sizeof(dj));
            dj.type = JSONNumber;
            dj.num_kind = 1;
            dj.int64_val = (int64_t)fv->array_val->count;
            dj.number_val = (double)fv->array_val->count;
            rc = csrd_rec_elem_from_jval(df, &dj, wo,
                                         out_rec_buf + df->byte_offset);
          }
        }
      } else {
        rc = csrd_rec_elem_from_jval(f, fv, wo, out_rec_buf + f->byte_offset);
      }
    }
    act_idx++;
  }

  if (rc == COBOL_SERDE_OK && validate_88) {
    rc = cobol_serde_type_validate_88(type_hdl, out_rec_buf, rec_cap, wo);
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_to_json_str(
    const cobol_serde_type_t *type_hdl, const cobol_serde_u8_t *rec_buf,
    cobol_serde_u32_t rec_len, const cobol_serde_i16_t *ind_buf,
    cobol_serde_u32_t ind_count, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_ser_mode_t mode, char *out_buf, cobol_serde_u32_t buf_cap,
    cobol_serde_u32_t *out_len) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc = cobol_serde_rec_to_json_val(
      type_hdl, rec_buf, rec_len, ind_buf, ind_count, wire_opts, &v);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_json_serialize(v, mode, out_buf, buf_cap, out_len);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_from_json_str(const cobol_serde_type_t *type_hdl,
                              const char *json_buf, cobol_serde_u32_t json_len,
                              const cobol_serde_wire_opts_t *wire_opts,
                              cobol_serde_i32_t validate_88,
                              cobol_serde_u8_t *out_rec_buf,
                              cobol_serde_u32_t rec_cap,
                              cobol_serde_i16_t *out_ind_buf,
                              cobol_serde_u32_t ind_cap) {
  cobol_serde_val_t *v = NULL;
  cobol_serde_error_t rc =
      cobol_serde_json_parse(json_buf, json_len, 1, &v, NULL);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc =
      cobol_serde_rec_from_json_val(type_hdl, v, wire_opts, validate_88,
                                    out_rec_buf, rec_cap, out_ind_buf, ind_cap);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(v));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_apply_merge_patch(const cobol_serde_type_t *type_hdl,
                                  cobol_serde_u8_t *rec_buf,
                                  cobol_serde_u32_t rec_cap,
                                  const char *patch_json,
                                  cobol_serde_u32_t patch_len,
                                  const cobol_serde_wire_opts_t *wire_opts,
                                  cobol_serde_i32_t validate_88) {
  cobol_serde_val_t *cur = NULL;
  cobol_serde_val_t *pv = NULL;
  cobol_serde_val_t *merged = NULL;
  cobol_serde_error_t rc = cobol_serde_rec_to_json_val(
      type_hdl, rec_buf, rec_cap, NULL, 0u, wire_opts, &cur);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_json_parse(patch_json, patch_len, 1, &pv, NULL);
  if (rc == COBOL_SERDE_OK) {
    rc = cobol_serde_merge_patch(cur, pv, &merged);
  }
  if (rc == COBOL_SERDE_OK) {
    rc = cobol_serde_rec_from_json_val(type_hdl, merged, wire_opts, validate_88,
                                       rec_buf, rec_cap, NULL, 0u);
  }
  if (merged) {
    rc = cobol_serde_keep_err(rc, cobol_serde_val_free(merged));
  }
  if (pv) {
    rc = cobol_serde_keep_err(rc, cobol_serde_val_free(pv));
  }
  return cobol_serde_keep_err(rc, cobol_serde_val_free(cur));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_apply_json_patch(const cobol_serde_type_t *type_hdl,
                                 cobol_serde_u8_t *rec_buf,
                                 cobol_serde_u32_t rec_cap,
                                 const char *patch_json,
                                 cobol_serde_u32_t patch_len,
                                 const cobol_serde_wire_opts_t *wire_opts,
                                 cobol_serde_i32_t validate_88) {
  cobol_serde_val_t *cur = NULL;
  cobol_serde_val_t *pv = NULL;
  cobol_serde_val_t *patched = NULL;
  cobol_serde_error_t rc = cobol_serde_rec_to_json_val(
      type_hdl, rec_buf, rec_cap, NULL, 0u, wire_opts, &cur);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_json_parse(patch_json, patch_len, 1, &pv, NULL);
  if (rc == COBOL_SERDE_OK) {
    rc = cobol_serde_apply_patch(cur, pv, &patched);
  }
  if (rc == COBOL_SERDE_OK) {
    rc = cobol_serde_rec_from_json_val(type_hdl, patched, wire_opts,
                                       validate_88, rec_buf, rec_cap, NULL, 0u);
  }
  if (patched) {
    rc = cobol_serde_keep_err(rc, cobol_serde_val_free(patched));
  }
  if (pv) {
    rc = cobol_serde_keep_err(rc, cobol_serde_val_free(pv));
  }
  return cobol_serde_keep_err(rc, cobol_serde_val_free(cur));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_arr_to_json_val(const cobol_serde_type_t *type_hdl,
                                const cobol_serde_u8_t *rec_array,
                                cobol_serde_u32_t row_count,
                                const cobol_serde_wire_opts_t *wire_opts,
                                cobol_serde_val_t **out_arr_val) {
  cobol_serde_val_t *aval = NULL;
  cobol_serde_arr_t *arr = NULL;
  cobol_serde_u32_t r;
  cobol_serde_error_t rc = csrd_type_check(type_hdl);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_arr_val || (!rec_array && row_count > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_arr_val = NULL;
  rc = cobol_serde_val_new_array(&aval);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_as_array(aval, &arr);
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, cobol_serde_val_free(aval));
  }
  for (r = 0u; r < row_count && rc == COBOL_SERDE_OK; r++) {
    cobol_serde_val_t *rv = NULL;
    rc = cobol_serde_rec_to_json_val(
        type_hdl, rec_array + r * type_hdl->record_byte_size,
        type_hdl->record_byte_size, NULL, 0u, wire_opts, &rv);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_arr_append_val(arr, rv);
      rc = cobol_serde_keep_err(rc, cobol_serde_val_free(rv));
    }
  }
  rc = cobol_serde_keep_err(rc, cobol_serde_arr_free(arr));
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, cobol_serde_val_free(aval));
  }
  *out_arr_val = aval;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_arr_from_json_val(const cobol_serde_type_t *type_hdl,
                                  const cobol_serde_val_t *arr_val,
                                  const cobol_serde_wire_opts_t *wire_opts,
                                  cobol_serde_i32_t validate_88,
                                  cobol_serde_u8_t *out_rec_array,
                                  cobol_serde_u32_t max_rows,
                                  cobol_serde_u32_t *out_row_count) {
  cobol_serde_arr_t *arr = NULL;
  cobol_serde_u32_t n = 0u;
  cobol_serde_u32_t r;
  cobol_serde_error_t rc = csrd_type_check(type_hdl);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_row_count || (!out_rec_array && max_rows > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = cobol_serde_val_as_array(arr_val, &arr);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_arr_count(arr, &n);
  *out_row_count = n;
  for (r = 0u; r < n && r < max_rows && rc == COBOL_SERDE_OK; r++) {
    cobol_serde_val_t *rv = NULL;
    rc = cobol_serde_arr_get_val(arr, r, &rv);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_rec_from_json_val(type_hdl, rv, wire_opts, validate_88,
                                         out_rec_array +
                                             r * type_hdl->record_byte_size,
                                         type_hdl->record_byte_size, NULL, 0u);
      rc = cobol_serde_keep_err(rc, cobol_serde_val_free(rv));
    }
  }
  if (rc == COBOL_SERDE_OK && n > max_rows) {
    rc = COBOL_SERDE_ERR_TRUNCATION;
  }
  return cobol_serde_keep_err(rc, cobol_serde_arr_free(arr));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_arr_to_json_str(const cobol_serde_type_t *type_hdl,
                                const cobol_serde_u8_t *rec_array,
                                cobol_serde_u32_t row_count,
                                const cobol_serde_wire_opts_t *wire_opts,
                                cobol_serde_ser_mode_t mode, char *out_buf,
                                cobol_serde_u32_t buf_cap,
                                cobol_serde_u32_t *out_len) {
  cobol_serde_val_t *av = NULL;
  cobol_serde_error_t rc = cobol_serde_rec_arr_to_json_val(
      type_hdl, rec_array, row_count, wire_opts, &av);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_json_serialize(av, mode, out_buf, buf_cap, out_len);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(av));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_arr_from_json_str(
    const cobol_serde_type_t *type_hdl, const char *json_buf,
    cobol_serde_u32_t json_len, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_i32_t validate_88, cobol_serde_u8_t *out_rec_array,
    cobol_serde_u32_t max_rows, cobol_serde_u32_t *out_row_count) {
  cobol_serde_val_t *av = NULL;
  cobol_serde_error_t rc =
      cobol_serde_json_parse(json_buf, json_len, 1, &av, NULL);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc =
      cobol_serde_rec_arr_from_json_val(type_hdl, av, wire_opts, validate_88,
                                        out_rec_array, max_rows, out_row_count);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(av));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_arr_to_ndjson(const cobol_serde_type_t *type_hdl,
                              const cobol_serde_u8_t *rec_array,
                              cobol_serde_u32_t row_count,
                              const cobol_serde_wire_opts_t *wire_opts,
                              char *out_buf, cobol_serde_u32_t buf_cap,
                              cobol_serde_u32_t *out_len) {
  cobol_serde_val_t *av = NULL;
  cobol_serde_arr_t *arr = NULL;
  cobol_serde_error_t rc = cobol_serde_rec_arr_to_json_val(
      type_hdl, rec_array, row_count, wire_opts, &av);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_as_array(av, &arr);
  if (rc == COBOL_SERDE_OK) {
    rc = cobol_serde_ndjson_serialize(arr, out_buf, buf_cap, out_len);
    rc = cobol_serde_keep_err(rc, cobol_serde_arr_free(arr));
  }
  return cobol_serde_keep_err(rc, cobol_serde_val_free(av));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_arr_from_ndjson(
    const cobol_serde_type_t *type_hdl, const char *ndjson_buf,
    cobol_serde_u32_t ndjson_len, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_i32_t validate_88, cobol_serde_u8_t *out_rec_array,
    cobol_serde_u32_t max_rows, cobol_serde_u32_t *out_row_count) {
  cobol_serde_val_t *av = NULL;
  cobol_serde_error_t rc =
      cobol_serde_ndjson_parse_str(ndjson_buf, ndjson_len, &av);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc =
      cobol_serde_rec_arr_from_json_val(type_hdl, av, wire_opts, validate_88,
                                        out_rec_array, max_rows, out_row_count);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(av));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_scalar_to_json_str(
    cobol_serde_scalar_kind_t scalar_kind, const cobol_serde_u8_t *bytes,
    cobol_serde_u32_t byte_len, cobol_serde_u32_t digits,
    cobol_serde_u32_t scale, cobol_serde_i32_t is_signed,
    const cobol_serde_wire_opts_t *wire_opts, char *out_buf,
    cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len) {
  JSON_Value *jv = NULL;
  cobol_serde_val_t *vh = NULL;
  cobol_serde_error_t rc;
  if (!bytes || !out_len || (!out_buf && buf_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = csrd_wire_scalar_to_jval(scalar_kind, bytes, byte_len, digits, scale,
                                is_signed, 0, wire_opts, &jv);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_val_wrap(jv, 1, &vh);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_json_serialize(vh, COBOL_SERDE_SER_COMPACT, out_buf, buf_cap,
                                  out_len);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(vh));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_scalar_from_json_str(
    const char *json_buf, cobol_serde_u32_t json_len,
    cobol_serde_scalar_kind_t scalar_kind, cobol_serde_u32_t digits,
    cobol_serde_u32_t scale, cobol_serde_i32_t is_signed,
    const cobol_serde_wire_opts_t *wire_opts, cobol_serde_u8_t *out_bytes,
    cobol_serde_u32_t byte_cap) {
  cobol_serde_val_t *vh = NULL;
  cobol_serde_error_t rc;
  if (!json_buf || !out_bytes) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = cobol_serde_json_parse(json_buf, json_len, 1, &vh, NULL);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_wire_scalar_from_jval(vh->raw, scalar_kind, digits, scale,
                                  is_signed, 0, wire_opts, out_bytes, byte_cap);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(vh));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_scalar_arr_to_json_str(
    cobol_serde_scalar_kind_t scalar_kind, const cobol_serde_u8_t *elem_array,
    cobol_serde_u32_t elem_stride, cobol_serde_u32_t elem_count,
    cobol_serde_u32_t digits, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, const cobol_serde_wire_opts_t *wire_opts,
    char *out_buf, cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len) {
  JSON_Value *root = NULL;
  cobol_serde_val_t *vh = NULL;
  cobol_serde_u32_t i;
  cobol_serde_error_t rc = COBOL_SERDE_OK;
  cdd_c_error_t crc;

  if (!out_len || (!out_buf && buf_cap > 0u) ||
      (!elem_array && elem_count > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (elem_stride == 0u && elem_count > 0u) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  crc = cdd_json_value_init_array(&root);
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  for (i = 0u; i < elem_count && rc == COBOL_SERDE_OK; i++) {
    JSON_Value *ev = NULL;
    rc = csrd_wire_scalar_to_jval(scalar_kind, elem_array + i * elem_stride,
                                  elem_stride, digits, scale, is_signed, 0,
                                  wire_opts, &ev);
    if (rc == COBOL_SERDE_OK) {
      crc = cdd_json_array_append_value(root->array_val, ev);
      if (crc != CDD_C_SUCCESS) {
        cdd_c_error_t frc = cdd_json_value_free(ev);
        rc = cobol_serde_keep_err(cobol_serde_error_from_cdd(crc),
                                  cobol_serde_error_from_cdd(frc));
      }
    }
  }
  if (rc != COBOL_SERDE_OK) {
    crc = cdd_json_value_free(root);
    return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(crc));
  }
  rc = csrd_val_wrap(root, 1, &vh);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_json_serialize(vh, COBOL_SERDE_SER_COMPACT, out_buf, buf_cap,
                                  out_len);
  return cobol_serde_keep_err(rc, cobol_serde_val_free(vh));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_scalar_arr_from_json_str(
    const char *json_buf, cobol_serde_u32_t json_len,
    cobol_serde_scalar_kind_t scalar_kind, cobol_serde_u32_t elem_stride,
    cobol_serde_u32_t digits, cobol_serde_u32_t scale,
    cobol_serde_i32_t is_signed, const cobol_serde_wire_opts_t *wire_opts,
    cobol_serde_u8_t *out_elem_array, cobol_serde_u32_t max_elems,
    cobol_serde_u32_t *out_count) {
  cobol_serde_val_t *vh = NULL;
  size_t n;
  size_t i;
  cobol_serde_error_t rc;

  if (!json_buf || !out_count || (!out_elem_array && max_elems > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (elem_stride == 0u) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  rc = cobol_serde_json_parse(json_buf, json_len, 1, &vh, NULL);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (vh->raw->type != JSONArray) {
    return cobol_serde_keep_err(COBOL_SERDE_ERR_TYPE_MISMATCH,
                                cobol_serde_val_free(vh));
  }
  n = vh->raw->array_val->count;
  *out_count = (cobol_serde_u32_t)n;
  for (i = 0u; i < n && i < (size_t)max_elems && rc == COBOL_SERDE_OK; i++) {
    rc = csrd_wire_scalar_from_jval(
        vh->raw->array_val->items[i], scalar_kind, digits, scale, is_signed, 0,
        wire_opts, out_elem_array + (cobol_serde_u32_t)i * elem_stride,
        elem_stride);
  }
  if (rc == COBOL_SERDE_OK && n > (size_t)max_elems) {
    rc = COBOL_SERDE_ERR_TRUNCATION;
  }
  return cobol_serde_keep_err(rc, cobol_serde_val_free(vh));
}

/* ========================================================================= *
 * application/x-www-form-urlencoded & URL Query String Serde                *
 * ========================================================================= */

/**
 * @brief Appends URL percent-encoded bytes of `s[0..slen)` to dynamic `*buf`.
 *
 * @param[in] s Raw UTF-8 bytes.
 * @param[in] slen Byte length of `s`.
 * @param[in,out] buf Dynamic output buffer.
 * @param[in,out] len Current length in `*buf`.
 * @param[in,out] cap Current capacity of `*buf`.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_MEMORY`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_url_append_enc(
    const char *s, size_t slen, char **buf, size_t *len, size_t *cap) {
  static const char k_hex[] = "0123456789ABCDEF";
  size_t i;
  if (*len + slen * 3u + 4u > *cap) {
    size_t ncap = (*cap + slen * 3u + 64u) * 2u;
    char *grown = NULL;
    cobol_serde_error_t rc = csrd_realloc(*buf, ncap, (void **)&grown);
    if (rc != COBOL_SERDE_OK) {
      return rc;
    }
    *buf = grown;
    *cap = ncap;
  }
  for (i = 0u; i < slen; i++) {
    unsigned char ch = (unsigned char)s[i];
    if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
        (ch >= '0' && ch <= '9') || ch == '-' || ch == '_' || ch == '.' ||
        ch == '~') {
      (*buf)[(*len)++] = (char)ch;
    } else if (ch == ' ') {
      (*buf)[(*len)++] = '+';
    } else {
      (*buf)[(*len)++] = '%';
      (*buf)[(*len)++] = k_hex[ch >> 4];
      (*buf)[(*len)++] = k_hex[ch & 0x0Fu];
    }
  }
  return COBOL_SERDE_OK;
}

/**
 * @brief Percent-decodes a form-urlencoded slice (`+` -> ASCII space, `%XX` ->
 * byte).
 *
 * @param[in] s Encoded substring.
 * @param[in] slen Length of `s`.
 * @param[out] out_dec Newly allocated decoded NUL-terminated string.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_FORM_SYNTAX` / `ERR_MEMORY`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_url_decode(const char *s, size_t slen, char **out_dec) {
  char *d = NULL;
  size_t i = 0u;
  size_t w = 0u;
  cobol_serde_error_t rc = csrd_malloc(slen + 1u, (void **)&d);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  while (i < slen) {
    if (s[i] == '+') {
      d[w++] = ' ';
      i++;
    } else if (s[i] == '%') {
      unsigned int hv;
      unsigned int lv;
      char c1;
      char c2;
      if (i + 2u >= slen) {
        return cobol_serde_keep_err(COBOL_SERDE_ERR_FORM_SYNTAX, csrd_free(d));
      }
      c1 = s[i + 1u];
      c2 = s[i + 2u];
      if (c1 >= '0' && c1 <= '9') {
        hv = (unsigned int)(c1 - '0');
      } else if (c1 >= 'a' && c1 <= 'f') {
        hv = (unsigned int)(c1 - 'a' + 10);
      } else if (c1 >= 'A' && c1 <= 'F') {
        hv = (unsigned int)(c1 - 'A' + 10);
      } else {
        return cobol_serde_keep_err(COBOL_SERDE_ERR_FORM_SYNTAX, csrd_free(d));
      }
      if (c2 >= '0' && c2 <= '9') {
        lv = (unsigned int)(c2 - '0');
      } else if (c2 >= 'a' && c2 <= 'f') {
        lv = (unsigned int)(c2 - 'a' + 10);
      } else if (c2 >= 'A' && c2 <= 'F') {
        lv = (unsigned int)(c2 - 'A' + 10);
      } else {
        return cobol_serde_keep_err(COBOL_SERDE_ERR_FORM_SYNTAX, csrd_free(d));
      }
      d[w++] = (char)((hv << 4) | lv);
      i += 3u;
    } else {
      d[w++] = s[i++];
    }
  }
  d[w] = '\0';
  *out_dec = d;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_to_form(const cobol_serde_type_t *type_hdl,
                        const cobol_serde_u8_t *rec_buf,
                        cobol_serde_u32_t rec_len,
                        const cobol_serde_wire_opts_t *wire_opts, char *out_buf,
                        cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len) {
  cobol_serde_val_t *jv = NULL;
  char *fbuf = NULL;
  size_t flen = 0u;
  size_t fcap = 0u;
  size_t i;
  int first = 1;
  cobol_serde_error_t rc;

  if (!out_len || (!out_buf && buf_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = cobol_serde_rec_to_json_val(type_hdl, rec_buf, rec_len, NULL, 0u,
                                   wire_opts, &jv);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  for (i = 0u; i < jv->raw->object_val->count && rc == COBOL_SERDE_OK; i++) {
    const char *k = jv->raw->object_val->names[i];
    const JSON_Value *v = jv->raw->object_val->values[i];
    size_t idx;
    size_t cnt = (v->type == JSONArray) ? v->array_val->count : 1u;
    for (idx = 0u; idx < cnt && rc == COBOL_SERDE_OK; idx++) {
      const JSON_Value *ev =
          (v->type == JSONArray) ? v->array_val->items[idx] : v;
      if (!first) {
        fbuf[flen++] = '&';
      }
      first = 0;
      rc = csrd_url_append_enc(k, strlen(k), &fbuf, &flen, &fcap);
      if (rc == COBOL_SERDE_OK) {
        fbuf[flen++] = '=';
      }
      if (rc == COBOL_SERDE_OK) {
        if (ev->type == JSONString) {
          rc = csrd_url_append_enc(ev->string_val, ev->string_len, &fbuf, &flen,
                                   &fcap);
        } else {
          char *stxt = NULL;
          cdd_c_error_t crc = cdd_json_serialize_to_string(ev, &stxt);
          rc = cobol_serde_error_from_cdd(crc);
          if (rc == COBOL_SERDE_OK) {
            rc = csrd_url_append_enc(stxt, strlen(stxt), &fbuf, &flen, &fcap);
            crc = cdd_json_free_serialized_string(stxt);
            rc = cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(crc));
          }
        }
      }
    }
  }
  if (rc == COBOL_SERDE_OK) {
    rc = cobol_serde_bytes_to_picx(fbuf ? fbuf : "", (cobol_serde_u32_t)flen,
                                   out_buf, buf_cap, out_len);
  }
  rc = cobol_serde_keep_err(rc, csrd_free(fbuf));
  return cobol_serde_keep_err(rc, cobol_serde_val_free(jv));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_rec_from_form(const cobol_serde_type_t *type_hdl,
                          const char *form_buf, cobol_serde_u32_t form_len,
                          const cobol_serde_wire_opts_t *wire_opts,
                          cobol_serde_i32_t validate_88,
                          cobol_serde_u8_t *out_rec_buf,
                          cobol_serde_u32_t rec_cap) {
  char *cform = NULL;
  cobol_serde_val_t *jv = NULL;
  JSON_Object *jobj;
  size_t p = 0u;
  size_t total;
  cobol_serde_error_t rc = csrd_type_check(type_hdl);

  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!form_buf || !out_rec_buf) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = cobol_serde_picx_to_cstr(form_buf, form_len, 1, &cform);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_val_new_object(&jv);
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, csrd_free(cform));
  }
  jobj = jv->raw->object_val;
  if (cform[0] == '?') {
    p = 1u;
  }
  total = strlen(cform);

  while (p < total && rc == COBOL_SERDE_OK) {
    size_t amp = p;
    size_t eq;
    char *dk = NULL;
    char *dv = NULL;
    while (amp < total && cform[amp] != '&') {
      amp++;
    }
    if (amp == p) {
      p = amp + 1u;
      continue;
    }
    eq = p;
    while (eq < amp && cform[eq] != '=') {
      eq++;
    }
    if (eq == amp || eq == p) {
      rc = COBOL_SERDE_ERR_FORM_SYNTAX;
      break;
    }
    rc = csrd_url_decode(cform + p, eq - p, &dk);
    if (rc == COBOL_SERDE_OK) {
      rc = csrd_url_decode(cform + eq + 1u, amp - (eq + 1u), &dv);
    }
    if (rc == COBOL_SERDE_OK) {
      /* Check if target field is an array (`OCCURS > 1`) */
      int is_arr_fld = 0;
      size_t fi;
      for (fi = 0u; fi < type_hdl->n_fields; fi++) {
        if (!type_hdl->fields[fi].is_redefines &&
            (strcmp(type_hdl->fields[fi].wire_name, dk) == 0 ||
             strcmp(type_hdl->fields[fi].cobol_name, dk) == 0 ||
             strcmp(type_hdl->fields[fi].sql_name, dk) == 0) &&
            type_hdl->fields[fi].occurs_count > 1u) {
          is_arr_fld = 1;
          break;
        }
      }
      if (is_arr_fld) {
        JSON_Array *ja = NULL;
        if (cdd_json_object_get_array(jobj, dk, &ja) != CDD_C_SUCCESS) {
          JSON_Value *av = NULL;
          if (cdd_json_value_init_array(&av) == CDD_C_SUCCESS &&
              cdd_json_object_set_value(jobj, dk, av) == CDD_C_SUCCESS) {
            ja = av->array_val;
          } else {
            cdd_c_error_t frc = cdd_json_value_free(av);
            rc = cobol_serde_keep_err(COBOL_SERDE_ERR_MEMORY,
                                      cobol_serde_error_from_cdd(frc));
          }
        }
        if (rc == COBOL_SERDE_OK) {
          rc = cobol_serde_error_from_cdd(cdd_json_array_append_string(ja, dv));
        }
      } else {
        rc = cobol_serde_error_from_cdd(
            cdd_json_object_set_string(jobj, dk, dv));
      }
    }
    rc = cobol_serde_keep_err(rc, csrd_free(dk));
    rc = cobol_serde_keep_err(rc, csrd_free(dv));
    p = amp + 1u;
  }

  if (rc == COBOL_SERDE_OK) {
    rc = cobol_serde_rec_from_json_val(type_hdl, jv, wire_opts, validate_88,
                                       out_rec_buf, rec_cap, NULL, 0u);
  }
  rc = cobol_serde_keep_err(rc, cobol_serde_val_free(jv));
  return cobol_serde_keep_err(rc, csrd_free(cform));
}

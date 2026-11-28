/**
 * @file cobol_serde_str.c
 * @brief Arbitrary-length `PIC X` marshaling, RFC 3629 UTF-8 validation,
 * UTF-16BE/LE (`PIC N`) & IBM EBCDIC (`037`/`1047`/`500`/`1140`) transcoding,
 * and identifier case conversion.
 * @ingroup cobol_serde_internal
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <string.h>
/* clang-format on */

/**
 * @brief Base IBM CCSID 037 (US/Canada z/OS MVS & Db2) byte-to-Unicode table.
 *
 * Variants `IBM1047`, `IBM500`, and `IBM1140` (Euro `U+20AC` at `0x9F`) apply
 * exact delta codepoint overrides onto this 256-entry base map.
 */
static const cobol_serde_u16_t k_ebcdic_037_to_uni[256] = {
    0x0000, 0x0001, 0x0002, 0x0003, 0x009C, 0x0009, 0x0086, 0x007F, 0x0097,
    0x008D, 0x008E, 0x000B, 0x000C, 0x000D, 0x000E, 0x000F, 0x0010, 0x0011,
    0x0012, 0x0013, 0x009D, 0x0085, 0x0008, 0x0087, 0x0018, 0x0019, 0x0092,
    0x008F, 0x001C, 0x001D, 0x001E, 0x001F, 0x0080, 0x0081, 0x0082, 0x0083,
    0x0084, 0x000A, 0x0017, 0x001B, 0x0088, 0x0089, 0x008A, 0x008B, 0x008C,
    0x0005, 0x0006, 0x0007, 0x0090, 0x0091, 0x0016, 0x0093, 0x0094, 0x0095,
    0x0096, 0x0004, 0x0098, 0x0099, 0x009A, 0x009B, 0x0014, 0x0015, 0x009E,
    0x001A, 0x0020, 0x00A0, 0x00E2, 0x00E4, 0x00E0, 0x00E1, 0x00E3, 0x00E5,
    0x00E7, 0x00F1, 0x00A2, 0x002E, 0x003C, 0x0028, 0x002B, 0x007C, 0x0026,
    0x00E9, 0x00EA, 0x00EB, 0x00E8, 0x00ED, 0x00EE, 0x00EF, 0x00EC, 0x00DF,
    0x0021, 0x0024, 0x002A, 0x0029, 0x003B, 0x00AC, 0x002D, 0x002F, 0x00C2,
    0x00C4, 0x00C0, 0x00C1, 0x00C3, 0x00C5, 0x00C7, 0x00D1, 0x00A6, 0x002C,
    0x0025, 0x005F, 0x003E, 0x003F, 0x00F8, 0x00C9, 0x00CA, 0x00CB, 0x00C8,
    0x00CD, 0x00CE, 0x00CF, 0x00CC, 0x0060, 0x003A, 0x0023, 0x0040, 0x0027,
    0x003D, 0x0022, 0x00D8, 0x0061, 0x0062, 0x0063, 0x0064, 0x0065, 0x0066,
    0x0067, 0x0068, 0x0069, 0x00AB, 0x00BB, 0x00F0, 0x00FD, 0x00FE, 0x00B1,
    0x00B0, 0x006A, 0x006B, 0x006C, 0x006D, 0x006E, 0x006F, 0x0070, 0x0071,
    0x0072, 0x00AA, 0x00BA, 0x00E6, 0x00B8, 0x00C6, 0x00A4, 0x00B5, 0x007E,
    0x0073, 0x0074, 0x0075, 0x0076, 0x0077, 0x0078, 0x0079, 0x007A, 0x00A1,
    0x00BF, 0x00D0, 0x00DD, 0x00DE, 0x00AE, 0x005E, 0x00A3, 0x00A5, 0x00B7,
    0x00A9, 0x00A7, 0x00B6, 0x00BC, 0x00BD, 0x00BE, 0x005B, 0x005D, 0x00AF,
    0x00A8, 0x00B4, 0x00D7, 0x007B, 0x0041, 0x0042, 0x0043, 0x0044, 0x0045,
    0x0046, 0x0047, 0x0048, 0x0049, 0x00AD, 0x00F4, 0x00F6, 0x00F2, 0x00F3,
    0x00F5, 0x007D, 0x004A, 0x004B, 0x004C, 0x004D, 0x004E, 0x004F, 0x0050,
    0x0051, 0x0052, 0x00B9, 0x00FB, 0x00FC, 0x00F9, 0x00FA, 0x00FF, 0x005C,
    0x00F7, 0x0053, 0x0054, 0x0055, 0x0056, 0x0057, 0x0058, 0x0059, 0x005A,
    0x00B2, 0x00D4, 0x00D6, 0x00D2, 0x00D3, 0x00D5, 0x0030, 0x0031, 0x0032,
    0x0033, 0x0034, 0x0035, 0x0036, 0x0037, 0x0038, 0x0039, 0x00B3, 0x00DB,
    0x00DC, 0x00D9, 0x00DA, 0x009F};

/**
 * @brief Maps a single EBCDIC byte under `cp` (`IBM037`/`1047`/`500`/`1140`)
 * to its Unicode scalar value.
 *
 * @param[in] cp Active EBCDIC codepage.
 * @param[in] eb Byte value (`0..255`).
 * @param[out] out_uni Receives Unicode codepoint.
 * @return Always `COBOL_SERDE_OK`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_ebcdic_byte_to_uni(cobol_serde_codepage_t cp, cobol_serde_u8_t eb,
                        cobol_serde_u32_t *out_uni) {
  cobol_serde_u32_t u = (cobol_serde_u32_t)k_ebcdic_037_to_uni[eb];
  if (cp == COBOL_SERDE_CP_IBM1140 && eb == 0x9Fu) {
    u = 0x20ACu;
  } else if (cp == COBOL_SERDE_CP_IBM1047) {
    if (eb == 0x5Fu) {
      u = 0x005Eu;
    } else if (eb == 0xADu) {
      u = 0x005Bu;
    } else if (eb == 0xB0u) {
      u = 0x00ACu;
    } else if (eb == 0xBAu) {
      u = 0x00DDu;
    } else if (eb == 0xBBu) {
      u = 0x00A8u;
    } else if (eb == 0xBDu) {
      u = 0x005Du;
    }
  } else if (cp == COBOL_SERDE_CP_IBM500) {
    if (eb == 0x4Au) {
      u = 0x005Bu;
    } else if (eb == 0x4Fu) {
      u = 0x0021u;
    } else if (eb == 0x5Au) {
      u = 0x005Du;
    } else if (eb == 0x5Fu) {
      u = 0x005Eu;
    } else if (eb == 0xB0u) {
      u = 0x00A2u;
    } else if (eb == 0xBAu) {
      u = 0x00ACu;
    } else if (eb == 0xBBu) {
      u = 0x007Cu;
    }
  }
  *out_uni = u;
  return COBOL_SERDE_OK;
}

/**
 * @brief Maps a Unicode scalar value to a single EBCDIC byte under `cp`.
 *
 * @param[in] cp Target EBCDIC codepage (`IBM037`/`1047`/`500`/`1140`).
 * @param[in] uni Unicode scalar value.
 * @param[out] out_eb Receives mapped EBCDIC byte.
 * @return `COBOL_SERDE_OK`, or `COBOL_SERDE_ERR_CODEPAGE` if unmappable.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_uni_to_ebcdic_byte(cobol_serde_codepage_t cp, cobol_serde_u32_t uni,
                        cobol_serde_u8_t *out_eb) {
  cobol_serde_error_t rc = COBOL_SERDE_OK;
  unsigned int i;
  for (i = 0u; i < 256u; i++) {
    cobol_serde_u32_t cand = 0u;
    rc = cobol_serde_keep_err(
        rc, csrd_ebcdic_byte_to_uni(cp, (cobol_serde_u8_t)i, &cand));
    if (cand == uni) {
      *out_eb = (cobol_serde_u8_t)i;
      return rc;
    }
  }
  return cobol_serde_keep_err(rc, COBOL_SERDE_ERR_CODEPAGE);
}

/**
 * @brief Decodes one strict RFC 3629 UTF-8 codepoint from `buf[*pos..len)`.
 *
 * @param[in] buf Input UTF-8 byte sequence.
 * @param[in] len Total length of `buf` in bytes.
 * @param[in,out] pos Current byte cursor, advanced past decoded sequence.
 * @param[out] out_cp Receives decoded Unicode scalar value (`0..0x10FFFF`).
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_CODEPAGE`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_utf8_next(const cobol_serde_u8_t *buf, size_t len, size_t *pos,
               cobol_serde_u32_t *out_cp) {
  size_t i = *pos;
  cobol_serde_u8_t b0 = buf[i];
  if (b0 < 0x80u) {
    *out_cp = (cobol_serde_u32_t)b0;
    *pos = i + 1u;
    return COBOL_SERDE_OK;
  }
  if (b0 >= 0xC2u && b0 <= 0xDFu) {
    if (i + 1u >= len || (buf[i + 1u] & 0xC0u) != 0x80u) {
      return COBOL_SERDE_ERR_CODEPAGE;
    }
    *out_cp = (((cobol_serde_u32_t)(b0 & 0x1Fu)) << 6) |
              (cobol_serde_u32_t)(buf[i + 1u] & 0x3Fu);
    *pos = i + 2u;
    return COBOL_SERDE_OK;
  }
  if (b0 >= 0xE0u && b0 <= 0xEFu) {
    cobol_serde_u8_t b1;
    cobol_serde_u8_t b2;
    cobol_serde_u32_t cp;
    if (i + 2u >= len) {
      return COBOL_SERDE_ERR_CODEPAGE;
    }
    b1 = buf[i + 1u];
    b2 = buf[i + 2u];
    if ((b1 & 0xC0u) != 0x80u || (b2 & 0xC0u) != 0x80u) {
      return COBOL_SERDE_ERR_CODEPAGE;
    }
    cp = (((cobol_serde_u32_t)(b0 & 0x0Fu)) << 12) |
         (((cobol_serde_u32_t)(b1 & 0x3Fu)) << 6) |
         (cobol_serde_u32_t)(b2 & 0x3Fu);
    if (cp < 0x0800u || (cp >= 0xD800u && cp <= 0xDFFFu)) {
      return COBOL_SERDE_ERR_CODEPAGE;
    }
    *out_cp = cp;
    *pos = i + 3u;
    return COBOL_SERDE_OK;
  }
  if (b0 >= 0xF0u && b0 <= 0xF4u) {
    cobol_serde_u8_t b1;
    cobol_serde_u8_t b2;
    cobol_serde_u8_t b3;
    cobol_serde_u32_t cp;
    if (i + 3u >= len) {
      return COBOL_SERDE_ERR_CODEPAGE;
    }
    b1 = buf[i + 1u];
    b2 = buf[i + 2u];
    b3 = buf[i + 3u];
    if ((b1 & 0xC0u) != 0x80u || (b2 & 0xC0u) != 0x80u ||
        (b3 & 0xC0u) != 0x80u) {
      return COBOL_SERDE_ERR_CODEPAGE;
    }
    cp = (((cobol_serde_u32_t)(b0 & 0x07u)) << 18) |
         (((cobol_serde_u32_t)(b1 & 0x3Fu)) << 12) |
         (((cobol_serde_u32_t)(b2 & 0x3Fu)) << 6) |
         (cobol_serde_u32_t)(b3 & 0x3Fu);
    if (cp < 0x10000u || cp > 0x10FFFFu) {
      return COBOL_SERDE_ERR_CODEPAGE;
    }
    *out_cp = cp;
    *pos = i + 4u;
    return COBOL_SERDE_OK;
  }
  return COBOL_SERDE_ERR_CODEPAGE;
}

/**
 * @brief Encodes a Unicode scalar value (`0..0x10FFFF`) into 1..4 UTF-8 bytes.
 *
 * @param[in] cp Unicode scalar value.
 * @param[out] seq4 Caller 4-byte scratch array.
 * @param[out] out_n Receives number of UTF-8 bytes written (`1..4`).
 * @return Always `COBOL_SERDE_OK`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_utf8_encode(
    cobol_serde_u32_t cp, cobol_serde_u8_t seq4[4], size_t *out_n) {
  if (cp < 0x80u) {
    seq4[0] = (cobol_serde_u8_t)cp;
    *out_n = 1u;
  } else if (cp < 0x800u) {
    seq4[0] = (cobol_serde_u8_t)(0xC0u | (cp >> 6));
    seq4[1] = (cobol_serde_u8_t)(0x80u | (cp & 0x3Fu));
    *out_n = 2u;
  } else if (cp < 0x10000u) {
    seq4[0] = (cobol_serde_u8_t)(0xE0u | (cp >> 12));
    seq4[1] = (cobol_serde_u8_t)(0x80u | ((cp >> 6) & 0x3Fu));
    seq4[2] = (cobol_serde_u8_t)(0x80u | (cp & 0x3Fu));
    *out_n = 3u;
  } else {
    seq4[0] = (cobol_serde_u8_t)(0xF0u | (cp >> 18));
    seq4[1] = (cobol_serde_u8_t)(0x80u | ((cp >> 12) & 0x3Fu));
    seq4[2] = (cobol_serde_u8_t)(0x80u | ((cp >> 6) & 0x3Fu));
    seq4[3] = (cobol_serde_u8_t)(0x80u | (cp & 0x3Fu));
    *out_n = 4u;
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_picx_to_cstr(const char *picx_buf, cobol_serde_u32_t picx_len,
                         cobol_serde_i32_t trim_spaces, char **out_cstr) {
  size_t eff = (size_t)picx_len;
  if (!out_cstr || (!picx_buf && picx_len > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (trim_spaces) {
    eff = 0u;
    while (eff < (size_t)picx_len && picx_buf[eff] != '\0') {
      eff++;
    }
    while (eff > 0u && picx_buf[eff - 1u] == ' ') {
      eff--;
    }
  }
  return csrd_strndup(picx_buf, eff, out_cstr);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_bytes_to_picx(const char *src_bytes, cobol_serde_u32_t src_len,
                          char *out_buf, cobol_serde_u32_t buf_cap,
                          cobol_serde_u32_t *out_len) {
  size_t copy_n;
  if (!out_len) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (!out_buf && buf_cap > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (!src_bytes && src_len > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_len = src_len;
  if (buf_cap > 0u) {
    memset(out_buf, ' ', (size_t)buf_cap);
  }
  copy_n = (src_len <= buf_cap) ? (size_t)src_len : (size_t)buf_cap;
  if (copy_n > 0u) {
    memcpy(out_buf, src_bytes, copy_n);
  }
  return (src_len > buf_cap) ? COBOL_SERDE_ERR_TRUNCATION : COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_cstr_to_picx(const char *src_cstr, char *out_buf,
                         cobol_serde_u32_t buf_cap,
                         cobol_serde_u32_t *out_len) {
  cobol_serde_u32_t slen =
      (src_cstr != NULL) ? (cobol_serde_u32_t)strlen(src_cstr) : 0u;
  return cobol_serde_bytes_to_picx(src_cstr, slen, out_buf, buf_cap, out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_utf8_validate(const char *buf, cobol_serde_u32_t len) {
  size_t pos = 0u;
  if (!buf && len > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  while (pos < (size_t)len) {
    cobol_serde_u32_t cp = 0u;
    cobol_serde_error_t rc =
        csrd_utf8_next((const cobol_serde_u8_t *)buf, (size_t)len, &pos, &cp);
    if (rc != COBOL_SERDE_OK) {
      return rc;
    }
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_transcode_to_utf8(const char *in_bytes, cobol_serde_u32_t in_len,
                              cobol_serde_codepage_t src_cp,
                              cobol_serde_i32_t trim_spaces, char *out_utf8,
                              cobol_serde_u32_t out_cap,
                              cobol_serde_u32_t *out_len) {
  size_t eff_len = (size_t)in_len;
  size_t pos = 0u;
  size_t req = 0u;
  const cobol_serde_u8_t *raw = (const cobol_serde_u8_t *)in_bytes;

  if (!out_len) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (!out_utf8 && out_cap > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (!in_bytes && in_len > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_len = 0u;
  if (out_cap > 0u) {
    memset(out_utf8, ' ', (size_t)out_cap);
  }

  if (src_cp == COBOL_SERDE_CP_UTF16BE || src_cp == COBOL_SERDE_CP_UTF16LE) {
    int be = (src_cp == COBOL_SERDE_CP_UTF16BE);
    cobol_serde_error_t erc = COBOL_SERDE_OK;
    if ((eff_len & 1u) != 0u) {
      return COBOL_SERDE_ERR_CODEPAGE;
    }
    if (trim_spaces) {
      while (eff_len >= 2u) {
        cobol_serde_u16_t u16 =
            be ? (cobol_serde_u16_t)(((cobol_serde_u16_t)raw[eff_len - 2u]
                                      << 8) |
                                     raw[eff_len - 1u])
               : (cobol_serde_u16_t)(((cobol_serde_u16_t)raw[eff_len - 1u]
                                      << 8) |
                                     raw[eff_len - 2u]);
        if (u16 != 0x0020u && u16 != 0x0000u) {
          break;
        }
        eff_len -= 2u;
      }
    }
    while (pos < eff_len) {
      cobol_serde_u16_t w1 =
          be ? (cobol_serde_u16_t)(((cobol_serde_u16_t)raw[pos] << 8) |
                                   raw[pos + 1u])
             : (cobol_serde_u16_t)(((cobol_serde_u16_t)raw[pos + 1u] << 8) |
                                   raw[pos]);
      cobol_serde_u32_t cp;
      cobol_serde_u8_t seq[4];
      size_t seq_n = 0u;
      pos += 2u;
      if (w1 >= 0xD800u && w1 <= 0xDBFFu) {
        cobol_serde_u16_t w2;
        if (pos + 2u > eff_len) {
          return COBOL_SERDE_ERR_CODEPAGE;
        }
        w2 = be ? (cobol_serde_u16_t)(((cobol_serde_u16_t)raw[pos] << 8) |
                                      raw[pos + 1u])
                : (cobol_serde_u16_t)(((cobol_serde_u16_t)raw[pos + 1u] << 8) |
                                      raw[pos]);
        if (w2 < 0xDC00u || w2 > 0xDFFFu) {
          return COBOL_SERDE_ERR_CODEPAGE;
        }
        pos += 2u;
        cp = 0x10000u + (((cobol_serde_u32_t)(w1 - 0xD800u)) << 10) +
             (cobol_serde_u32_t)(w2 - 0xDC00u);
      } else if (w1 >= 0xDC00u && w1 <= 0xDFFFu) {
        return COBOL_SERDE_ERR_CODEPAGE;
      } else {
        cp = (cobol_serde_u32_t)w1;
      }
      erc = cobol_serde_keep_err(erc, csrd_utf8_encode(cp, seq, &seq_n));
      if (req + seq_n <= (size_t)out_cap) {
        memcpy(out_utf8 + req, seq, seq_n);
      }
      req += seq_n;
    }
    *out_len = (cobol_serde_u32_t)req;
    return cobol_serde_keep_err(erc, (req > (size_t)out_cap)
                                         ? COBOL_SERDE_ERR_TRUNCATION
                                         : COBOL_SERDE_OK);
  }

  if (src_cp == COBOL_SERDE_CP_IBM037 || src_cp == COBOL_SERDE_CP_IBM1047 ||
      src_cp == COBOL_SERDE_CP_IBM500 || src_cp == COBOL_SERDE_CP_IBM1140) {
    cobol_serde_error_t erc = COBOL_SERDE_OK;
    if (trim_spaces) {
      while (eff_len > 0u &&
             (raw[eff_len - 1u] == 0x40u || raw[eff_len - 1u] == 0x00u)) {
        eff_len--;
      }
    }
    for (pos = 0u; pos < eff_len; pos++) {
      cobol_serde_u32_t cp = 0u;
      cobol_serde_u8_t seq[4];
      size_t seq_n = 0u;
      erc = cobol_serde_keep_err(
          erc, csrd_ebcdic_byte_to_uni(src_cp, raw[pos], &cp));
      erc = cobol_serde_keep_err(erc, csrd_utf8_encode(cp, seq, &seq_n));
      if (req + seq_n <= (size_t)out_cap) {
        memcpy(out_utf8 + req, seq, seq_n);
      }
      req += seq_n;
    }
    *out_len = (cobol_serde_u32_t)req;
    return cobol_serde_keep_err(erc, (req > (size_t)out_cap)
                                         ? COBOL_SERDE_ERR_TRUNCATION
                                         : COBOL_SERDE_OK);
  }

  if (src_cp == COBOL_SERDE_CP_UTF8 || src_cp == COBOL_SERDE_CP_ASCII) {
    cobol_serde_error_t vrc;
    if (trim_spaces) {
      eff_len = 0u;
      while (eff_len < (size_t)in_len && raw[eff_len] != 0u) {
        eff_len++;
      }
      while (eff_len > 0u && raw[eff_len - 1u] == 0x20u) {
        eff_len--;
      }
    }
    if (src_cp == COBOL_SERDE_CP_ASCII) {
      for (pos = 0u; pos < eff_len; pos++) {
        if (raw[pos] > 0x7Fu) {
          return COBOL_SERDE_ERR_CODEPAGE;
        }
        if (req < (size_t)out_cap) {
          out_utf8[req] = (char)raw[pos];
        }
        req++;
      }
      *out_len = (cobol_serde_u32_t)req;
      return (req > (size_t)out_cap) ? COBOL_SERDE_ERR_TRUNCATION
                                     : COBOL_SERDE_OK;
    }
    vrc = cobol_serde_utf8_validate(in_bytes, (cobol_serde_u32_t)eff_len);
    if (vrc != COBOL_SERDE_OK) {
      return vrc;
    }
    return cobol_serde_bytes_to_picx(in_bytes, (cobol_serde_u32_t)eff_len,
                                     out_utf8, out_cap, out_len);
  }

  return COBOL_SERDE_ERR_INVALID_ARG;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_transcode_from_utf8(const char *in_utf8, cobol_serde_u32_t in_len,
                                cobol_serde_codepage_t dst_cp, char *out_bytes,
                                cobol_serde_u32_t out_cap,
                                cobol_serde_u32_t *out_len) {
  size_t pos = 0u;
  size_t req = 0u;
  const cobol_serde_u8_t *raw = (const cobol_serde_u8_t *)in_utf8;
  cobol_serde_u8_t *dst = (cobol_serde_u8_t *)out_bytes;

  if (!out_len) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (!out_bytes && out_cap > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (!in_utf8 && in_len > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_len = 0u;

  if (dst_cp == COBOL_SERDE_CP_UTF8) {
    cobol_serde_error_t vrc = cobol_serde_utf8_validate(in_utf8, in_len);
    if (vrc != COBOL_SERDE_OK) {
      return vrc;
    }
    return cobol_serde_bytes_to_picx(in_utf8, in_len, out_bytes, out_cap,
                                     out_len);
  }

  if (dst_cp == COBOL_SERDE_CP_ASCII) {
    if (out_cap > 0u) {
      memset(dst, 0x20, (size_t)out_cap);
    }
    while (pos < (size_t)in_len) {
      cobol_serde_u32_t cp = 0u;
      cobol_serde_error_t rc = csrd_utf8_next(raw, (size_t)in_len, &pos, &cp);
      if (rc != COBOL_SERDE_OK) {
        return rc;
      }
      if (cp > 0x7Fu) {
        return COBOL_SERDE_ERR_CODEPAGE;
      }
      if (req < (size_t)out_cap) {
        dst[req] = (cobol_serde_u8_t)cp;
      }
      req++;
    }
    *out_len = (cobol_serde_u32_t)req;
    return (req > (size_t)out_cap) ? COBOL_SERDE_ERR_TRUNCATION
                                   : COBOL_SERDE_OK;
  }

  if (dst_cp == COBOL_SERDE_CP_UTF16BE || dst_cp == COBOL_SERDE_CP_UTF16LE) {
    int be = (dst_cp == COBOL_SERDE_CP_UTF16BE);
    size_t k;
    if ((out_cap & 1u) != 0u) {
      return COBOL_SERDE_ERR_INVALID_ARG;
    }
    for (k = 0u; k + 1u < (size_t)out_cap; k += 2u) {
      dst[k] = be ? 0x00u : 0x20u;
      dst[k + 1u] = be ? 0x20u : 0x00u;
    }
    while (pos < (size_t)in_len) {
      cobol_serde_u32_t cp = 0u;
      cobol_serde_error_t rc = csrd_utf8_next(raw, (size_t)in_len, &pos, &cp);
      if (rc != COBOL_SERDE_OK) {
        return rc;
      }
      if (cp < 0x10000u) {
        cobol_serde_u16_t w = (cobol_serde_u16_t)cp;
        if (req + 2u <= (size_t)out_cap) {
          dst[req] =
              be ? (cobol_serde_u8_t)(w >> 8) : (cobol_serde_u8_t)(w & 0xFFu);
          dst[req + 1u] =
              be ? (cobol_serde_u8_t)(w & 0xFFu) : (cobol_serde_u8_t)(w >> 8);
        }
        req += 2u;
      } else {
        cobol_serde_u32_t adj = cp - 0x10000u;
        cobol_serde_u16_t hi = (cobol_serde_u16_t)(0xD800u + (adj >> 10));
        cobol_serde_u16_t lo = (cobol_serde_u16_t)(0xDC00u + (adj & 0x3FFu));
        if (req + 4u <= (size_t)out_cap) {
          dst[req] =
              be ? (cobol_serde_u8_t)(hi >> 8) : (cobol_serde_u8_t)(hi & 0xFFu);
          dst[req + 1u] =
              be ? (cobol_serde_u8_t)(hi & 0xFFu) : (cobol_serde_u8_t)(hi >> 8);
          dst[req + 2u] =
              be ? (cobol_serde_u8_t)(lo >> 8) : (cobol_serde_u8_t)(lo & 0xFFu);
          dst[req + 3u] =
              be ? (cobol_serde_u8_t)(lo & 0xFFu) : (cobol_serde_u8_t)(lo >> 8);
        }
        req += 4u;
      }
    }
    *out_len = (cobol_serde_u32_t)req;
    return (req > (size_t)out_cap) ? COBOL_SERDE_ERR_TRUNCATION
                                   : COBOL_SERDE_OK;
  }

  if (dst_cp == COBOL_SERDE_CP_IBM037 || dst_cp == COBOL_SERDE_CP_IBM1047 ||
      dst_cp == COBOL_SERDE_CP_IBM500 || dst_cp == COBOL_SERDE_CP_IBM1140) {
    if (out_cap > 0u) {
      memset(dst, 0x40, (size_t)out_cap);
    }
    while (pos < (size_t)in_len) {
      cobol_serde_u32_t cp = 0u;
      cobol_serde_u8_t eb = 0x40u;
      cobol_serde_error_t rc = csrd_utf8_next(raw, (size_t)in_len, &pos, &cp);
      if (rc == COBOL_SERDE_OK) {
        rc = csrd_uni_to_ebcdic_byte(dst_cp, cp, &eb);
      }
      if (rc != COBOL_SERDE_OK) {
        return rc;
      }
      if (req < (size_t)out_cap) {
        dst[req] = eb;
      }
      req++;
    }
    *out_len = (cobol_serde_u32_t)req;
    return (req > (size_t)out_cap) ? COBOL_SERDE_ERR_TRUNCATION
                                   : COBOL_SERDE_OK;
  }

  return COBOL_SERDE_ERR_INVALID_ARG;
}

/**
 * @brief Converts an ASCII character to lowercase.
 *
 * @param[in] ch Input character.
 * @param[out] out_ch Receives lowercase ASCII character.
 * @return Always `COBOL_SERDE_OK`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_ascii_tolower(char ch, char *out_ch) {
  *out_ch = (ch >= 'A' && ch <= 'Z') ? (char)(ch + ('a' - 'A')) : ch;
  return COBOL_SERDE_OK;
}

/**
 * @brief Converts an ASCII character to uppercase.
 *
 * @param[in] ch Input character.
 * @param[out] out_ch Receives uppercase ASCII character.
 * @return Always `COBOL_SERDE_OK`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_ascii_toupper(char ch, char *out_ch) {
  *out_ch = (ch >= 'a' && ch <= 'z') ? (char)(ch - ('a' - 'A')) : ch;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_convert_case(const char *in_ident, cobol_serde_u32_t in_len,
                         cobol_serde_case_style_t style, char *out_buf,
                         cobol_serde_u32_t buf_cap,
                         cobol_serde_u32_t *out_len) {
  size_t eff = (size_t)in_len;
  size_t i;
  size_t wlen = 0u;
  int word_idx = 0;
  int at_word_start = 1;
  char *tmp = NULL;
  cobol_serde_error_t rc;

  if (!out_len) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (!out_buf && buf_cap > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (!in_ident && in_len > 0u) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  while (eff > 0u &&
         (in_ident[eff - 1u] == ' ' || in_ident[eff - 1u] == '\0')) {
    eff--;
  }
  if ((int)style < (int)COBOL_SERDE_CASE_PRESERVE ||
      (int)style > (int)COBOL_SERDE_CASE_COBOL_HYPHEN) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  if (style == COBOL_SERDE_CASE_PRESERVE) {
    return cobol_serde_bytes_to_picx(in_ident, (cobol_serde_u32_t)eff, out_buf,
                                     buf_cap, out_len);
  }

  rc = csrd_malloc(eff * 2u + 2u, (void **)&tmp);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }

  for (i = 0u; i < eff; i++) {
    char c = in_ident[i];
    if (c == '-' || c == '_' || c == ' ') {
      at_word_start = 1;
      continue;
    }
    if (i > 0u && (c >= 'A' && c <= 'Z') &&
        (in_ident[i - 1u] >= 'a' && in_ident[i - 1u] <= 'z')) {
      at_word_start = 1;
    }
    if (at_word_start && word_idx > 0) {
      if (style == COBOL_SERDE_CASE_SNAKE ||
          style == COBOL_SERDE_CASE_SCREAMING_SNAKE) {
        tmp[wlen++] = '_';
      } else if (style == COBOL_SERDE_CASE_KEBAB ||
                 style == COBOL_SERDE_CASE_COBOL_HYPHEN) {
        tmp[wlen++] = '-';
      }
    }
    if (style == COBOL_SERDE_CASE_SCREAMING_SNAKE ||
        style == COBOL_SERDE_CASE_COBOL_HYPHEN) {
      rc = csrd_ascii_toupper(c, &tmp[wlen++]);
    } else if (style == COBOL_SERDE_CASE_PASCAL ||
               (style == COBOL_SERDE_CASE_CAMEL && at_word_start &&
                word_idx > 0)) {
      if (at_word_start) {
        rc = csrd_ascii_toupper(c, &tmp[wlen++]);
      } else {
        rc = csrd_ascii_tolower(c, &tmp[wlen++]);
      }
    } else {
      rc = csrd_ascii_tolower(c, &tmp[wlen++]);
    }
    if (at_word_start) {
      word_idx++;
      at_word_start = 0;
    }
  }
  rc = cobol_serde_keep_err(
      rc, cobol_serde_bytes_to_picx(tmp, (cobol_serde_u32_t)wlen, out_buf,
                                    buf_cap, out_len));
  return cobol_serde_keep_err(rc, csrd_free(tmp));
}

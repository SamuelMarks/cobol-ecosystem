/**
 * @file cobol_serde_decimal.c
 * @brief Lossless 38-digit base-10 fixed-point decimal arithmetic, rounding,
 * `COMP-3` BCD, Zoned Decimal (ASCII & EBCDIC), and `COMP`/`COMP-5` binary
 * integer wire codecs.
 * @ingroup cobol_serde_internal
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <string.h>
/* clang-format on */

/**
 * @brief Normalizes `dec` by collapsing `-0` to `+0` and computing `precision`.
 *
 * @param[in,out] dec Decimal value to normalize in place.
 * @return Always `COBOL_SERDE_OK`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_dec_normalize(cobol_serde_decimal_t *dec) {
  int top = COBOL_SERDE_DECIMAL_MAX_DIGITS - 1;
  while (top > (int)dec->scale && dec->digits[top] == 0u) {
    top--;
  }
  dec->precision = (cobol_serde_u8_t)(top + 1);
  dec->flags = 0u;
  dec->reserved[0] = 0u;
  dec->reserved[1] = 0u;
  {
    int all_zero = 1;
    int i;
    for (i = 0; i < COBOL_SERDE_DECIMAL_MAX_DIGITS; i++) {
      if (dec->digits[i] != 0u) {
        all_zero = 0;
        break;
      }
    }
    if (all_zero) {
      dec->sign = 0u;
    }
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_decimal_from_str(const char *str, cobol_serde_u32_t len,
                             cobol_serde_decimal_t *out_dec) {
  size_t s = 0u;
  size_t e = (size_t)len;
  size_t i;
  cobol_serde_u8_t raw_digs[80];
  size_t n_int = 0u;
  size_t n_frac = 0u;
  int seen_dot = 0;
  int seen_digit = 0;
  cobol_serde_u8_t sign = 0u;

  if (!out_dec || (!str && len > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  memset(out_dec, 0, sizeof(*out_dec));

  while (s < e && (str[s] == ' ' || str[s] == '\t')) {
    s++;
  }
  while (e > s &&
         (str[e - 1u] == ' ' || str[e - 1u] == '\t' || str[e - 1u] == '\0')) {
    e--;
  }
  if (s >= e) {
    return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
  }
  if (str[s] == '+' || str[s] == '-') {
    sign = (str[s] == '-') ? 1u : 0u;
    s++;
  }
  while (s < e && str[s] == '0' &&
         (s + 1u < e && str[s + 1u] >= '0' && str[s + 1u] <= '9')) {
    seen_digit = 1;
    s++;
  }
  for (i = s; i < e; i++) {
    char c = str[i];
    if (c == '.') {
      if (seen_dot) {
        return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
      }
      seen_dot = 1;
      continue;
    }
    if (c < '0' || c > '9') {
      return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
    }
    seen_digit = 1;
    if (!seen_dot) {
      if (n_int + n_frac >= (size_t)COBOL_SERDE_DECIMAL_MAX_DIGITS) {
        return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
      }
      raw_digs[n_int++] = (cobol_serde_u8_t)(c - '0');
    } else {
      if (n_int + n_frac >= (size_t)COBOL_SERDE_DECIMAL_MAX_DIGITS) {
        return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
      }
      raw_digs[n_int + n_frac] = (cobol_serde_u8_t)(c - '0');
      n_frac++;
    }
  }
  if (!seen_digit) {
    return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
  }
  out_dec->sign = sign;
  out_dec->scale = (cobol_serde_u8_t)n_frac;
  {
    size_t total = n_int + n_frac;
    size_t k;
    for (k = 0u; k < total; k++) {
      out_dec->digits[k] = raw_digs[total - 1u - k];
    }
  }
  return csrd_dec_normalize(out_dec);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_decimal_to_str(const cobol_serde_decimal_t *dec, char *out_buf,
                           cobol_serde_u32_t buf_cap,
                           cobol_serde_u32_t *out_len) {
  char tmp[48];
  size_t pos = 0u;
  int top;
  int i;

  if (!dec || !out_len || (!out_buf && buf_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (dec->scale > COBOL_SERDE_DECIMAL_MAX_DIGITS ||
      dec->precision > COBOL_SERDE_DECIMAL_MAX_DIGITS) {
    return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
  }

  top = COBOL_SERDE_DECIMAL_MAX_DIGITS - 1;
  while (top > (int)dec->scale && dec->digits[top] == 0u) {
    top--;
  }
  if (dec->sign != 0u) {
    int nz = 0;
    for (i = 0; i <= top; i++) {
      if (dec->digits[i] != 0u) {
        nz = 1;
        break;
      }
    }
    if (nz) {
      tmp[pos++] = '-';
    }
  }
  for (i = top; i >= (int)dec->scale; i--) {
    tmp[pos++] = (char)('0' + dec->digits[i]);
  }
  if (dec->scale > 0u) {
    tmp[pos++] = '.';
    for (i = (int)dec->scale - 1; i >= 0; i--) {
      tmp[pos++] = (char)('0' + dec->digits[i]);
    }
  }
  return cobol_serde_bytes_to_picx(tmp, (cobol_serde_u32_t)pos, out_buf,
                                   buf_cap, out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_decimal_from_i64(cobol_serde_i64_t val, cobol_serde_u32_t scale,
                             cobol_serde_decimal_t *out_dec) {
  cobol_serde_u64_t mag;
  size_t idx;
  if (!out_dec) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (scale >= (cobol_serde_u32_t)COBOL_SERDE_DECIMAL_MAX_DIGITS) {
    return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
  }
  memset(out_dec, 0, sizeof(*out_dec));
  out_dec->scale = (cobol_serde_u8_t)scale;
  if (val < 0) {
    out_dec->sign = 1u;
    mag = (cobol_serde_u64_t)(~(cobol_serde_u64_t)val) + 1u;
  } else {
    mag = (cobol_serde_u64_t)val;
  }
  idx = (size_t)scale;
  while (mag > 0u) {
    if (idx >= (size_t)COBOL_SERDE_DECIMAL_MAX_DIGITS) {
      return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
    }
    out_dec->digits[idx++] = (cobol_serde_u8_t)(mag % 10u);
    mag /= 10u;
  }
  return csrd_dec_normalize(out_dec);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_decimal_rescale(const cobol_serde_decimal_t *in_dec,
                            cobol_serde_u32_t new_scale,
                            cobol_serde_round_mode_t rmode,
                            cobol_serde_decimal_t *out_dec) {
  cobol_serde_decimal_t work;
  int i;

  if (!in_dec || !out_dec) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (new_scale > (cobol_serde_u32_t)COBOL_SERDE_DECIMAL_MAX_DIGITS ||
      in_dec->scale > COBOL_SERDE_DECIMAL_MAX_DIGITS) {
    return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
  }
  if ((int)rmode < (int)COBOL_SERDE_ROUND_TRUNCATE ||
      (int)rmode > (int)COBOL_SERDE_ROUND_ERROR_IF_INEXACT) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  work = *in_dec;

  if (new_scale > (cobol_serde_u32_t)work.scale) {
    int shift = (int)new_scale - (int)work.scale;
    for (i = COBOL_SERDE_DECIMAL_MAX_DIGITS - 1;
         i >= COBOL_SERDE_DECIMAL_MAX_DIGITS - shift; i--) {
      if (work.digits[i] != 0u) {
        return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
      }
    }
    for (i = COBOL_SERDE_DECIMAL_MAX_DIGITS - 1; i >= shift; i--) {
      work.digits[i] = work.digits[i - shift];
    }
    for (i = 0; i < shift; i++) {
      work.digits[i] = 0u;
    }
    work.scale = (cobol_serde_u8_t)new_scale;
  } else if (new_scale < (cobol_serde_u32_t)work.scale) {
    int drop = (int)work.scale - (int)new_scale;
    cobol_serde_u8_t top_discard = work.digits[drop - 1];
    int sticky = 0;
    int inc = 0;
    for (i = 0; i < drop - 1; i++) {
      if (work.digits[i] != 0u) {
        sticky = 1;
        break;
      }
    }
    if (rmode == COBOL_SERDE_ROUND_ERROR_IF_INEXACT &&
        (top_discard != 0u || sticky)) {
      return COBOL_SERDE_ERR_DECIMAL_INEXACT;
    }
    for (i = 0; i < COBOL_SERDE_DECIMAL_MAX_DIGITS - drop; i++) {
      work.digits[i] = work.digits[i + drop];
    }
    for (i = COBOL_SERDE_DECIMAL_MAX_DIGITS - drop;
         i < COBOL_SERDE_DECIMAL_MAX_DIGITS; i++) {
      work.digits[i] = 0u;
    }
    work.scale = (cobol_serde_u8_t)new_scale;
    if (rmode == COBOL_SERDE_ROUND_HALF_UP) {
      inc = (top_discard >= 5u) ? 1 : 0;
    } else if (rmode == COBOL_SERDE_ROUND_HALF_EVEN) {
      if (top_discard > 5u || (top_discard == 5u && sticky)) {
        inc = 1;
      } else if (top_discard == 5u && (work.digits[0] & 1u) != 0u) {
        inc = 1;
      }
    }
    if (inc) {
      i = 0;
      while (work.digits[i] == 9u) {
        work.digits[i] = 0u;
        i++;
      }
      work.digits[i] = (cobol_serde_u8_t)(work.digits[i] + 1u);
    }
  }
  *out_dec = work;
  return csrd_dec_normalize(out_dec);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_decimal_to_i64(const cobol_serde_decimal_t *dec,
                           cobol_serde_round_mode_t rmode,
                           cobol_serde_i64_t *out_val) {
  cobol_serde_decimal_t scaled;
  cobol_serde_u64_t acc = 0u;
  cobol_serde_u64_t limit;
  cobol_serde_error_t rc;
  int i;

  if (!dec || !out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = cobol_serde_decimal_rescale(dec, 0u, rmode, &scaled);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  limit = (scaled.sign != 0u) ? ((cobol_serde_u64_t)1u << 63)
                              : (((cobol_serde_u64_t)1u << 63) - 1u);
  for (i = COBOL_SERDE_DECIMAL_MAX_DIGITS - 1; i >= 0; i--) {
    cobol_serde_u8_t d = scaled.digits[i];
    if (acc > (limit - (cobol_serde_u64_t)d) / 10u) {
      return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
    }
    acc = acc * 10u + (cobol_serde_u64_t)d;
  }
  if (scaled.sign != 0u) {
    if (acc == ((cobol_serde_u64_t)1u << 63)) {
      *out_val = -(cobol_serde_i64_t)(((cobol_serde_u64_t)1u << 63) - 1u) - 1;
    } else {
      *out_val = -(cobol_serde_i64_t)acc;
    }
  } else {
    *out_val = (cobol_serde_i64_t)acc;
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_decimal_cmp(const cobol_serde_decimal_t *a,
                        const cobol_serde_decimal_t *b,
                        cobol_serde_i32_t *out_cmp) {
  cobol_serde_u8_t max_sc;
  int ia_top;
  int ib_top;
  int k;

  if (!a || !b || !out_cmp) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (a->sign != b->sign) {
    *out_cmp = (a->sign != 0u) ? -1 : 1;
    return COBOL_SERDE_OK;
  }
  ia_top = COBOL_SERDE_DECIMAL_MAX_DIGITS - 1 - (int)a->scale;
  ib_top = COBOL_SERDE_DECIMAL_MAX_DIGITS - 1 - (int)b->scale;
  max_sc = (a->scale > b->scale) ? a->scale : b->scale;
  {
    int max_int = (ia_top > ib_top) ? ia_top : ib_top;
    int mag_cmp = 0;
    for (k = max_int; k >= -(int)max_sc; k--) {
      int idx_a = k + (int)a->scale;
      int idx_b = k + (int)b->scale;
      cobol_serde_u8_t da =
          (idx_a >= 0 && idx_a < COBOL_SERDE_DECIMAL_MAX_DIGITS)
              ? a->digits[idx_a]
              : 0u;
      cobol_serde_u8_t db =
          (idx_b >= 0 && idx_b < COBOL_SERDE_DECIMAL_MAX_DIGITS)
              ? b->digits[idx_b]
              : 0u;
      if (da != db) {
        mag_cmp = (da < db) ? -1 : 1;
        break;
      }
    }
    *out_cmp = (a->sign != 0u) ? -mag_cmp : mag_cmp;
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_comp3_pack(const cobol_serde_decimal_t *dec,
                       cobol_serde_u32_t total_digits, cobol_serde_u32_t scale,
                       cobol_serde_i32_t is_signed,
                       cobol_serde_round_mode_t rmode,
                       cobol_serde_u8_t *out_bcd, cobol_serde_u32_t bcd_cap,
                       cobol_serde_u32_t *out_bytes) {
  cobol_serde_decimal_t scaled;
  cobol_serde_u32_t req_bytes;
  cobol_serde_u32_t total_nibbles;
  cobol_serde_u8_t sign_nib;
  cobol_serde_error_t rc;
  int i;

  if (!dec || !out_bytes || (!out_bcd && bcd_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (total_digits < 1u || total_digits > COBOL_SERDE_DECIMAL_MAX_DIGITS ||
      scale > total_digits) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  rc = cobol_serde_decimal_rescale(dec, scale, rmode, &scaled);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!is_signed && scaled.sign != 0u) {
    return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
  }
  for (i = (int)total_digits; i < COBOL_SERDE_DECIMAL_MAX_DIGITS; i++) {
    if (scaled.digits[i] != 0u) {
      return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
    }
  }
  req_bytes = ((cobol_serde_u32_t)total_digits / 2u) + 1u;
  *out_bytes = req_bytes;
  if (bcd_cap < req_bytes) {
    return COBOL_SERDE_ERR_BUFFER_TOO_SMALL;
  }
  memset(out_bcd, 0, (size_t)req_bytes);
  total_nibbles = req_bytes * 2u;
  sign_nib = is_signed ? ((scaled.sign != 0u) ? 0x0Du : 0x0Cu) : 0x0Fu;

  out_bcd[req_bytes - 1u] = sign_nib;
  for (i = 0; i < (int)total_digits; i++) {
    cobol_serde_u32_t nib_pos = total_nibbles - 2u - (cobol_serde_u32_t)i;
    cobol_serde_u32_t byte_idx = nib_pos / 2u;
    if ((nib_pos & 1u) == 0u) {
      out_bcd[byte_idx] |= (cobol_serde_u8_t)(scaled.digits[i] << 4);
    } else {
      out_bcd[byte_idx] |= scaled.digits[i];
    }
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_comp3_unpack(const cobol_serde_u8_t *bcd, cobol_serde_u32_t bcd_len,
                         cobol_serde_u32_t scale,
                         cobol_serde_decimal_t *out_dec) {
  cobol_serde_u32_t total_digs;
  cobol_serde_u8_t sign_nib;
  cobol_serde_u32_t i;

  if (!bcd || !out_dec) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (bcd_len < 1u || bcd_len > 20u ||
      scale > (cobol_serde_u32_t)COBOL_SERDE_DECIMAL_MAX_DIGITS) {
    return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
  }
  total_digs = bcd_len * 2u - 1u;
  if (total_digs > (cobol_serde_u32_t)COBOL_SERDE_DECIMAL_MAX_DIGITS &&
      (bcd[0] >> 4) != 0u) {
    return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
  }
  memset(out_dec, 0, sizeof(*out_dec));
  sign_nib = (cobol_serde_u8_t)(bcd[bcd_len - 1u] & 0x0Fu);
  if (sign_nib == 0x0Du || sign_nib == 0x0Bu) {
    out_dec->sign = 1u;
  } else if (sign_nib == 0x0Cu || sign_nib == 0x0Fu || sign_nib == 0x0Au ||
             sign_nib == 0x0Eu) {
    out_dec->sign = 0u;
  } else {
    return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
  }
  out_dec->scale = (cobol_serde_u8_t)scale;

  for (i = 0u; i < total_digs; i++) {
    cobol_serde_u32_t nib_pos = total_digs - 1u - i;
    cobol_serde_u8_t b = bcd[nib_pos / 2u];
    cobol_serde_u8_t d = ((nib_pos & 1u) == 0u) ? (cobol_serde_u8_t)(b >> 4)
                                                : (cobol_serde_u8_t)(b & 0x0Fu);
    if (d > 9u) {
      return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
    }
    if (i < (cobol_serde_u32_t)COBOL_SERDE_DECIMAL_MAX_DIGITS) {
      out_dec->digits[i] = d;
    }
  }
  return csrd_dec_normalize(out_dec);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_zoned_pack(const cobol_serde_decimal_t *dec,
                       cobol_serde_u32_t total_digits, cobol_serde_u32_t scale,
                       cobol_serde_i32_t is_signed, cobol_serde_i32_t sign_mode,
                       cobol_serde_codepage_t cp,
                       cobol_serde_round_mode_t rmode,
                       cobol_serde_u8_t *out_zoned, cobol_serde_u32_t zoned_cap,
                       cobol_serde_u32_t *out_bytes) {
  cobol_serde_decimal_t scaled;
  int ebcdic = (cp == COBOL_SERDE_CP_IBM037 || cp == COBOL_SERDE_CP_IBM1047 ||
                cp == COBOL_SERDE_CP_IBM500 || cp == COBOL_SERDE_CP_IBM1140);
  int sep = is_signed && (sign_mode == 2 || sign_mode == 3);
  cobol_serde_u32_t req = (cobol_serde_u32_t)total_digits + (sep ? 1u : 0u);
  cobol_serde_error_t rc;
  int i;

  if (!dec || !out_bytes || (!out_zoned && zoned_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (total_digits < 1u || total_digits > COBOL_SERDE_DECIMAL_MAX_DIGITS ||
      scale > total_digits || sign_mode < 0 || sign_mode > 3) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  rc = cobol_serde_decimal_rescale(dec, scale, rmode, &scaled);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!is_signed && scaled.sign != 0u) {
    return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
  }
  for (i = (int)total_digits; i < COBOL_SERDE_DECIMAL_MAX_DIGITS; i++) {
    if (scaled.digits[i] != 0u) {
      return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
    }
  }
  *out_bytes = req;
  if (zoned_cap < req) {
    return COBOL_SERDE_ERR_BUFFER_TOO_SMALL;
  }

  {
    size_t dig_off = (sep && sign_mode == 3) ? 1u : 0u;
    for (i = 0; i < (int)total_digits; i++) {
      cobol_serde_u8_t d = scaled.digits[(int)total_digits - 1 - i];
      out_zoned[dig_off + (size_t)i] =
          ebcdic ? (cobol_serde_u8_t)(0xF0u | d) : (cobol_serde_u8_t)('0' + d);
    }
    if (sep) {
      size_t sidx = (sign_mode == 3) ? 0u : (size_t)total_digits;
      out_zoned[sidx] = ebcdic ? ((scaled.sign != 0u) ? 0x60u : 0x4Eu)
                               : ((scaled.sign != 0u) ? (cobol_serde_u8_t)'-'
                                                      : (cobol_serde_u8_t)'+');
    } else if (is_signed) {
      size_t oidx = (sign_mode == 1) ? 0u : ((size_t)total_digits - 1u);
      cobol_serde_u8_t d = (sign_mode == 1)
                               ? scaled.digits[(int)total_digits - 1]
                               : scaled.digits[0];
      if (ebcdic) {
        out_zoned[oidx] = (scaled.sign != 0u) ? (cobol_serde_u8_t)(0xD0u | d)
                                              : (cobol_serde_u8_t)(0xC0u | d);
      } else {
        if (scaled.sign != 0u) {
          out_zoned[oidx] = (d == 0u) ? (cobol_serde_u8_t)'}'
                                      : (cobol_serde_u8_t)('J' + d - 1u);
        } else {
          out_zoned[oidx] = (d == 0u) ? (cobol_serde_u8_t)'{'
                                      : (cobol_serde_u8_t)('A' + d - 1u);
        }
      }
    }
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_zoned_unpack(const cobol_serde_u8_t *zoned,
                         cobol_serde_u32_t zoned_len, cobol_serde_u32_t scale,
                         cobol_serde_i32_t is_signed,
                         cobol_serde_i32_t sign_mode, cobol_serde_codepage_t cp,
                         cobol_serde_decimal_t *out_dec) {
  int ebcdic = (cp == COBOL_SERDE_CP_IBM037 || cp == COBOL_SERDE_CP_IBM1047 ||
                cp == COBOL_SERDE_CP_IBM500 || cp == COBOL_SERDE_CP_IBM1140);
  int sep = is_signed && (sign_mode == 2 || sign_mode == 3);
  size_t n_digs;
  size_t dig_off = 0u;
  size_t i;

  if (!zoned || !out_dec) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (zoned_len < (sep ? 2u : 1u) || sign_mode < 0 || sign_mode > 3) {
    return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
  }
  n_digs = (size_t)zoned_len - (sep ? 1u : 0u);
  if (n_digs > (size_t)COBOL_SERDE_DECIMAL_MAX_DIGITS ||
      (size_t)scale > n_digs) {
    return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
  }
  memset(out_dec, 0, sizeof(*out_dec));
  out_dec->scale = (cobol_serde_u8_t)scale;

  if (sep) {
    cobol_serde_u8_t sb = (sign_mode == 3) ? zoned[0] : zoned[zoned_len - 1u];
    dig_off = (sign_mode == 3) ? 1u : 0u;
    if (ebcdic) {
      if (sb == 0x60u) {
        out_dec->sign = 1u;
      } else if (sb == 0x4Eu || sb == 0x40u) {
        out_dec->sign = 0u;
      } else {
        return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
      }
    } else {
      if (sb == (cobol_serde_u8_t)'-') {
        out_dec->sign = 1u;
      } else if (sb == (cobol_serde_u8_t)'+' || sb == (cobol_serde_u8_t)' ') {
        out_dec->sign = 0u;
      } else {
        return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
      }
    }
  }

  for (i = 0u; i < n_digs; i++) {
    cobol_serde_u8_t b = zoned[dig_off + i];
    cobol_serde_u8_t d;
    int is_ovp_pos =
        !sep && is_signed &&
        ((sign_mode == 1 && i == 0u) || (sign_mode == 0 && i == n_digs - 1u));
    if (ebcdic) {
      cobol_serde_u8_t zone = (cobol_serde_u8_t)(b >> 4);
      d = (cobol_serde_u8_t)(b & 0x0Fu);
      if (d > 9u) {
        return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
      }
      if (zone == 0x0Du || zone == 0x0Bu) {
        if (!is_ovp_pos) {
          return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
        }
        out_dec->sign = 1u;
      } else if (zone != 0x0Fu && zone != 0x0Cu && zone != 0x0Au &&
                 zone != 0x0Eu) {
        return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
      }
    } else {
      if (b >= (cobol_serde_u8_t)'0' && b <= (cobol_serde_u8_t)'9') {
        d = (cobol_serde_u8_t)(b - (cobol_serde_u8_t)'0');
      } else if (is_ovp_pos && b == (cobol_serde_u8_t)'{') {
        d = 0u;
      } else if (is_ovp_pos && b >= (cobol_serde_u8_t)'A' &&
                 b <= (cobol_serde_u8_t)'I') {
        d = (cobol_serde_u8_t)(b - (cobol_serde_u8_t)'A' + 1u);
      } else if (is_ovp_pos &&
                 (b == (cobol_serde_u8_t)'}' || b == (cobol_serde_u8_t)'!')) {
        d = 0u;
        out_dec->sign = 1u;
      } else if (is_ovp_pos && b >= (cobol_serde_u8_t)'J' &&
                 b <= (cobol_serde_u8_t)'R') {
        d = (cobol_serde_u8_t)(b - (cobol_serde_u8_t)'J' + 1u);
        out_dec->sign = 1u;
      } else if (is_ovp_pos && b >= (cobol_serde_u8_t)'p' &&
                 b <= (cobol_serde_u8_t)'y') {
        d = (cobol_serde_u8_t)(b - (cobol_serde_u8_t)'p');
        out_dec->sign = 1u;
      } else {
        return COBOL_SERDE_ERR_DECIMAL_SYNTAX;
      }
    }
    out_dec->digits[n_digs - 1u - i] = d;
  }
  return csrd_dec_normalize(out_dec);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_comp_pack_i64(cobol_serde_i64_t val, cobol_serde_u32_t byte_width,
                          cobol_serde_i32_t is_signed,
                          cobol_serde_i32_t big_endian,
                          cobol_serde_u8_t *out_bytes) {
  cobol_serde_u64_t uval = (cobol_serde_u64_t)val;
  cobol_serde_u32_t i;

  if (!out_bytes) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (byte_width != 1u && byte_width != 2u && byte_width != 4u &&
      byte_width != 8u) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  if (!is_signed && val < 0) {
    return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
  }
  if (byte_width < 8u) {
    if (is_signed) {
      cobol_serde_i64_t min_v =
          -((cobol_serde_i64_t)1 << (byte_width * 8u - 1u));
      cobol_serde_i64_t max_v =
          ((cobol_serde_i64_t)1 << (byte_width * 8u - 1u)) - 1;
      if (val < min_v || val > max_v) {
        return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
      }
    } else {
      cobol_serde_u64_t max_u =
          ((cobol_serde_u64_t)1u << (byte_width * 8u)) - 1u;
      if (uval > max_u) {
        return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
      }
    }
  }
  for (i = 0u; i < byte_width; i++) {
    cobol_serde_u32_t shift =
        big_endian ? ((byte_width - 1u - i) * 8u) : (i * 8u);
    out_bytes[i] = (cobol_serde_u8_t)((uval >> shift) & 0xFFu);
  }
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_comp_unpack_i64(const cobol_serde_u8_t *bytes,
                            cobol_serde_u32_t byte_width,
                            cobol_serde_i32_t is_signed,
                            cobol_serde_i32_t big_endian,
                            cobol_serde_i64_t *out_val) {
  cobol_serde_u64_t uval = 0u;
  cobol_serde_u32_t i;

  if (!bytes || !out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (byte_width != 1u && byte_width != 2u && byte_width != 4u &&
      byte_width != 8u) {
    return COBOL_SERDE_ERR_INVALID_ARG;
  }
  for (i = 0u; i < byte_width; i++) {
    cobol_serde_u32_t shift =
        big_endian ? ((byte_width - 1u - i) * 8u) : (i * 8u);
    uval |= ((cobol_serde_u64_t)bytes[i]) << shift;
  }
  if (is_signed && byte_width < 8u) {
    cobol_serde_u64_t sign_bit = (cobol_serde_u64_t)1u
                                 << (byte_width * 8u - 1u);
    if ((uval & sign_bit) != 0u) {
      uval |= (~(cobol_serde_u64_t)0u) << (byte_width * 8u);
    }
  } else if (!is_signed && byte_width == 8u &&
             (uval & ((cobol_serde_u64_t)1u << 63)) != 0u) {
    return COBOL_SERDE_ERR_NUMERIC_OVERFLOW;
  }
  *out_val = (cobol_serde_i64_t)uval;
  return COBOL_SERDE_OK;
}

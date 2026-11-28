/**
 * @file cobol_serde_enum.c
 * @brief Module I — Imperative and Copybook level-88 Enum descriptors, wire
 * string / alias / `@cdd(other)` serde, raw COBOL field level-88 codecs, and
 * enum array <-> JSON serialization.
 * @ingroup cobol_serde_ffi
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <stdio.h>
#include <string.h>
/* clang-format on */

/**
 * @brief Validates a `cobol_serde_enum_t` handle's pointer and magic tag.
 *
 * @param[in] enm Enum handle to inspect.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_HANDLE`, or
 * `STALE_HANDLE`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_enum_check(const cobol_serde_enum_t *enm) {
  if (!enm) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (enm->magic == CSRD_FREED_MAGIC) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  if (enm->magic != COBOL_SERDE_MAGIC_ENUM) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  return COBOL_SERDE_OK;
}

/**
 * @brief Compares two C strings (`case_sensitive` or ASCII case-insensitive).
 *
 * @param[in] a First NUL-terminated string.
 * @param[in] b Second NUL-terminated string.
 * @param[in] case_sensitive Non-zero for exact match, `0` for case-insensitive.
 * @param[out] out_eq Receives `1` if equal, `0` otherwise.
 * @return Always `COBOL_SERDE_OK`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_str_match(const char *a, const char *b, cobol_serde_i32_t case_sensitive,
               int *out_eq) {
  if (case_sensitive) {
    *out_eq = (strcmp(a, b) == 0) ? 1 : 0;
    return COBOL_SERDE_OK;
  }
  while (*a != '\0' && *b != '\0') {
    char ca = (*a >= 'A' && *a <= 'Z') ? (char)(*a + ('a' - 'A')) : *a;
    char cb = (*b >= 'A' && *b <= 'Z') ? (char)(*b + ('a' - 'A')) : *b;
    if (ca != cb) {
      *out_eq = 0;
      return COBOL_SERDE_OK;
    }
    a++;
    b++;
  }
  *out_eq = (*a == '\0' && *b == '\0') ? 1 : 0;
  return COBOL_SERDE_OK;
}

/**
 * @brief Rebuilds the synchronized `c_cdd` `cdd_enum_info` mirror on `enm`.
 *
 * @param[in,out] enm Enum descriptor handle.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_MEMORY`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_enum_sync_cdd(cobol_serde_enum_t *enm) {
  struct cdd_enum_variant_info *vars = NULL;
  size_t i;
  cobol_serde_error_t rc =
      csrd_calloc(enm->n_entries, sizeof(*vars), (void **)&vars);

  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_free(enm->cdd_variants);
  enm->cdd_variants = vars;
  enm->cdd_ei.name = enm->name;
  enm->cdd_ei.variants = vars;
  enm->cdd_ei.n_variants = enm->n_entries;
  enm->cdd_ei.other_idx = -1;

  for (i = 0u; i < enm->n_entries; i++) {
    vars[i].name = enm->entries[i].cobol_name;
    vars[i].wire_name = enm->entries[i].wire_name;
    vars[i].value = (int)enm->entries[i].int_val;
    vars[i].skip = 0;
    vars[i].is_other = (int)enm->entries[i].is_other;
    vars[i].aliases = (const char *const *)enm->entries[i].aliases;
    vars[i].n_aliases = enm->entries[i].n_aliases;
    if (enm->entries[i].is_other) {
      enm->cdd_ei.other_idx = (int)i;
    }
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_new(const char *name, cobol_serde_u32_t name_len,
                     cobol_serde_i32_t case_sensitive,
                     cobol_serde_enum_t **out_enum) {
  cobol_serde_enum_t *h = NULL;
  cobol_serde_error_t rc;
  if (!out_enum || !name || name_len == 0u) {
    return (!out_enum || !name) ? COBOL_SERDE_ERR_NULL_POINTER
                                : COBOL_SERDE_ERR_INVALID_ARG;
  }
  *out_enum = NULL;
  rc = csrd_calloc(1u, sizeof(*h), (void **)&h);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_picx_to_cstr(name, name_len, 1, &h->name);
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, csrd_free(h));
  }
  h->magic = COBOL_SERDE_MAGIC_ENUM;
  rc = csrd_next_generation(&h->generation);
  h->case_sensitive = case_sensitive ? 1 : 0;
  h->field_kind = COBOL_SERDE_SCALAR_I32;
  h->cdd_ei.name = h->name;
  h->cdd_ei.other_idx = -1;
  *out_enum = h;
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_add_variant(cobol_serde_enum_t *enm, const char *cobol_name,
                             cobol_serde_u32_t cname_len, const char *wire_str,
                             cobol_serde_u32_t wire_len,
                             cobol_serde_i32_t int_val,
                             cobol_serde_i32_t is_other_fallback) {
  char *cn = NULL;
  char *wn = NULL;
  size_t i;
  cobol_serde_error_t rc = csrd_enum_check(enm);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!cobol_name || !wire_str || cname_len == 0u || wire_len == 0u) {
    return (!cobol_name || !wire_str) ? COBOL_SERDE_ERR_NULL_POINTER
                                      : COBOL_SERDE_ERR_INVALID_ARG;
  }
  rc = cobol_serde_picx_to_cstr(cobol_name, cname_len, 1, &cn);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_picx_to_cstr(wire_str, wire_len, 1, &wn);
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, csrd_free(cn));
  }

  for (i = 0u; i < enm->n_entries; i++) {
    int eq = 0;
    rc =
        csrd_str_match(enm->entries[i].wire_name, wn, enm->case_sensitive, &eq);
    if (eq || enm->entries[i].int_val == int_val) {
      rc = csrd_free(cn);
      return cobol_serde_keep_err(COBOL_SERDE_ERR_DUP_KEY, csrd_free(wn));
    }
  }

  if (enm->n_entries == enm->cap_entries) {
    size_t new_cap = (enm->cap_entries == 0u) ? 8u : (enm->cap_entries * 2u);
    csrd_enum_entry_t *grown = NULL;
    rc = csrd_realloc(enm->entries, new_cap * sizeof(*grown), (void **)&grown);
    if (rc != COBOL_SERDE_OK) {
      rc = cobol_serde_keep_err(rc, csrd_free(cn));
      return cobol_serde_keep_err(rc, csrd_free(wn));
    }
    memset(grown + enm->cap_entries, 0,
           (new_cap - enm->cap_entries) * sizeof(*grown));
    enm->entries = grown;
    enm->cap_entries = new_cap;
  }

  {
    csrd_enum_entry_t *ent = &enm->entries[enm->n_entries];
    memset(ent, 0, sizeof(*ent));
    ent->cobol_name = cn;
    ent->wire_name = wn;
    ent->int_val = int_val;
    ent->is_other = is_other_fallback ? 1 : 0;
    enm->n_entries++;
  }
  rc = csrd_enum_sync_cdd(enm);
  if (rc != COBOL_SERDE_OK) {
    enm->n_entries--;
    rc = cobol_serde_keep_err(rc, csrd_free(cn));
    rc = cobol_serde_keep_err(rc, csrd_free(wn));
  }
  return rc;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_add_alias(cobol_serde_enum_t *enm,
                           cobol_serde_u32_t variant_idx, const char *alias_str,
                           cobol_serde_u32_t alias_len) {
  csrd_enum_entry_t *ent;
  char *dup_alias = NULL;
  char **grown = NULL;
  cobol_serde_error_t rc = csrd_enum_check(enm);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!alias_str || alias_len == 0u) {
    return !alias_str ? COBOL_SERDE_ERR_NULL_POINTER
                      : COBOL_SERDE_ERR_INVALID_ARG;
  }
  if ((size_t)variant_idx >= enm->n_entries) {
    return COBOL_SERDE_ERR_OUT_OF_BOUNDS;
  }
  ent = &enm->entries[variant_idx];
  rc = cobol_serde_picx_to_cstr(alias_str, alias_len, 1, &dup_alias);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = csrd_realloc(ent->aliases, (ent->n_aliases + 1u) * sizeof(char *),
                    (void **)&grown);
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, csrd_free(dup_alias));
  }
  grown[ent->n_aliases] = dup_alias;
  ent->aliases = grown;
  ent->n_aliases++;
  return csrd_enum_sync_cdd(enm);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_free(cobol_serde_enum_t *enm) {
  size_t i;
  size_t j;
  cobol_serde_error_t rc = csrd_enum_check(enm);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (enm->slot != 0u) {
    rc = csrd_legacy_vacate_slot(COBOL_SERDE_HDL_ENUM, enm->slot);
  }
  for (i = 0u; i < enm->n_entries; i++) {
    rc = cobol_serde_keep_err(rc, csrd_free(enm->entries[i].cobol_name));
    rc = cobol_serde_keep_err(rc, csrd_free(enm->entries[i].wire_name));
    rc = cobol_serde_keep_err(rc, csrd_free(enm->entries[i].thru_high));
    for (j = 0u; j < enm->entries[i].n_aliases; j++) {
      rc = cobol_serde_keep_err(rc, csrd_free(enm->entries[i].aliases[j]));
    }
    rc = cobol_serde_keep_err(rc, csrd_free(enm->entries[i].aliases));
  }
  rc = cobol_serde_keep_err(rc, csrd_free(enm->entries));
  rc = cobol_serde_keep_err(rc, csrd_free(enm->cdd_variants));
  rc = cobol_serde_keep_err(rc, csrd_free(enm->name));
  enm->magic = CSRD_FREED_MAGIC;
  return cobol_serde_keep_err(rc, csrd_free(enm));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_from_copybook(const char *cpy_src, cobol_serde_u32_t src_len,
                               const char *field_name,
                               cobol_serde_u32_t fname_len,
                               cobol_serde_cpy_format_t fmt,
                               cobol_serde_case_style_t wire_case,
                               cobol_serde_enum_t **out_enum) {
  cobol_serde_type_t *th = NULL;
  char *want = NULL;
  const csrd_rec_field_t *target = NULL;
  cobol_serde_enum_t *enm = NULL;
  size_t i;
  cobol_serde_error_t rc;

  if (!out_enum || !cpy_src) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_enum = NULL;
  rc = cobol_serde_type_parse_cpy(cpy_src, src_len, fmt, NULL, &th);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (field_name && fname_len > 0u) {
    rc = cobol_serde_picx_to_cstr(field_name, fname_len, 1, &want);
    if (rc != COBOL_SERDE_OK) {
      return cobol_serde_keep_err(rc, cobol_serde_type_free(th));
    }
  }
  for (i = 0u; i < th->n_fields; i++) {
    if (th->fields[i].n_conds == 0u) {
      continue;
    }
    if (!want || want[0] == '\0') {
      target = &th->fields[i];
      break;
    }
    {
      int eq = 0;
      rc = csrd_str_match(th->fields[i].cobol_name, want, 0, &eq);
      if (eq) {
        target = &th->fields[i];
        break;
      }
    }
  }
  rc = cobol_serde_keep_err(rc, csrd_free(want));
  if (!target) {
    return cobol_serde_keep_err(COBOL_SERDE_ERR_NOT_FOUND,
                                cobol_serde_type_free(th));
  }

  rc = cobol_serde_enum_new(target->cobol_name,
                            (cobol_serde_u32_t)strlen(target->cobol_name), 0,
                            &enm);
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, cobol_serde_type_free(th));
  }
  enm->field_kind = target->kind;
  enm->field_byte_len = target->elem_byte_size;
  enm->field_digits = (cobol_serde_u8_t)target->digits;
  enm->field_scale = (cobol_serde_u8_t)target->scale;
  enm->field_signed = target->is_signed;

  for (i = 0u; i < target->n_conds && rc == COBOL_SERDE_OK; i++) {
    const csrd_cond88_range_t *c = &target->conds[i];
    char wbuf[128];
    cobol_serde_u32_t wlen = 0u;
    cobol_serde_i32_t disc = (cobol_serde_i32_t)i;
    if (c->is_numeric && !c->high_lit) {
      cobol_serde_i64_t iv = 0;
      if (cobol_serde_decimal_to_i64(&c->low_dec, COBOL_SERDE_ROUND_TRUNCATE,
                                     &iv) == COBOL_SERDE_OK) {
        disc = (cobol_serde_i32_t)iv;
      }
    }
    rc = cobol_serde_convert_case(
        c->cond_name, (cobol_serde_u32_t)strlen(c->cond_name), wire_case, wbuf,
        (cobol_serde_u32_t)sizeof(wbuf), &wlen);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_enum_add_variant(enm, c->cond_name,
                                        (cobol_serde_u32_t)strlen(c->cond_name),
                                        wbuf, wlen, disc, 0);
    }
    if (rc == COBOL_SERDE_OK) {
      csrd_enum_entry_t *ent = &enm->entries[enm->n_entries - 1u];
      ent->is_numeric = c->is_numeric;
      ent->low_dec = c->low_dec;
      ent->high_dec = c->high_dec;
      if (c->high_lit) {
        rc = csrd_strdup(c->high_lit, &ent->thru_high);
      }
      if (rc == COBOL_SERDE_OK) {
        rc = cobol_serde_enum_add_alias(
            enm, (cobol_serde_u32_t)(enm->n_entries - 1u), c->low_lit,
            (cobol_serde_u32_t)strlen(c->low_lit));
      }
    }
  }

  rc = cobol_serde_keep_err(rc, cobol_serde_type_free(th));
  if (rc != COBOL_SERDE_OK) {
    return cobol_serde_keep_err(rc, cobol_serde_enum_free(enm));
  }
  *out_enum = enm;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_to_str(const cobol_serde_enum_t *enm,
                        cobol_serde_i32_t int_val, char *out_buf,
                        cobol_serde_u32_t buf_cap, cobol_serde_u32_t *out_len) {
  const struct cdd_enum_variant_info *v = NULL;
  cobol_serde_error_t rc = csrd_enum_check(enm);
  cdd_c_error_t crc;
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_len || (!out_buf && buf_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  crc = cdd_reflect_find_enum_by_value(&enm->cdd_ei, (int)int_val, &v);
  if (crc != CDD_C_SUCCESS) {
    if (enm->cdd_ei.other_idx < 0) {
      return COBOL_SERDE_ERR_ENUM_UNKNOWN;
    }
    v = &enm->cdd_variants[enm->cdd_ei.other_idx];
  }
  return cobol_serde_cstr_to_picx(v->wire_name, out_buf, buf_cap, out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_from_str(const cobol_serde_enum_t *enm, const char *str_buf,
                          cobol_serde_u32_t str_len,
                          cobol_serde_i32_t trim_spaces,
                          cobol_serde_i32_t *out_int_val) {
  char *cstr = NULL;
  size_t i;
  size_t j;
  cobol_serde_error_t rc = csrd_enum_check(enm);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_int_val || (!str_buf && str_len > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = cobol_serde_picx_to_cstr(str_buf, str_len, trim_spaces, &cstr);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }

  for (i = 0u; i < enm->n_entries; i++) {
    const csrd_enum_entry_t *ent = &enm->entries[i];
    int eq = 0;
    rc = csrd_str_match(ent->wire_name, cstr, enm->case_sensitive, &eq);
    if (!eq) {
      rc = csrd_str_match(ent->cobol_name, cstr, enm->case_sensitive, &eq);
    }
    for (j = 0u; !eq && j < ent->n_aliases; j++) {
      rc = csrd_str_match(ent->aliases[j], cstr, enm->case_sensitive, &eq);
    }
    if (eq) {
      *out_int_val = ent->int_val;
      return cobol_serde_keep_err(rc, csrd_free(cstr));
    }
  }
  if (enm->cdd_ei.other_idx >= 0) {
    *out_int_val = enm->entries[enm->cdd_ei.other_idx].int_val;
    return csrd_free(cstr);
  }
  return cobol_serde_keep_err(COBOL_SERDE_ERR_ENUM_UNKNOWN, csrd_free(cstr));
}

/**
 * @brief Evaluates raw COBOL field bytes against `enm`'s level-88 variants.
 *
 * @param[in] enm Copybook-extracted enum handle.
 * @param[in] field_bytes Raw field bytes.
 * @param[in] field_len Byte length of `field_bytes`.
 * @param[in] wire_opts Optional wire options (`NULL` uses defaults).
 * @param[out] out_idx Receives matched entry index.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_ENUM_UNKNOWN`.
 */
static COBOL_SERDE_NO_DISCARD cobol_serde_error_t csrd_enum_match_field(
    const cobol_serde_enum_t *enm, const cobol_serde_u8_t *field_bytes,
    cobol_serde_u32_t field_len, const cobol_serde_wire_opts_t *wire_opts,
    size_t *out_idx) {
  cobol_serde_wire_opts_t wdef;
  const cobol_serde_wire_opts_t *wo = wire_opts ? wire_opts : &wdef;
  JSON_Value *jval = NULL;
  cobol_serde_error_t rc;
  size_t i;

  rc = cobol_serde_wire_opts_default(&wdef);
  if (enm->field_byte_len == 0u || field_len < enm->field_byte_len) {
    return (enm->field_byte_len == 0u) ? COBOL_SERDE_ERR_INVALID_ARG
                                       : COBOL_SERDE_ERR_BUFFER_TOO_SMALL;
  }
  rc = csrd_wire_scalar_to_jval(
      enm->field_kind, field_bytes, enm->field_byte_len, enm->field_digits,
      enm->field_scale, enm->field_signed, 0, wo, &jval);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }

  for (i = 0u; i < enm->n_entries; i++) {
    const csrd_enum_entry_t *ent = &enm->entries[i];
    if (ent->is_numeric && jval->type == JSONNumber) {
      cobol_serde_decimal_t fdec;
      cobol_serde_i32_t c_lo = 0;
      if (jval->raw_num_str) {
        rc = cobol_serde_decimal_from_str(
            jval->raw_num_str, (cobol_serde_u32_t)strlen(jval->raw_num_str),
            &fdec);
      } else {
        char fbuf[64];
        sprintf(fbuf, "%.15g", jval->number_val);
        rc = cobol_serde_decimal_from_str(fbuf, (cobol_serde_u32_t)strlen(fbuf),
                                          &fdec);
      }
      rc = cobol_serde_keep_err(
          rc, cobol_serde_decimal_cmp(&fdec, &ent->low_dec, &c_lo));
      if (ent->thru_high) {
        cobol_serde_i32_t c_hi = 0;
        rc = cobol_serde_keep_err(
            rc, cobol_serde_decimal_cmp(&fdec, &ent->high_dec, &c_hi));
        if (c_lo >= 0 && c_hi <= 0) {
          cdd_c_error_t frc = cdd_json_value_free(jval);
          *out_idx = i;
          return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(frc));
        }
      } else if (c_lo == 0) {
        cdd_c_error_t frc = cdd_json_value_free(jval);
        *out_idx = i;
        return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(frc));
      }
    } else if (jval->type == JSONString && ent->n_aliases > 0u) {
      const char *sv = jval->string_val;
      if (ent->thru_high) {
        if (strcmp(sv, ent->aliases[0]) >= 0 &&
            strcmp(sv, ent->thru_high) <= 0) {
          cdd_c_error_t frc = cdd_json_value_free(jval);
          *out_idx = i;
          return cobol_serde_error_from_cdd(frc);
        }
      } else if (strcmp(sv, ent->aliases[0]) == 0) {
        cdd_c_error_t frc = cdd_json_value_free(jval);
        *out_idx = i;
        return cobol_serde_error_from_cdd(frc);
      }
    }
  }
  {
    cdd_c_error_t frc = cdd_json_value_free(jval);
    return cobol_serde_keep_err(COBOL_SERDE_ERR_ENUM_UNKNOWN,
                                cobol_serde_error_from_cdd(frc));
  }
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_field_to_str(const cobol_serde_enum_t *enm,
                              const cobol_serde_u8_t *field_bytes,
                              cobol_serde_u32_t field_len,
                              const cobol_serde_wire_opts_t *wire_opts,
                              char *out_buf, cobol_serde_u32_t buf_cap,
                              cobol_serde_u32_t *out_len) {
  size_t idx = 0u;
  cobol_serde_error_t rc = csrd_enum_check(enm);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!field_bytes || !out_len || (!out_buf && buf_cap > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = csrd_enum_match_field(enm, field_bytes, field_len, wire_opts, &idx);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  return cobol_serde_cstr_to_picx(enm->entries[idx].wire_name, out_buf, buf_cap,
                                  out_len);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_validate_field(const cobol_serde_enum_t *enm,
                                const cobol_serde_u8_t *field_bytes,
                                cobol_serde_u32_t field_len,
                                const cobol_serde_wire_opts_t *wire_opts) {
  size_t idx = 0u;
  cobol_serde_error_t rc = csrd_enum_check(enm);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!field_bytes) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  return csrd_enum_match_field(enm, field_bytes, field_len, wire_opts, &idx);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_field_from_str(const cobol_serde_enum_t *enm,
                                const char *str_buf, cobol_serde_u32_t str_len,
                                const cobol_serde_wire_opts_t *wire_opts,
                                cobol_serde_u8_t *out_field_bytes,
                                cobol_serde_u32_t field_cap) {
  cobol_serde_i32_t disc = 0;
  size_t i;
  const csrd_enum_entry_t *matched = NULL;
  cobol_serde_wire_opts_t wdef;
  const cobol_serde_wire_opts_t *wo = wire_opts ? wire_opts : &wdef;
  JSON_Value *jval = NULL;
  cobol_serde_error_t rc = csrd_enum_check(enm);
  cdd_c_error_t crc;

  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!str_buf || !out_field_bytes) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  if (enm->field_byte_len == 0u || field_cap < enm->field_byte_len) {
    return (enm->field_byte_len == 0u) ? COBOL_SERDE_ERR_INVALID_ARG
                                       : COBOL_SERDE_ERR_BUFFER_TOO_SMALL;
  }
  rc = cobol_serde_wire_opts_default(&wdef);
  rc = cobol_serde_keep_err(
      rc, cobol_serde_enum_from_str(enm, str_buf, str_len, 1, &disc));
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  for (i = 0u; i < enm->n_entries; i++) {
    if (enm->entries[i].int_val == disc && enm->entries[i].n_aliases > 0u) {
      matched = &enm->entries[i];
      break;
    }
  }
  if (!matched) {
    return COBOL_SERDE_ERR_ENUM_UNKNOWN;
  }
  if (matched->is_numeric) {
    crc = cdd_json_parse_string(matched->aliases[0], &jval);
  } else {
    crc = cdd_json_value_init_string(matched->aliases[0], &jval);
  }
  if (crc != CDD_C_SUCCESS) {
    return cobol_serde_error_from_cdd(crc);
  }
  rc = csrd_wire_scalar_from_jval(jval, enm->field_kind, enm->field_digits,
                                  enm->field_scale, enm->field_signed, 0, wo,
                                  out_field_bytes, enm->field_byte_len);
  crc = cdd_json_value_free(jval);
  return cobol_serde_keep_err(rc, cobol_serde_error_from_cdd(crc));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_enum_arr_to_json(const cobol_serde_enum_t *enm,
                             const cobol_serde_i32_t *int_arr,
                             cobol_serde_u32_t count,
                             cobol_serde_val_t **out_arr_val) {
  cobol_serde_val_t *aval = NULL;
  cobol_serde_arr_t *arr = NULL;
  cobol_serde_u32_t i;
  cobol_serde_error_t rc = csrd_enum_check(enm);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_arr_val || (!int_arr && count > 0u)) {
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
  for (i = 0u; i < count && rc == COBOL_SERDE_OK; i++) {
    char wbuf[128];
    cobol_serde_u32_t wlen = 0u;
    rc = cobol_serde_enum_to_str(enm, int_arr[i], wbuf,
                                 (cobol_serde_u32_t)sizeof(wbuf), &wlen);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_arr_append_str(arr, wbuf, wlen, 0);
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
cobol_serde_enum_arr_from_json(const cobol_serde_enum_t *enm,
                               const cobol_serde_val_t *arr_val,
                               cobol_serde_i32_t *out_int_arr,
                               cobol_serde_u32_t max_items,
                               cobol_serde_u32_t *out_count) {
  cobol_serde_arr_t *arr = NULL;
  cobol_serde_u32_t n = 0u;
  cobol_serde_u32_t i;
  cobol_serde_error_t rc = csrd_enum_check(enm);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!out_count || (!out_int_arr && max_items > 0u)) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  rc = cobol_serde_val_as_array(arr_val, &arr);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  rc = cobol_serde_arr_count(arr, &n);
  *out_count = n;
  for (i = 0u; i < n && rc == COBOL_SERDE_OK; i++) {
    char sbuf[128];
    cobol_serde_u32_t slen = 0u;
    cobol_serde_i32_t iv = 0;
    rc = cobol_serde_arr_get_str(arr, i, sbuf, (cobol_serde_u32_t)sizeof(sbuf),
                                 &slen);
    if (rc == COBOL_SERDE_OK) {
      rc = cobol_serde_enum_from_str(enm, sbuf, slen, 0, &iv);
    }
    if (rc == COBOL_SERDE_OK && i < max_items) {
      out_int_arr[i] = iv;
    }
  }
  if (rc == COBOL_SERDE_OK && n > max_items) {
    rc = COBOL_SERDE_ERR_TRUNCATION;
  }
  return cobol_serde_keep_err(rc, cobol_serde_arr_free(arr));
}

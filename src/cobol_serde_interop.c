/**
 * @file cobol_serde_interop.c
 * @brief Module L — Zero-copy C89 interop bridge for `../cobol-rest-framework`
 * (`JSON_Value *` borrow/adopt/take), `../cdd-c` (`cdd_type_info` and
 * `cdd_enum_info` reflection descriptors), and `../cobol-orm` / legacy slot
 * bridging.
 * @ingroup cobol_serde_ffi
 */

/* clang-format off */
#include "cobol_serde_internal.h"
#include <stddef.h>
/* clang-format on */

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_wrap_raw_json(void *raw_json_value_ptr,
                          cobol_serde_i32_t take_ownership,
                          cobol_serde_val_t **out_val) {
  if (!out_val) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_val = NULL;
  if (!raw_json_value_ptr) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  return csrd_val_wrap((JSON_Value *)raw_json_value_ptr, take_ownership ? 1 : 0,
                       out_val);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_borrow_raw_json(const cobol_serde_val_t *val,
                            const void **out_raw_json_value_ptr) {
  cobol_serde_error_t rc;
  if (!out_raw_json_value_ptr) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_raw_json_value_ptr = NULL;
  rc = csrd_val_check(val);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  *out_raw_json_value_ptr = (const void *)val->raw;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_take_raw_json(cobol_serde_val_t *val,
                          void **out_raw_json_value_ptr) {
  cobol_serde_error_t rc;
  if (!out_raw_json_value_ptr) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_raw_json_value_ptr = NULL;
  rc = csrd_val_check(val);
  if (rc != COBOL_SERDE_OK) {
    return rc;
  }
  if (!val->is_owned) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  *out_raw_json_value_ptr = (void *)val->raw;
  if (val->slot != 0u) {
    rc = csrd_legacy_vacate_slot(COBOL_SERDE_HDL_VAL, val->slot);
  }
  val->magic = CSRD_FREED_MAGIC;
  val->raw = NULL;
  val->is_owned = 0;
  return cobol_serde_keep_err(rc, csrd_free(val));
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_borrow_cdd_type_info(const cobol_serde_type_t *type_hdl,
                                 const void **out_cdd_type_info_ptr) {
  if (!out_cdd_type_info_ptr) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_cdd_type_info_ptr = NULL;
  if (!type_hdl) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (type_hdl->magic == CSRD_FREED_MAGIC) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  if (type_hdl->magic != COBOL_SERDE_MAGIC_TYPE) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  *out_cdd_type_info_ptr = (const void *)&type_hdl->cdd_ti;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_borrow_cdd_enum_info(const cobol_serde_enum_t *enm_hdl,
                                 const void **out_cdd_enum_info_ptr) {
  if (!out_cdd_enum_info_ptr) {
    return COBOL_SERDE_ERR_NULL_POINTER;
  }
  *out_cdd_enum_info_ptr = NULL;
  if (!enm_hdl) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  if (enm_hdl->magic == CSRD_FREED_MAGIC) {
    return COBOL_SERDE_ERR_STALE_HANDLE;
  }
  if (enm_hdl->magic != COBOL_SERDE_MAGIC_ENUM) {
    return COBOL_SERDE_ERR_INVALID_HANDLE;
  }
  *out_cdd_enum_info_ptr = (const void *)&enm_hdl->cdd_ei;
  return COBOL_SERDE_OK;
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_slot_from_handle(cobol_serde_handle_kind_t kind, void *handle,
                             cobol_serde_u32_t *out_slot,
                             cobol_serde_u32_t *out_gen) {
  return csrd_legacy_slot_register(kind, handle, out_slot, out_gen);
}

COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
cobol_serde_handle_from_slot(cobol_serde_handle_kind_t kind,
                             cobol_serde_u32_t slot, cobol_serde_u32_t gen,
                             void **out_handle) {
  return csrd_legacy_slot_lookup(kind, slot, gen, out_handle);
}

/**
 * @file cobol_serde_cobol_shim.h
 * @brief Strict ISO C89 COBOL ABI shim declarations.
 */
/**
 * @defgroup cobol_shim_cobol_serde COBOL C89 ABI Shims
 * @brief COBOL C89 ABI Shims.
 * @{
 */
#ifndef CDD_COBOL_SHIM_COBOL_SERDE_H
/** @brief Header guard for generated shim (CDD_COBOL_SHIM_COBOL_SERDE_H). */
#define CDD_COBOL_SHIM_COBOL_SERDE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* clang-format off */
#include <stddef.h>
/* clang-format on */

#if defined(_MSC_VER)
/** @brief Portable 64-bit signed integer for COBOL ABI shims. */
typedef __int64 cdd_cob_i64;
/** @brief Portable 64-bit unsigned integer for COBOL ABI shims. */
typedef unsigned __int64 cdd_cob_u64;
#elif defined(__GNUC__) || defined(__clang__)
/** @brief Portable 64-bit signed integer for COBOL ABI shims. */
__extension__ typedef long long cdd_cob_i64;
/** @brief Portable 64-bit unsigned integer for COBOL ABI shims. */
__extension__ typedef unsigned long long cdd_cob_u64;
#else
/** @brief Portable 64-bit signed integer for COBOL ABI shims. */
typedef long cdd_cob_i64;
/** @brief Portable 64-bit unsigned integer for COBOL ABI shims. */
typedef unsigned long cdd_cob_u64;
#endif

/**
 * @brief Copies a NUL-terminated C string into a space-padded COBOL PIC X
 * buffer.
 * @param[in] c_str Optional source C string (NULL space-fills cob_buf).
 * @param[out] cob_buf Destination COBOL PIC X character buffer.
 * @param[in] cob_len Capacity of cob_buf in bytes.
 * @return 0 on success, or -1 if cob_buf is NULL.
 */
int cdd_cobol_str_to_pic_x(const char *c_str, char *cob_buf,
                           unsigned int cob_len);

/**
 * @brief ABI layout mirror for C struct cobol_serde_parse_opts.
 */
struct cobol_serde_parse_opts {
  int allow_comments;        /**< Field allow_comments. */
  int allow_trailing_commas; /**< Field allow_trailing_commas. */
  int reject_duplicate_keys; /**< Field reject_duplicate_keys. */
  unsigned int max_depth;    /**< Field max_depth. */
};

/**
 * @brief ABI layout mirror for C struct cobol_serde_diag.
 */
struct cobol_serde_diag {
  int err_code;             /**< Field err_code. */
  unsigned int line;        /**< Field line. */
  unsigned int column;      /**< Field column. */
  unsigned int byte_offset; /**< Field byte_offset. */
  unsigned int detail_len;  /**< Field detail_len. */
  unsigned int reserved;    /**< Field reserved. */
};

/**
 * @brief ABI layout mirror for C struct cobol_serde_i128.
 */
struct cobol_serde_i128 {
  cdd_cob_u64 low;  /**< Field low. */
  cdd_cob_i64 high; /**< Field high. */
};

/**
 * @brief ABI layout mirror for C struct cobol_serde_decimal.
 */
struct cobol_serde_decimal {
  unsigned char sign;        /**< Field sign. */
  unsigned char precision;   /**< Field precision. */
  unsigned char scale;       /**< Field scale. */
  unsigned char flags;       /**< Field flags. */
  unsigned char digits[38];  /**< Field digits. */
  unsigned char reserved[2]; /**< Field reserved. */
};

/**
 * @brief ABI layout mirror for C struct cobol_serde_wire_opts.
 */
struct cobol_serde_wire_opts {
  int codepage;    /**< Field codepage. */
  int big_endian;  /**< Field big_endian. */
  int round_mode;  /**< Field round_mode. */
  int naming_case; /**< Field naming_case. */
};

/**
 * @brief ABI layout mirror for C struct cobol_serde_type_info.
 */
struct cobol_serde_type_info {
  unsigned int record_byte_size; /**< Field record_byte_size. */
  unsigned int field_count;      /**< Field field_count. */
  unsigned int occurs_max;       /**< Field occurs_max. */
  unsigned int flags;            /**< Field flags. */
};

/**
 * @brief ABI layout mirror for C struct cobol_serde_commarea.
 */
struct cobol_serde_commarea {
  int opcode;                /**< Field opcode. */
  int status;                /**< Field status. */
  unsigned int handle_slot;  /**< Field handle_slot. */
  unsigned int handle_gen;   /**< Field handle_gen. */
  unsigned int aux_slot;     /**< Field aux_slot. */
  unsigned int aux_gen;      /**< Field aux_gen. */
  int arg_i32;               /**< Field arg_i32. */
  int arg2_i32;              /**< Field arg2_i32. */
  unsigned int out_slot;     /**< Field out_slot. */
  unsigned int out_gen;      /**< Field out_gen. */
  unsigned int in_len;       /**< Field in_len. */
  unsigned int out_len;      /**< Field out_len. */
  cdd_cob_i64 val_i64;       /**< Field val_i64. */
  unsigned int slice_offset; /**< Field slice_offset. */
  unsigned int total_len;    /**< Field total_len. */
  signed char in_buf[512];   /**< Field in_buf. */
  signed char out_buf[512];  /**< Field out_buf. */
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* CDD_COBOL_SHIM_COBOL_SERDE_H */
/** @} */

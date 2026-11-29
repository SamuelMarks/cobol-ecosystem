      * @file cobol_serde.cbl
      * @brief Auto-generated COBOL FFI wrapper subprograms.

      * | @brief Preserves the first non-OK error code across primary
      * and cleanup
      * | operations.
      * | @param[in] primary Primary operation status code.
      * | @param[in] cleanup Cleanup operation status code.
      * | @return `primary` when `primary != COBOL_SERDE_OK`, otherwise
      * `cleanup`.
      * @module COBOL-SERDE-KEEP-ERR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_keep_err.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-KEEP-ERR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-KEEP-ERR Invoke C symbol
      * cobol_serde_keep_err.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_keep_err"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-KEEP-ERR.

      * | @brief Copies a human-readable diagnostic name/description for
      * `err` into a
      * | space-padded COBOL `PIC X` buffer.
      * | @param[in] err Error code to describe.
      * | @param[out] out_buf Destination character buffer space-padded
      * to `buf_cap`.
      * | @param[in] buf_cap Capacity of `out_buf` in bytes.
      * | @param[out] out_len Receives exact unpadded byte length of the
      * description.
      * | @return `COBOL_SERDE_OK` on success,
      * `COBOL_SERDE_ERR_TRUNCATION` if
      * | `buf_cap` is smaller than `*out_len`, or
      * `COBOL_SERDE_ERR_NULL_POINTER`.
      * @module COBOL-SERDE-STRERROR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_strerror.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-STRERROR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-STRERROR Invoke C symbol
      * cobol_serde_strerror.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_strerror"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-STRERROR.

      * | @brief Configures deterministic OOM fault injection after
      * `fail_after` calls.
      * | @param[in] fail_after Countdown (`0` disables fault injection,
      * `>=1` arms).
      * | @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_INVALID_ARG`.
      * @module COBOL-SERDE-TEST-SET-ALLOC-502
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_test_set_alloc_fail_after.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-TEST-SET-ALLOC-502.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-TEST-SET-ALLOC-502 Invoke C symbol
      * cobol_serde_test_set_alloc_fail_after.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_test_set_alloc_fail_after"
           USING
           BY VALUE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-TEST-SET-ALLOC-502.

      * | @brief Frees a heap C string returned by
      * `cobol_serde_picx_to_cstr`.
      * | @param[in] cstr Heap C string to release (safe if `NULL`).
      * | @return `COBOL_SERDE_OK`.
      * @module COBOL-SERDE-CSTR-FREE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_cstr_free.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-CSTR-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-CSTR-FREE Invoke C symbol
      * cobol_serde_cstr_free.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_cstr_free"
           USING
           BY VALUE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-CSTR-FREE.

      * | @brief Copies a COBOL `PIC X` buffer into a newly allocated C
      * string.
      * | @param[in] picx_buf Source character buffer.
      * | @param[in] picx_len Byte length of `picx_buf`.
      * | @param[in] trim_spaces Non-zero to strip trailing spaces and
      * NULs.
      * | @param[out] out_cstr Receives newly allocated NUL-terminated
      * string.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-PICX-TO-CSTR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_picx_to_cstr.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-PICX-TO-CSTR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-PICX-TO-CSTR Invoke C symbol
      * cobol_serde_picx_to_cstr.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_picx_to_cstr"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-PICX-TO-CSTR.

      * | @brief Copies explicit-length bytes into a space-padded COBOL
      * `PIC X` buffer.
      * | @param[in] src_bytes Source byte buffer.
      * | @param[in] src_len Number of bytes in `src_bytes`.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf` in bytes.
      * | @param[out] out_len Receives exact unpadded byte length
      * (`src_len`).
      * | @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_TRUNCATION`.
      * @module COBOL-SERDE-BYTES-TO-PICX
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_bytes_to_picx.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-BYTES-TO-PICX.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-BYTES-TO-PICX Invoke C symbol
      * cobol_serde_bytes_to_picx.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_bytes_to_picx"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-BYTES-TO-PICX.

      * | @brief Copies a NUL-terminated C string into a space-padded
      * `PIC X` buffer.
      * | @param[in] src_cstr Source NUL-terminated string (may be
      * `NULL`).
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf` in bytes.
      * | @param[out] out_len Receives exact unpadded string length.
      * | @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_TRUNCATION`.
      * @module COBOL-SERDE-CSTR-TO-PICX
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_cstr_to_picx.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-CSTR-TO-PICX.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-CSTR-TO-PICX Invoke C symbol
      * cobol_serde_cstr_to_picx.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_cstr_to_picx"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-CSTR-TO-PICX.

      * | @brief Validates strict RFC 3629 UTF-8 bytes (`PIC U`).
      * | @param[in] buf Input byte sequence.
      * | @param[in] len Byte length of `buf`.
      * | @return `COBOL_SERDE_OK` if valid UTF-8, else
      * `COBOL_SERDE_ERR_CODEPAGE`.
      * @module COBOL-SERDE-UTF8-VALIDATE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_utf8_validate.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-UTF8-VALIDATE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-UTF8-VALIDATE Invoke C symbol
      * cobol_serde_utf8_validate.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_utf8_validate"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-UTF8-VALIDATE.

      * | @brief Transcodes `in_bytes` from `src_cp`
      * | (`EBCDIC`/`UTF-16`/`ASCII`/`UTF-8`) into UTF-8.
      * | @param[in] in_bytes Input wire bytes.
      * | @param[in] in_len Byte length of `in_bytes`.
      * | @param[in] src_cp Source codepage.
      * | @param[in] trim_spaces Non-zero to strip trailing codepage
      * spaces.
      * | @param[out] out_utf8 Destination UTF-8 buffer (space-padded).
      * | @param[in] out_cap Capacity of `out_utf8`.
      * | @param[out] out_len Receives exact UTF-8 byte length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-TRANSCODE-TO-UTF8
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_transcode_to_utf8.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-TRANSCODE-TO-UTF8.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-TRANSCODE-TO-UTF8 Invoke C symbol
      * cobol_serde_transcode_to_utf8.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_transcode_to_utf8"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-TRANSCODE-TO-UTF8.

      * | @brief Transcodes UTF-8 `in_utf8` into target codepage
      * `dst_cp`
      * | (space-padded).
      * | @param[in] in_utf8 Source UTF-8 bytes.
      * | @param[in] in_len Byte length of `in_utf8`.
      * | @param[in] dst_cp Destination codepage.
      * | @param[out] out_bytes Destination wire buffer.
      * | @param[in] out_cap Capacity of `out_bytes`.
      * | @param[out] out_len Receives exact unpadded wire byte count.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-TRANSCODE-FROM-984
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_transcode_from_utf8.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-TRANSCODE-FROM-984.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-TRANSCODE-FROM-984 Invoke C symbol
      * cobol_serde_transcode_from_utf8.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_transcode_from_utf8"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY REFERENCE LS-ARG-5
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-TRANSCODE-FROM-984.

      * | @brief Converts identifier casing (`camelCase`, `snake_case`,
      * `COBOL-HYPHEN`,
      * | etc.).
      * | @param[in] in_ident Source identifier buffer.
      * | @param[in] in_len Byte length of `in_ident`.
      * | @param[in] style Target case convention.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact transformed identifier
      * length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-CONVERT-CASE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_convert_case.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-CONVERT-CASE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-CONVERT-CASE Invoke C symbol
      * cobol_serde_convert_case.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_convert_case"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY REFERENCE LS-ARG-5
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-CONVERT-CASE.

      * | @brief Parses an exact base-10 decimal string into
      * `cobol_serde_decimal_t`.
      * | @param[in] str Decimal literal buffer.
      * | @param[in] len Byte length of `str`.
      * | @param[out] out_dec Receives parsed 38-digit decimal.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-DECIMAL-FROM-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_decimal_from_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-DECIMAL-FROM-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-DECIMAL-FROM-STR Invoke C symbol
      * cobol_serde_decimal_from_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_decimal_from_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-DECIMAL-FROM-STR.

      * | @brief Formats a `cobol_serde_decimal_t` into a canonical
      * base-10 string.
      * | @param[in] dec Source decimal structure.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact decimal string length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-DECIMAL-TO-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_decimal_to_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-DECIMAL-TO-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 PIC X(44).
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-DECIMAL-TO-STR Invoke C symbol
      * cobol_serde_decimal_to_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_decimal_to_str"
           USING
           BY REFERENCE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-DECIMAL-TO-STR.

      * | @brief Initializes a `cobol_serde_decimal_t` from a 64-bit
      * signed integer.
      * | @param[in] val Signed 64-bit integer value.
      * | @param[in] scale Target fractional digits (`0..37`).
      * | @param[out] out_dec Receives initialized decimal.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-DECIMAL-FROM-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_decimal_from_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-DECIMAL-FROM-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-DECIMAL-FROM-I64 Invoke C symbol
      * cobol_serde_decimal_from_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_decimal_from_i64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-DECIMAL-FROM-I64.

      * | @brief Rounds and converts a `cobol_serde_decimal_t` to a
      * 64-bit signed int.
      * | @param[in] dec Source decimal value.
      * | @param[in] rmode Rounding mode applied if `dec->scale > 0`.
      * | @param[out] out_val Receives rounded 64-bit signed integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-DECIMAL-TO-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_decimal_to_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-DECIMAL-TO-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 PIC X(44).
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-DECIMAL-TO-I64 Invoke C symbol
      * cobol_serde_decimal_to_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_decimal_to_i64"
           USING
           BY REFERENCE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-DECIMAL-TO-I64.

      * | @brief Compares two `cobol_serde_decimal_t` values numerically
      * (`-1`, `0`,
      * | `1`).
      * | @param[in] a First decimal value.
      * | @param[in] b Second decimal value.
      * | @param[out] out_cmp Receives `-1` if `a < b`, `0` if equal,
      * `1` if `a > b`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-DECIMAL-CMP
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_decimal_cmp.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-DECIMAL-CMP.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 PIC X(44).
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 PIC X(44).
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-DECIMAL-CMP Invoke C symbol
      * cobol_serde_decimal_cmp.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_decimal_cmp"
           USING
           BY REFERENCE LS-ARG-0
           BY REFERENCE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-DECIMAL-CMP.

      * | @brief Rescales `in_dec` to `new_scale` applying rounding mode
      * `rmode`.
      * | @param[in] in_dec Source decimal value.
      * | @param[in] new_scale Target fractional digits (`0..38`).
      * | @param[in] rmode Rounding discipline.
      * | @param[out] out_dec Receives rescaled decimal.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-DECIMAL-RESCALE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_decimal_rescale.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-DECIMAL-RESCALE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 PIC X(44).
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-DECIMAL-RESCALE Invoke C symbol
      * cobol_serde_decimal_rescale.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_decimal_rescale"
           USING
           BY REFERENCE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-DECIMAL-RESCALE.

      * | @brief Packs `dec` into COBOL `COMP-3` BCD
      * (`0x0C`/`0x0D`/`0x0F`).
      * | @param[in] dec Source decimal value.
      * | @param[in] total_digits Total `PIC 9` digits (`1..38`).
      * | @param[in] scale Implied fractional digits after `V`.
      * | @param[in] is_signed Non-zero for signed `PIC S9`.
      * | @param[in] rmode Rounding mode.
      * | @param[out] out_bcd Destination packed BCD buffer.
      * | @param[in] bcd_cap Capacity of `out_bcd` in bytes.
      * | @param[out] out_bytes Receives exact packed byte length
      * (`(digits/2)+1`).
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-COMP3-PACK
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_comp3_pack.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-COMP3-PACK.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 PIC X(44).
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE POINTER.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-COMP3-PACK Invoke C symbol
      * cobol_serde_comp3_pack.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_comp3_pack"
           USING
           BY REFERENCE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY REFERENCE LS-ARG-7
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-COMP3-PACK.

      * | @brief Unpacks COBOL `COMP-3` BCD bytes into
      * `cobol_serde_decimal_t`.
      * | @param[in] bcd Source packed BCD buffer.
      * | @param[in] bcd_len Byte length of `bcd`.
      * | @param[in] scale Implied fractional digits after `V`.
      * | @param[out] out_dec Receives unpacked decimal value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-COMP3-UNPACK
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_comp3_unpack.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-COMP3-UNPACK.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-COMP3-UNPACK Invoke C symbol
      * cobol_serde_comp3_unpack.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_comp3_unpack"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-COMP3-UNPACK.

      * | @brief Packs `dec` into Zoned Decimal (`DISPLAY`, ASCII or
      * EBCDIC).
      * | @param[in] dec Source decimal value.
      * | @param[in] total_digits Total `PIC 9` digits (`1..38`).
      * | @param[in] scale Implied fractional digits after `V`.
      * | @param[in] is_signed Non-zero if signed `PIC S9`.
      * | @param[in] sign_mode `0`=trail overpunch, `1`=lead, `2`=trail
      * sep, `3`=lead
      * | sep.
      * | @param[in] cp Codepage (`ASCII`/`UTF8` or
      * `IBM037`..`IBM1140`).
      * | @param[in] rmode Rounding mode.
      * | @param[out] out_zoned Destination zoned buffer.
      * | @param[in] zoned_cap Capacity of `out_zoned`.
      * | @param[out] out_bytes Receives exact byte length written.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ZONED-PACK
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_zoned_pack.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ZONED-PACK.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 PIC X(44).
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE POINTER.
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ZONED-PACK Invoke C symbol
      * cobol_serde_zoned_pack.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_zoned_pack"
           USING
           BY REFERENCE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY VALUE LS-ARG-7
           BY VALUE LS-ARG-8
           BY REFERENCE LS-ARG-9
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ZONED-PACK.

      * | @brief Unpacks Zoned Decimal (`DISPLAY`, ASCII or EBCDIC) into
      * `out_dec`.
      * | @param[in] zoned Source zoned decimal bytes.
      * | @param[in] zoned_len Byte length of `zoned`.
      * | @param[in] scale Implied fractional digits after `V`.
      * | @param[in] is_signed Non-zero if signed `PIC S9`.
      * | @param[in] sign_mode `0`=trail overpunch, `1`=lead, `2`=trail
      * sep, `3`=lead
      * | sep.
      * | @param[in] cp Codepage (`ASCII`/`UTF8` or
      * `IBM037`..`IBM1140`).
      * | @param[out] out_dec Receives unpacked decimal value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ZONED-UNPACK
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_zoned_unpack.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ZONED-UNPACK.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ZONED-UNPACK Invoke C symbol
      * cobol_serde_zoned_unpack.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_zoned_unpack"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ZONED-UNPACK.

      * | @brief Packs `val` into 1/2/4/8-byte `COMP` (big-endian) or
      * `COMP-5`
      * | (native).
      * | @param[in] val Integer value to pack.
      * | @param[in] byte_width Storage byte width (`1`, `2`, `4`, or
      * `8`).
      * | @param[in] is_signed Non-zero if signed two's complement.
      * | @param[in] big_endian Non-zero for big-endian `COMP`, `0` for
      * native
      * | `COMP-5`.
      * | @param[out] out_bytes Destination buffer of `byte_width`
      * bytes.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-COMP-PACK-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_comp_pack_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-COMP-PACK-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-COMP-PACK-I64 Invoke C symbol
      * cobol_serde_comp_pack_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_comp_pack_i64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-COMP-PACK-I64.

      * | @brief Unpacks 1/2/4/8-byte `COMP` or `COMP-5` integer bytes
      * into `out_val`.
      * | @param[in] bytes Source integer buffer of `byte_width` bytes.
      * | @param[in] byte_width Storage byte width (`1`, `2`, `4`, or
      * `8`).
      * | @param[in] is_signed Non-zero if signed two's complement.
      * | @param[in] big_endian Non-zero for big-endian `COMP`, `0` for
      * native
      * | `COMP-5`.
      * | @param[out] out_val Receives unpacked 64-bit signed integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-COMP-UNPACK-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_comp_unpack_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-COMP-UNPACK-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-COMP-UNPACK-I64 Invoke C symbol
      * cobol_serde_comp_unpack_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_comp_unpack_i64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-COMP-UNPACK-I64.

      * | @brief Writes the `cobol-serde` semantic version string into
      * `out_buf`.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf` in bytes.
      * | @param[out] out_len Receives exact version string length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VERSION
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_version.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VERSION.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VERSION Invoke C symbol
      * cobol_serde_version.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_version"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VERSION.

      * | @brief Populates strict RFC 8259 default JSON parser options.
      * | @param[out] out_opts Receives initialized
      * `cobol_serde_parse_opts_t`.
      * | @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_NULL_POINTER`.
      * @module COBOL-SERDE-JSON-OPTS-DEFAULT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_json_opts_default.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-JSON-OPTS-DEFAULT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 PIC X(16).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-JSON-OPTS-DEFAULT Invoke C symbol
      * cobol_serde_json_opts_default.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_json_opts_default"
           USING
           BY REFERENCE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-JSON-OPTS-DEFAULT.

      * | @brief Populates default wire options (`UTF-8`, native endian,
      * `HALF_UP`).
      * | @param[out] out_opts Receives initialized
      * `cobol_serde_wire_opts_t`.
      * | @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_NULL_POINTER`.
      * @module COBOL-SERDE-WIRE-OPTS-DEFAULT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_wire_opts_default.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-WIRE-OPTS-DEFAULT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 PIC X(16).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-WIRE-OPTS-DEFAULT Invoke C symbol
      * cobol_serde_wire_opts_default.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_wire_opts_default"
           USING
           BY REFERENCE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-WIRE-OPTS-DEFAULT.

      * | @brief Parses UTF-8 JSON bytes into a strongly-typed
      * `cobol_serde_val_t`.
      * | @param[in] json_buf Input UTF-8 JSON buffer.
      * | @param[in] json_len Byte length of `json_buf`.
      * | @param[in] trim_spaces Non-zero to strip trailing COBOL `PIC
      * X` spaces.
      * | @param[out] out_val Receives root JSON value handle on
      * success.
      * | @param[out] out_diag Optional parse diagnostic output (may be
      * `NULL`).
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-JSON-PARSE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_json_parse.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-JSON-PARSE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 PIC X(24).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-JSON-PARSE Invoke C symbol
      * cobol_serde_json_parse.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_json_parse"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-JSON-PARSE.

      * | @brief Parses UTF-8 JSON bytes with configurable options
      * (comments, dup keys,
      * | depth).
      * | @param[in] json_buf Input UTF-8 JSON buffer.
      * | @param[in] json_len Byte length of `json_buf`.
      * | @param[in] trim_spaces Non-zero to strip trailing spaces.
      * | @param[in] opts Optional parser options (`NULL` uses strict
      * defaults).
      * | @param[out] out_val Receives root JSON value handle on
      * success.
      * | @param[out] out_diag Optional parse diagnostic output (may be
      * `NULL`).
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-JSON-PARSE-OPTS
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_json_parse_opts.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-JSON-PARSE-OPTS.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 PIC X(24).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-JSON-PARSE-OPTS Invoke C symbol
      * cobol_serde_json_parse_opts.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_json_parse_opts"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY REFERENCE LS-ARG-4
           BY REFERENCE LS-ARG-5
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-JSON-PARSE-OPTS.

      * | @brief Reads a file from disk and parses its JSON content.
      * | @param[in] path_buf File path buffer (`PIC X` space-trimmed).
      * | @param[in] path_len Byte length of `path_buf`.
      * | @param[out] out_val Receives root JSON value handle on
      * success.
      * | @param[out] out_diag Optional parse diagnostic output (may be
      * `NULL`).
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-JSON-PARSE-FILE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_json_parse_file.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-JSON-PARSE-FILE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(24).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-JSON-PARSE-FILE Invoke C symbol
      * cobol_serde_json_parse_file.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_json_parse_file"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-JSON-PARSE-FILE.

      * | @brief Allocates a new empty JSON object value handle.
      * | @param[out] out_val Receives new `cobol_serde_val_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-NEW-OBJECT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_new_object.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-NEW-OBJECT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-NEW-OBJECT Invoke C symbol
      * cobol_serde_val_new_object.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_new_object"
           USING
           BY REFERENCE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-NEW-OBJECT.

      * | @brief Allocates a new empty JSON array value handle.
      * | @param[out] out_val Receives new `cobol_serde_val_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-NEW-ARRAY
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_new_array.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-NEW-ARRAY.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-NEW-ARRAY Invoke C symbol
      * cobol_serde_val_new_array.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_new_array"
           USING
           BY REFERENCE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-NEW-ARRAY.

      * | @brief Allocates a new JSON `null` value handle.
      * | @param[out] out_val Receives new `cobol_serde_val_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-NEW-NULL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_new_null.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-NEW-NULL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-NEW-NULL Invoke C symbol
      * cobol_serde_val_new_null.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_new_null"
           USING
           BY REFERENCE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-NEW-NULL.

      * | @brief Allocates a new JSON boolean value handle.
      * | @param[in] flag Boolean value (`0` = false, non-zero = true).
      * | @param[out] out_val Receives new `cobol_serde_val_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-NEW-BOOL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_new_bool.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-NEW-BOOL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-NEW-BOOL Invoke C symbol
      * cobol_serde_val_new_bool.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_new_bool"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-NEW-BOOL.

      * | @brief Allocates a new JSON `double` number value handle.
      * | @param[in] num IEEE-754 double numeric value.
      * | @param[out] out_val Receives new `cobol_serde_val_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-NEW-F64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_new_f64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-NEW-F64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE COMP-2.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-NEW-F64 Invoke C symbol
      * cobol_serde_val_new_f64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_new_f64"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-NEW-F64.

      * | @brief Allocates a new JSON signed 64-bit integer value
      * handle.
      * | @param[in] num Signed 64-bit integer value.
      * | @param[out] out_val Receives new `cobol_serde_val_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-NEW-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_new_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-NEW-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-NEW-I64 Invoke C symbol
      * cobol_serde_val_new_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_new_i64"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-NEW-I64.

      * | @brief Allocates a new JSON unsigned 64-bit integer value
      * handle.
      * | @param[in] num Unsigned 64-bit integer value.
      * | @param[out] out_val Receives new `cobol_serde_val_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-NEW-U64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_new_u64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-NEW-U64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE BINARY-DOUBLE UNSIGNED.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-NEW-U64 Invoke C symbol
      * cobol_serde_val_new_u64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_new_u64"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-NEW-U64.

      * | @brief Allocates a new JSON signed 128-bit integer value
      * handle.
      * | @param[in] num Pointer to signed 128-bit integer value.
      * | @param[out] out_val Receives new `cobol_serde_val_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-NEW-I128
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_new_i128.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-NEW-I128.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 PIC X(16).
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-NEW-I128 Invoke C symbol
      * cobol_serde_val_new_i128.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_new_i128"
           USING
           BY REFERENCE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-NEW-I128.

      * | @brief Allocates a new JSON unsigned 128-bit integer value
      * handle.
      * | @param[in] num Pointer to unsigned 128-bit integer value.
      * | @param[out] out_val Receives new `cobol_serde_val_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-NEW-U128
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_new_u128.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-NEW-U128.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 PIC X(16).
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-NEW-U128 Invoke C symbol
      * cobol_serde_val_new_u128.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_new_u128"
           USING
           BY REFERENCE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-NEW-U128.

      * | @brief Allocates a lossless JSON decimal number handle
      * preserving
      * | `raw_num_str`.
      * | @param[in] dec Exact 38-digit decimal structure.
      * | @param[out] out_val Receives new `cobol_serde_val_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-NEW-DECIMAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_new_decimal.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-NEW-DECIMAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 PIC X(44).
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-NEW-DECIMAL Invoke C symbol
      * cobol_serde_val_new_decimal.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_new_decimal"
           USING
           BY REFERENCE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-NEW-DECIMAL.

      * | @brief Allocates a new JSON string value handle from a `PIC X`
      * buffer.
      * | @param[in] str_buf Input UTF-8 string buffer.
      * | @param[in] str_len Byte length of `str_buf`.
      * | @param[in] trim_spaces Non-zero to strip trailing spaces.
      * | @param[out] out_val Receives new `cobol_serde_val_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-NEW-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_new_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-NEW-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-NEW-STR Invoke C symbol
      * cobol_serde_val_new_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_new_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-NEW-STR.

      * | @brief Allocates a NUL-preserving JSON string value handle of
      * exact length.
      * | @param[in] raw_bytes Source bytes (may contain embedded NULs).
      * | @param[in] byte_len Exact byte length to copy.
      * | @param[out] out_val Receives new `cobol_serde_val_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-NEW-BYTES-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_new_bytes_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-NEW-BYTES-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-NEW-BYTES-STR Invoke C symbol
      * cobol_serde_val_new_bytes_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_new_bytes_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-NEW-BYTES-STR.

      * | @brief Frees a `cobol_serde_val_t` handle (and owned
      * `JSON_Value` if
      * | `is_owned`).
      * | @param[in] val Handle to release.
      * | @return `COBOL_SERDE_OK` or handle error code.
      * @module COBOL-SERDE-VAL-FREE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_free.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-FREE Invoke C symbol
      * cobol_serde_val_free.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_free"
           USING
           BY VALUE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-FREE.

      * | @brief Frees a `cobol_serde_obj_t` view wrapper handle (does
      * not free DOM).
      * | @param[in] obj Object view handle to release.
      * | @return `COBOL_SERDE_OK` or handle error code.
      * @module COBOL-SERDE-OBJ-FREE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_free.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-FREE Invoke C symbol
      * cobol_serde_obj_free.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_free"
           USING
           BY VALUE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-FREE.

      * | @brief Frees a `cobol_serde_arr_t` view wrapper handle (does
      * not free DOM).
      * | @param[in] arr Array view handle to release.
      * | @return `COBOL_SERDE_OK` or handle error code.
      * @module COBOL-SERDE-ARR-FREE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_free.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-FREE Invoke C symbol
      * cobol_serde_arr_free.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_free"
           USING
           BY VALUE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-FREE.

      * | @brief Deep-clones a JSON value tree into an owned
      * `cobol_serde_val_t`.
      * | @param[in] val Source JSON value handle.
      * | @param[out] out_copy Receives newly allocated deep copy
      * handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-DEEP-COPY
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_deep_copy.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-DEEP-COPY.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-DEEP-COPY Invoke C symbol
      * cobol_serde_val_deep_copy.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_deep_copy"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-DEEP-COPY.

      * | @brief Tests structural equality of two JSON value trees.
      * | @param[in] a First JSON value handle.
      * | @param[in] b Second JSON value handle.
      * | @param[out] out_eq Receives `1` if structurally equal, `0`
      * otherwise.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-EQUALS
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_equals.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-EQUALS.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-EQUALS Invoke C symbol
      * cobol_serde_val_equals.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_equals"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-EQUALS.

      * | @brief Inspects the value kind of `val`.
      * | @param[in] val JSON value handle.
      * | @param[out] out_type Receives `cobol_serde_json_type_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-GET-TYPE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_get_type.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-GET-TYPE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-GET-TYPE Invoke C symbol
      * cobol_serde_val_get_type.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_get_type"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-GET-TYPE.

      * | @brief Retrieves parsed 1-based line, column, and 0-based byte
      * offset of
      * | `val`.
      * | @param[in] val JSON value handle.
      * | @param[out] out_line Receives 1-based source line (or `NULL`).
      * | @param[out] out_col Receives 1-based source column (or
      * `NULL`).
      * | @param[out] out_offset Receives 0-based byte offset (or
      * `NULL`).
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-GET-LOCATION
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_get_location.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-GET-LOCATION.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-GET-LOCATION Invoke C symbol
      * cobol_serde_val_get_location.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_get_location"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           BY REFERENCE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-GET-LOCATION.

      * | @brief Extracts a boolean (`0` or `1`) from `val`.
      * | @param[in] val JSON boolean handle.
      * | @param[out] out_bool Receives `0` or `1`.
      * | @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_TYPE_MISMATCH`.
      * @module COBOL-SERDE-VAL-GET-BOOL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_get_bool.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-GET-BOOL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-GET-BOOL Invoke C symbol
      * cobol_serde_val_get_bool.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_get_bool"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-GET-BOOL.

      * | @brief Extracts a `double` from a JSON number handle.
      * | @param[in] val JSON number handle.
      * | @param[out] out_num Receives IEEE-754 `double`.
      * | @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_TYPE_MISMATCH`.
      * @module COBOL-SERDE-VAL-GET-F64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_get_f64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-GET-F64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE COMP-2.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-GET-F64 Invoke C symbol
      * cobol_serde_val_get_f64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_get_f64"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-GET-F64.

      * | @brief Extracts a lossless signed 64-bit integer from a JSON
      * number handle.
      * | @param[in] val JSON number handle.
      * | @param[out] out_num Receives signed 64-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-GET-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_get_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-GET-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-GET-I64 Invoke C symbol
      * cobol_serde_val_get_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_get_i64"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-GET-I64.

      * | @brief Extracts a lossless unsigned 64-bit integer from a JSON
      * number handle.
      * | @param[in] val JSON number handle.
      * | @param[out] out_num Receives unsigned 64-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-GET-U64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_get_u64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-GET-U64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-DOUBLE UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-GET-U64 Invoke C symbol
      * cobol_serde_val_get_u64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_get_u64"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-GET-U64.

      * | @brief Extracts a signed 128-bit integer from a JSON number
      * handle.
      * | @param[in] val JSON number handle.
      * | @param[out] out_num Receives signed 128-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-GET-I128
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_get_i128.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-GET-I128.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 PIC X(16).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-GET-I128 Invoke C symbol
      * cobol_serde_val_get_i128.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_get_i128"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-GET-I128.

      * | @brief Extracts an unsigned 128-bit integer from a JSON number
      * handle.
      * | @param[in] val JSON number handle.
      * | @param[out] out_num Receives unsigned 128-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-GET-U128
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_get_u128.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-GET-U128.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 PIC X(16).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-GET-U128 Invoke C symbol
      * cobol_serde_val_get_u128.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_get_u128"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-GET-U128.

      * | @brief Extracts a lossless 38-digit decimal from a JSON number
      * or numeric
      * | string.
      * | @param[in] val JSON number handle.
      * | @param[out] out_dec Receives exact `cobol_serde_decimal_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-GET-DECIMAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_get_decimal.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-GET-DECIMAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-GET-DECIMAL Invoke C symbol
      * cobol_serde_val_get_decimal.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_get_decimal"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-GET-DECIMAL.

      * | @brief Copies the exact raw numeric token string of a JSON
      * number into
      * | `out_buf`.
      * | @param[in] val JSON number handle.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact numeric literal length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-GET-RAW-NU-925
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_get_raw_num_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-GET-RAW-NU-925.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-GET-RAW-NU-925 Invoke C symbol
      * cobol_serde_val_get_raw_num_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_get_raw_num_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-GET-RAW-NU-925.

      * | @brief Copies a JSON string value (preserving embedded NULs)
      * into `out_buf`.
      * | @param[in] val JSON string handle.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact string byte length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-GET-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_get_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-GET-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-GET-STR Invoke C symbol
      * cobol_serde_val_get_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_get_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-GET-STR.

      * | @brief Retrieves the exact byte length of a JSON string value.
      * | @param[in] val JSON string handle.
      * | @param[out] out_len Receives explicit byte length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-VAL-GET-STR-LEN
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_get_str_len.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-GET-STR-LEN.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-GET-STR-LEN Invoke C symbol
      * cobol_serde_val_get_str_len.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_get_str_len"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-GET-STR-LEN.

      * | @brief Borrows a `cobol_serde_obj_t` view handle from a JSON
      * object value.
      * | @param[in] val JSON object value handle.
      * | @param[out] out_obj Receives view handle (free with
      * `cobol_serde_obj_free`).
      * | @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_TYPE_MISMATCH`.
      * @module COBOL-SERDE-VAL-AS-OBJECT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_as_object.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-AS-OBJECT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-AS-OBJECT Invoke C symbol
      * cobol_serde_val_as_object.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_as_object"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-AS-OBJECT.

      * | @brief Borrows a `cobol_serde_arr_t` view handle from a JSON
      * array value.
      * | @param[in] val JSON array value handle.
      * | @param[out] out_arr Receives view handle (free with
      * `cobol_serde_arr_free`).
      * | @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_TYPE_MISMATCH`.
      * @module COBOL-SERDE-VAL-AS-ARRAY
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_val_as_array.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-VAL-AS-ARRAY.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-VAL-AS-ARRAY Invoke C symbol
      * cobol_serde_val_as_array.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_val_as_array"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-VAL-AS-ARRAY.

      * | @brief Borrows the wrapping `cobol_serde_val_t` of a
      * `cobol_serde_obj_t`.
      * | @param[in] obj JSON object view handle.
      * | @param[out] out_val Receives borrowed `cobol_serde_val_t`
      * (`is_owned == 0`).
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-TO-VAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_to_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-TO-VAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-TO-VAL Invoke C symbol
      * cobol_serde_obj_to_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_to_val"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-TO-VAL.

      * | @brief Borrows the wrapping `cobol_serde_val_t` of a
      * `cobol_serde_arr_t`.
      * | @param[in] arr JSON array view handle.
      * | @param[out] out_val Receives borrowed `cobol_serde_val_t`
      * (`is_owned == 0`).
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-TO-VAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_to_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-TO-VAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-TO-VAL Invoke C symbol
      * cobol_serde_arr_to_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_to_val"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-TO-VAL.

      * | @brief Returns the number of key-value pairs in `obj`.
      * | @param[in] obj JSON object handle.
      * | @param[out] out_count Receives member count.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-COUNT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_count.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-COUNT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-COUNT Invoke C symbol
      * cobol_serde_obj_count.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_count"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-COUNT.

      * | @brief Copies the member key name at 0-based index `idx` into
      * `out_buf`.
      * | @param[in] obj JSON object handle.
      * | @param[in] idx 0-based entry index.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact key length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-NAME-AT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_name_at.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-NAME-AT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-NAME-AT Invoke C symbol
      * cobol_serde_obj_name_at.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_name_at"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-NAME-AT.

      * | @brief Borrows the member value at 0-based index `idx` in
      * `obj`.
      * | @param[in] obj JSON object handle.
      * | @param[in] idx 0-based entry index.
      * | @param[out] out_val Receives borrowed `cobol_serde_val_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-VAL-AT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_val_at.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-VAL-AT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-VAL-AT Invoke C symbol
      * cobol_serde_obj_val_at.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_val_at"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-VAL-AT.

      * | @brief Checks whether `key` exists in `obj`.
      * | @param[in] obj JSON object handle.
      * | @param[in] key Key buffer (trailing spaces trimmed).
      * | @param[in] key_len Byte length of `key`.
      * | @param[out] out_has Receives `1` if present, `0` otherwise.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-HAS
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_has.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-HAS.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-HAS Invoke C symbol
      * cobol_serde_obj_has.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_has"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-HAS.

      * | @brief Checks whether `key` exists in `obj` with
      * `expected_type`.
      * | @param[in] obj JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[in] expected_type Expected `cobol_serde_json_type_t`.
      * | @param[out] out_has Receives `1` if matched, `0` otherwise.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-HAS-TYPE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_has_type.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-HAS-TYPE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-HAS-TYPE Invoke C symbol
      * cobol_serde_obj_has_type.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_has_type"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-HAS-TYPE.

      * | @brief Checks whether dot-separated `path` exists in `obj`.
      * | @param[in] obj JSON object handle.
      * | @param[in] path Dot-separated path buffer.
      * | @param[in] path_len Byte length of `path`.
      * | @param[out] out_has Receives `1` if present, `0` otherwise.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-DOTHAS
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_dothas.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-DOTHAS.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-DOTHAS Invoke C symbol
      * cobol_serde_obj_dothas.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_dothas"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-DOTHAS.

      * | @brief Borrows child value for `key` in `obj`.
      * | @param[in] obj JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[out] out_val Receives borrowed `cobol_serde_val_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-GET-VAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_get_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-GET-VAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-GET-VAL Invoke C symbol
      * cobol_serde_obj_get_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_get_val"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-GET-VAL.

      * | @brief Borrows child object for `key` in `obj`.
      * | @param[in] obj JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[out] out_child Receives borrowed `cobol_serde_obj_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-GET-OBJ
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_get_obj.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-GET-OBJ.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-GET-OBJ Invoke C symbol
      * cobol_serde_obj_get_obj.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_get_obj"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-GET-OBJ.

      * | @brief Borrows child array for `key` in `obj`.
      * | @param[in] obj JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[out] out_arr Receives borrowed `cobol_serde_arr_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-GET-ARR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_get_arr.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-GET-ARR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-GET-ARR Invoke C symbol
      * cobol_serde_obj_get_arr.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_get_arr"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-GET-ARR.

      * | @brief Reads string member `key` from `obj` into `out_buf`.
      * | @param[in] obj JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact string length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-GET-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_get_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-GET-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-GET-STR Invoke C symbol
      * cobol_serde_obj_get_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_get_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY REFERENCE LS-ARG-5
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-GET-STR.

      * | @brief Reads boolean member `key` from `obj`.
      * | @param[in] obj JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[out] out_bool Receives `0` or `1`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-GET-BOOL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_get_bool.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-GET-BOOL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-GET-BOOL Invoke C symbol
      * cobol_serde_obj_get_bool.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_get_bool"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-GET-BOOL.

      * | @brief Reads `double` member `key` from `obj`.
      * | @param[in] obj JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[out] out_num Receives `double` value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-GET-F64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_get_f64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-GET-F64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE COMP-2.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-GET-F64 Invoke C symbol
      * cobol_serde_obj_get_f64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_get_f64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-GET-F64.

      * | @brief Reads signed 64-bit integer member `key` from `obj`.
      * | @param[in] obj JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[out] out_num Receives signed 64-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-GET-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_get_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-GET-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-GET-I64 Invoke C symbol
      * cobol_serde_obj_get_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_get_i64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-GET-I64.

      * | @brief Reads unsigned 64-bit integer member `key` from `obj`.
      * | @param[in] obj JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[out] out_num Receives unsigned 64-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-GET-U64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_get_u64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-GET-U64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-DOUBLE UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-GET-U64 Invoke C symbol
      * cobol_serde_obj_get_u64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_get_u64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-GET-U64.

      * | @brief Reads signed 128-bit integer member `key` from `obj`.
      * | @param[in] obj JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[out] out_num Receives signed 128-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-GET-I128
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_get_i128.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-GET-I128.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-GET-I128 Invoke C symbol
      * cobol_serde_obj_get_i128.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_get_i128"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-GET-I128.

      * | @brief Reads unsigned 128-bit integer member `key` from `obj`.
      * | @param[in] obj JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[out] out_num Receives unsigned 128-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-GET-U128
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_get_u128.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-GET-U128.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-GET-U128 Invoke C symbol
      * cobol_serde_obj_get_u128.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_get_u128"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-GET-U128.

      * | @brief Reads lossless 38-digit decimal member `key` from
      * `obj`.
      * | @param[in] obj JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[out] out_dec Receives exact decimal value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-GET-DECIMAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_get_decimal.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-GET-DECIMAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-GET-DECIMAL Invoke C symbol
      * cobol_serde_obj_get_decimal.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_get_decimal"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-GET-DECIMAL.

      * | @brief Sets deep-copied `val` at `key` in `obj`.
      * | @param[in,out] obj Target JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[in] val Source JSON value handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-SET-VAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_set_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-SET-VAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-SET-VAL Invoke C symbol
      * cobol_serde_obj_set_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_set_val"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-SET-VAL.

      * | @brief Sets `null` at `key` in `obj`.
      * | @param[in,out] obj Target JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-SET-NULL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_set_null.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-SET-NULL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-SET-NULL Invoke C symbol
      * cobol_serde_obj_set_null.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_set_null"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-SET-NULL.

      * | @brief Sets boolean `flag` at `key` in `obj`.
      * | @param[in,out] obj Target JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[in] flag Boolean value (`0` or non-zero).
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-SET-BOOL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_set_bool.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-SET-BOOL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-SET-BOOL Invoke C symbol
      * cobol_serde_obj_set_bool.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_set_bool"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-SET-BOOL.

      * | @brief Sets space-trimmed string `val_buf` at `key` in `obj`.
      * | @param[in,out] obj Target JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[in] val_buf String value buffer.
      * | @param[in] val_len Byte length of `val_buf`.
      * | @param[in] trim_spaces Non-zero to strip trailing spaces.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-SET-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_set_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-SET-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-SET-STR Invoke C symbol
      * cobol_serde_obj_set_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_set_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-SET-STR.

      * | @brief Sets NUL-preserving raw string bytes at `key` in `obj`.
      * | @param[in,out] obj Target JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[in] raw_bytes Raw string bytes.
      * | @param[in] byte_len Exact byte length of `raw_bytes`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-SET-STR-RAW
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_set_str_raw.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-SET-STR-RAW.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-SET-STR-RAW Invoke C symbol
      * cobol_serde_obj_set_str_raw.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_set_str_raw"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-SET-STR-RAW.

      * | @brief Sets `double` `num` at `key` in `obj`.
      * | @param[in,out] obj Target JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[in] num Numeric value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-SET-F64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_set_f64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-SET-F64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE COMP-2.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-SET-F64 Invoke C symbol
      * cobol_serde_obj_set_f64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_set_f64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-SET-F64.

      * | @brief Sets signed 64-bit integer `num` at `key` in `obj`.
      * | @param[in,out] obj Target JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[in] num Signed 64-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-SET-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_set_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-SET-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-SET-I64 Invoke C symbol
      * cobol_serde_obj_set_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_set_i64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-SET-I64.

      * | @brief Sets unsigned 64-bit integer `num` at `key` in `obj`.
      * | @param[in,out] obj Target JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[in] num Unsigned 64-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-SET-U64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_set_u64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-SET-U64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-DOUBLE UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-SET-U64 Invoke C symbol
      * cobol_serde_obj_set_u64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_set_u64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-SET-U64.

      * | @brief Sets signed 128-bit integer `num` at `key` in `obj`.
      * | @param[in,out] obj Target JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[in] num Signed 128-bit integer pointer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-SET-I128
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_set_i128.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-SET-I128.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-SET-I128 Invoke C symbol
      * cobol_serde_obj_set_i128.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_set_i128"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-SET-I128.

      * | @brief Sets unsigned 128-bit integer `num` at `key` in `obj`.
      * | @param[in,out] obj Target JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[in] num Unsigned 128-bit integer pointer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-SET-U128
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_set_u128.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-SET-U128.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-SET-U128 Invoke C symbol
      * cobol_serde_obj_set_u128.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_set_u128"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-SET-U128.

      * | @brief Sets lossless 38-digit decimal `dec` at `key` in `obj`.
      * | @param[in,out] obj Target JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @param[in] dec Exact decimal value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-SET-DECIMAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_set_decimal.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-SET-DECIMAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-SET-DECIMAL Invoke C symbol
      * cobol_serde_obj_set_decimal.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_set_decimal"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-SET-DECIMAL.

      * | @brief Borrows value along dot-separated `path` in `obj`.
      * | @param[in] obj Root JSON object handle.
      * | @param[in] path Dot-separated path buffer.
      * | @param[in] path_len Byte length of `path`.
      * | @param[out] out_val Receives borrowed `cobol_serde_val_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-DOTGET-VAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_dotget_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-DOTGET-VAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-DOTGET-VAL Invoke C symbol
      * cobol_serde_obj_dotget_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_dotget_val"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-DOTGET-VAL.

      * | @brief Reads string along dot-separated `path` in `obj`.
      * | @param[in] obj Root JSON object handle.
      * | @param[in] path Dot-separated path buffer.
      * | @param[in] path_len Byte length of `path`.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact string length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-DOTGET-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_dotget_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-DOTGET-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-DOTGET-STR Invoke C symbol
      * cobol_serde_obj_dotget_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_dotget_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY REFERENCE LS-ARG-5
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-DOTGET-STR.

      * | @brief Reads signed 64-bit integer along dot-separated `path`
      * in `obj`.
      * | @param[in] obj Root JSON object handle.
      * | @param[in] path Dot-separated path buffer.
      * | @param[in] path_len Byte length of `path`.
      * | @param[out] out_num Receives signed 64-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-DOTGET-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_dotget_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-DOTGET-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-DOTGET-I64 Invoke C symbol
      * cobol_serde_obj_dotget_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_dotget_i64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-DOTGET-I64.

      * | @brief Reads `double` along dot-separated `path` in `obj`.
      * | @param[in] obj Root JSON object handle.
      * | @param[in] path Dot-separated path buffer.
      * | @param[in] path_len Byte length of `path`.
      * | @param[out] out_num Receives `double`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-DOTGET-F64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_dotget_f64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-DOTGET-F64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE COMP-2.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-DOTGET-F64 Invoke C symbol
      * cobol_serde_obj_dotget_f64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_dotget_f64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-DOTGET-F64.

      * | @brief Reads boolean along dot-separated `path` in `obj`.
      * | @param[in] obj Root JSON object handle.
      * | @param[in] path Dot-separated path buffer.
      * | @param[in] path_len Byte length of `path`.
      * | @param[out] out_bool Receives `0` or `1`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-DOTGET-BOOL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_dotget_bool.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-DOTGET-BOOL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-DOTGET-BOOL Invoke C symbol
      * cobol_serde_obj_dotget_bool.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_dotget_bool"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-DOTGET-BOOL.

      * | @brief Reads lossless 38-digit decimal along dot-separated
      * `path` in `obj`.
      * | @param[in] obj Root JSON object handle.
      * | @param[in] path Dot-separated path buffer.
      * | @param[in] path_len Byte length of `path`.
      * | @param[out] out_dec Receives exact decimal value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-DOTGET-DECIMAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_dotget_decimal.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-DOTGET-DECIMAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-DOTGET-DECIMAL Invoke C symbol
      * cobol_serde_obj_dotget_decimal.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_dotget_decimal"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-DOTGET-DECIMAL.

      * | @brief Sets deep-copied `val` along dot-separated `path` in
      * `obj`.
      * | @param[in,out] obj Root JSON object handle.
      * | @param[in] path Dot-separated path buffer.
      * | @param[in] path_len Byte length of `path`.
      * | @param[in] val Source JSON value handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-DOTSET-VAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_dotset_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-DOTSET-VAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-DOTSET-VAL Invoke C symbol
      * cobol_serde_obj_dotset_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_dotset_val"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-DOTSET-VAL.

      * | @brief Sets `null` along dot-separated `path` in `obj`.
      * | @param[in,out] obj Root JSON object handle.
      * | @param[in] path Dot-separated path buffer.
      * | @param[in] path_len Byte length of `path`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-DOTSET-NULL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_dotset_null.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-DOTSET-NULL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-DOTSET-NULL Invoke C symbol
      * cobol_serde_obj_dotset_null.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_dotset_null"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-DOTSET-NULL.

      * | @brief Sets boolean `flag` along dot-separated `path` in
      * `obj`.
      * | @param[in,out] obj Root JSON object handle.
      * | @param[in] path Dot-separated path buffer.
      * | @param[in] path_len Byte length of `path`.
      * | @param[in] flag Boolean value (`0` or non-zero).
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-DOTSET-BOOL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_dotset_bool.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-DOTSET-BOOL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-DOTSET-BOOL Invoke C symbol
      * cobol_serde_obj_dotset_bool.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_dotset_bool"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-DOTSET-BOOL.

      * | @brief Sets string `val_buf` along dot-separated `path` in
      * `obj`.
      * | @param[in,out] obj Root JSON object handle.
      * | @param[in] path Dot-separated path buffer.
      * | @param[in] path_len Byte length of `path`.
      * | @param[in] val_buf String value buffer.
      * | @param[in] val_len Byte length of `val_buf`.
      * | @param[in] trim_spaces Non-zero to strip trailing spaces.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-DOTSET-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_dotset_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-DOTSET-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-DOTSET-STR Invoke C symbol
      * cobol_serde_obj_dotset_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_dotset_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-DOTSET-STR.

      * | @brief Sets `double` `num` along dot-separated `path` in
      * `obj`.
      * | @param[in,out] obj Root JSON object handle.
      * | @param[in] path Dot-separated path buffer.
      * | @param[in] path_len Byte length of `path`.
      * | @param[in] num Numeric value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-DOTSET-F64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_dotset_f64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-DOTSET-F64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE COMP-2.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-DOTSET-F64 Invoke C symbol
      * cobol_serde_obj_dotset_f64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_dotset_f64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-DOTSET-F64.

      * | @brief Sets signed 64-bit integer `num` along dot-separated
      * `path` in `obj`.
      * | @param[in,out] obj Root JSON object handle.
      * | @param[in] path Dot-separated path buffer.
      * | @param[in] path_len Byte length of `path`.
      * | @param[in] num Signed 64-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-DOTSET-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_dotset_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-DOTSET-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-DOTSET-I64 Invoke C symbol
      * cobol_serde_obj_dotset_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_dotset_i64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-DOTSET-I64.

      * | @brief Sets lossless 38-digit decimal `dec` along
      * dot-separated `path` in
      * | `obj`.
      * | @param[in,out] obj Root JSON object handle.
      * | @param[in] path Dot-separated path buffer.
      * | @param[in] path_len Byte length of `path`.
      * | @param[in] dec Exact decimal value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-DOTSET-DECIMAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_dotset_decimal.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-DOTSET-DECIMAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-DOTSET-DECIMAL Invoke C symbol
      * cobol_serde_obj_dotset_decimal.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_dotset_decimal"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-DOTSET-DECIMAL.

      * | @brief Removes member `key` from `obj`.
      * | @param[in,out] obj Target JSON object handle.
      * | @param[in] key Key buffer.
      * | @param[in] key_len Byte length of `key`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-REMOVE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_remove.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-REMOVE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-REMOVE Invoke C symbol
      * cobol_serde_obj_remove.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_remove"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-REMOVE.

      * | @brief Removes member along dot-separated `path` from `obj`.
      * | @param[in,out] obj Target JSON object handle.
      * | @param[in] path Dot-separated path buffer.
      * | @param[in] path_len Byte length of `path`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-DOTREMOVE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_dotremove.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-DOTREMOVE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-DOTREMOVE Invoke C symbol
      * cobol_serde_obj_dotremove.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_dotremove"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-DOTREMOVE.

      * | @brief Removes all members from `obj`.
      * | @param[in,out] obj Target JSON object handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-OBJ-CLEAR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_obj_clear.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-OBJ-CLEAR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-OBJ-CLEAR Invoke C symbol
      * cobol_serde_obj_clear.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_obj_clear"
           USING
           BY VALUE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-OBJ-CLEAR.

      * | @brief Returns the number of elements in `arr`.
      * | @param[in] arr JSON array handle.
      * | @param[out] out_count Receives element count.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-COUNT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_count.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-COUNT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-COUNT Invoke C symbol
      * cobol_serde_arr_count.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_count"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-COUNT.

      * | @brief Borrows element at 0-based index `idx` in `arr`.
      * | @param[in] arr JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[out] out_val Receives borrowed `cobol_serde_val_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-GET-VAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_get_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-GET-VAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-GET-VAL Invoke C symbol
      * cobol_serde_arr_get_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_get_val"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-GET-VAL.

      * | @brief Borrows object element at 0-based index `idx` in `arr`.
      * | @param[in] arr JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[out] out_obj Receives borrowed `cobol_serde_obj_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-GET-OBJ
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_get_obj.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-GET-OBJ.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-GET-OBJ Invoke C symbol
      * cobol_serde_arr_get_obj.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_get_obj"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-GET-OBJ.

      * | @brief Borrows nested array element at 0-based index `idx` in
      * `arr`.
      * | @param[in] arr JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[out] out_child Receives borrowed `cobol_serde_arr_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-GET-ARR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_get_arr.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-GET-ARR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-GET-ARR Invoke C symbol
      * cobol_serde_arr_get_arr.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_get_arr"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-GET-ARR.

      * | @brief Copies string element at 0-based index `idx` in `arr`
      * into `out_buf`.
      * | @param[in] arr JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact string length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-GET-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_get_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-GET-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-GET-STR Invoke C symbol
      * cobol_serde_arr_get_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_get_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-GET-STR.

      * | @brief Reads boolean element at 0-based index `idx` in `arr`.
      * | @param[in] arr JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[out] out_bool Receives `0` or `1`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-GET-BOOL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_get_bool.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-GET-BOOL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-GET-BOOL Invoke C symbol
      * cobol_serde_arr_get_bool.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_get_bool"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-GET-BOOL.

      * | @brief Reads `double` element at 0-based index `idx` in `arr`.
      * | @param[in] arr JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[out] out_num Receives `double`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-GET-F64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_get_f64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-GET-F64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE COMP-2.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-GET-F64 Invoke C symbol
      * cobol_serde_arr_get_f64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_get_f64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-GET-F64.

      * | @brief Reads signed 64-bit integer element at 0-based index
      * `idx` in `arr`.
      * | @param[in] arr JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[out] out_num Receives signed 64-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-GET-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_get_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-GET-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-GET-I64 Invoke C symbol
      * cobol_serde_arr_get_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_get_i64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-GET-I64.

      * | @brief Reads unsigned 64-bit integer element at 0-based index
      * `idx` in `arr`.
      * | @param[in] arr JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[out] out_num Receives unsigned 64-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-GET-U64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_get_u64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-GET-U64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-DOUBLE UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-GET-U64 Invoke C symbol
      * cobol_serde_arr_get_u64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_get_u64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-GET-U64.

      * | @brief Reads signed 128-bit integer element at 0-based index
      * `idx` in `arr`.
      * | @param[in] arr JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[out] out_num Receives signed 128-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-GET-I128
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_get_i128.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-GET-I128.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 PIC X(16).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-GET-I128 Invoke C symbol
      * cobol_serde_arr_get_i128.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_get_i128"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-GET-I128.

      * | @brief Reads unsigned 128-bit integer element at 0-based index
      * `idx` in
      * | `arr`.
      * | @param[in] arr JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[out] out_num Receives unsigned 128-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-GET-U128
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_get_u128.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-GET-U128.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 PIC X(16).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-GET-U128 Invoke C symbol
      * cobol_serde_arr_get_u128.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_get_u128"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-GET-U128.

      * | @brief Reads lossless 38-digit decimal element at 0-based
      * index `idx` in
      * | `arr`.
      * | @param[in] arr JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[out] out_dec Receives exact decimal value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-GET-DECIMAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_get_decimal.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-GET-DECIMAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-GET-DECIMAL Invoke C symbol
      * cobol_serde_arr_get_decimal.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_get_decimal"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-GET-DECIMAL.

      * | @brief Appends deep-copied `val` to `arr`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] val Source JSON value handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-APPEND-VAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_append_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-APPEND-VAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-APPEND-VAL Invoke C symbol
      * cobol_serde_arr_append_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_append_val"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-APPEND-VAL.

      * | @brief Appends `null` to `arr`.
      * | @param[in,out] arr Target JSON array handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-APPEND-NULL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_append_null.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-APPEND-NULL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-APPEND-NULL Invoke C symbol
      * cobol_serde_arr_append_null.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_append_null"
           USING
           BY VALUE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-APPEND-NULL.

      * | @brief Appends boolean `flag` to `arr`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] flag Boolean value (`0` or non-zero).
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-APPEND-BOOL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_append_bool.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-APPEND-BOOL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-APPEND-BOOL Invoke C symbol
      * cobol_serde_arr_append_bool.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_append_bool"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-APPEND-BOOL.

      * | @brief Appends string `str_buf` to `arr`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] str_buf String value buffer.
      * | @param[in] str_len Byte length of `str_buf`.
      * | @param[in] trim_spaces Non-zero to strip trailing spaces.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-APPEND-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_append_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-APPEND-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-APPEND-STR Invoke C symbol
      * cobol_serde_arr_append_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_append_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-APPEND-STR.

      * | @brief Appends `double` `num` to `arr`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] num Numeric value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-APPEND-F64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_append_f64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-APPEND-F64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE COMP-2.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-APPEND-F64 Invoke C symbol
      * cobol_serde_arr_append_f64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_append_f64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-APPEND-F64.

      * | @brief Appends signed 64-bit integer `num` to `arr`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] num Signed 64-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-APPEND-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_append_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-APPEND-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-APPEND-I64 Invoke C symbol
      * cobol_serde_arr_append_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_append_i64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-APPEND-I64.

      * | @brief Appends unsigned 64-bit integer `num` to `arr`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] num Unsigned 64-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-APPEND-U64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_append_u64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-APPEND-U64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-DOUBLE UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-APPEND-U64 Invoke C symbol
      * cobol_serde_arr_append_u64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_append_u64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-APPEND-U64.

      * | @brief Appends signed 128-bit integer `num` to `arr`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] num Signed 128-bit integer pointer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-APPEND-I128
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_append_i128.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-APPEND-I128.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 PIC X(16).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-APPEND-I128 Invoke C symbol
      * cobol_serde_arr_append_i128.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_append_i128"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-APPEND-I128.

      * | @brief Appends unsigned 128-bit integer `num` to `arr`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] num Unsigned 128-bit integer pointer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-APPEND-U128
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_append_u128.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-APPEND-U128.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 PIC X(16).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-APPEND-U128 Invoke C symbol
      * cobol_serde_arr_append_u128.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_append_u128"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-APPEND-U128.

      * | @brief Appends lossless 38-digit decimal `dec` to `arr`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] dec Exact decimal value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-APPEND-DECIMAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_append_decimal.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-APPEND-DECIMAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-APPEND-DECIMAL Invoke C symbol
      * cobol_serde_arr_append_decimal.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_append_decimal"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-APPEND-DECIMAL.

      * | @brief Inserts deep-copied `val` at 0-based `idx` in `arr`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] idx 0-based insertion index (`0 <= idx <= count`).
      * | @param[in] val Source JSON value handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-INSERT-VAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_insert_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-INSERT-VAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-INSERT-VAL Invoke C symbol
      * cobol_serde_arr_insert_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_insert_val"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-INSERT-VAL.

      * | @brief Replaces element at 0-based `idx` in `arr` with
      * deep-copied `val`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[in] val Replacement JSON value handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-REPLACE-VAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_replace_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-REPLACE-VAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-REPLACE-VAL Invoke C symbol
      * cobol_serde_arr_replace_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_replace_val"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-REPLACE-VAL.

      * | @brief Replaces element at 0-based `idx` in `arr` with `null`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-REPLACE-NULL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_replace_null.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-REPLACE-NULL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-REPLACE-NULL Invoke C symbol
      * cobol_serde_arr_replace_null.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_replace_null"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-REPLACE-NULL.

      * | @brief Replaces element at 0-based `idx` in `arr` with boolean
      * `flag`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[in] flag Boolean value (`0` or non-zero).
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-REPLACE-BOOL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_replace_bool.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-REPLACE-BOOL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-REPLACE-BOOL Invoke C symbol
      * cobol_serde_arr_replace_bool.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_replace_bool"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-REPLACE-BOOL.

      * | @brief Replaces element at 0-based `idx` in `arr` with string
      * `str_buf`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[in] str_buf String value buffer.
      * | @param[in] str_len Byte length of `str_buf`.
      * | @param[in] trim_spaces Non-zero to strip trailing spaces.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-REPLACE-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_replace_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-REPLACE-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-REPLACE-STR Invoke C symbol
      * cobol_serde_arr_replace_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_replace_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-REPLACE-STR.

      * | @brief Replaces element at 0-based `idx` in `arr` with
      * `double` `num`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[in] num Numeric value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-REPLACE-F64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_replace_f64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-REPLACE-F64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE COMP-2.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-REPLACE-F64 Invoke C symbol
      * cobol_serde_arr_replace_f64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_replace_f64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-REPLACE-F64.

      * | @brief Replaces element at 0-based `idx` in `arr` with signed
      * 64-bit `num`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[in] num Signed 64-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-REPLACE-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_replace_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-REPLACE-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-REPLACE-I64 Invoke C symbol
      * cobol_serde_arr_replace_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_replace_i64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-REPLACE-I64.

      * | @brief Replaces element at 0-based `idx` in `arr` with
      * lossless decimal
      * | `dec`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @param[in] dec Exact decimal value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-REPLACE-DE-28A
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_replace_decimal.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-REPLACE-DE-28A.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-REPLACE-DE-28A Invoke C symbol
      * cobol_serde_arr_replace_decimal.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_replace_decimal"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-REPLACE-DE-28A.

      * | @brief Removes element at 0-based `idx` from `arr`.
      * | @param[in,out] arr Target JSON array handle.
      * | @param[in] idx 0-based element index.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-REMOVE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_remove.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-REMOVE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-REMOVE Invoke C symbol
      * cobol_serde_arr_remove.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_remove"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-REMOVE.

      * | @brief Removes all elements from `arr`.
      * | @param[in,out] arr Target JSON array handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ARR-CLEAR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_arr_clear.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ARR-CLEAR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ARR-CLEAR Invoke C symbol
      * cobol_serde_arr_clear.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_arr_clear"
           USING
           BY VALUE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ARR-CLEAR.

      * | @brief Computes exact serialized JSON byte length (excluding
      * NUL terminator).
      * | @param[in] val Root JSON value handle.
      * | @param[in] mode Formatting mode (`COMPACT`, `PRETTY`,
      * `CANONICAL_JCS`).
      * | @param[out] out_bytes Receives required character byte count.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-JSON-SERIALIZE-E70
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_json_serialized_size.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-JSON-SERIALIZE-E70.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-JSON-SERIALIZE-E70 Invoke C symbol
      * cobol_serde_json_serialized_size.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_json_serialized_size"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-JSON-SERIALIZE-E70.

      * | @brief Serializes `val` into a space-padded `PIC X` buffer.
      * | @param[in] val Root JSON value handle.
      * | @param[in] mode Formatting mode (`COMPACT`, `PRETTY`,
      * `CANONICAL_JCS`).
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact serialized JSON length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-JSON-SERIALIZE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_json_serialize.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-JSON-SERIALIZE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-JSON-SERIALIZE Invoke C symbol
      * cobol_serde_json_serialize.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_json_serialize"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-JSON-SERIALIZE.

      * | @brief Serializes `val` directly to disk at `path_buf`.
      * | @param[in] val Root JSON value handle.
      * | @param[in] pretty Non-zero for pretty-printed JSON, `0` for
      * compact.
      * | @param[in] path_buf Destination file path buffer.
      * | @param[in] path_len Byte length of `path_buf`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-JSON-SERIALIZE-E2B
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_json_serialize_file.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-JSON-SERIALIZE-E2B.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-JSON-SERIALIZE-E2B Invoke C symbol
      * cobol_serde_json_serialize_file.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_json_serialize_file"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-JSON-SERIALIZE-E2B.

      * | @brief Parses a single NDJSON (JSON Lines) line into a
      * `cobol_serde_val_t`.
      * | @param[in] line_buf NDJSON line buffer.
      * | @param[in] line_len Byte length of `line_buf`.
      * | @param[out] out_val Receives parsed JSON value handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-NDJSON-PARSE-LINE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_ndjson_parse_line.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-NDJSON-PARSE-LINE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-NDJSON-PARSE-LINE Invoke C symbol
      * cobol_serde_ndjson_parse_line.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_ndjson_parse_line"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-NDJSON-PARSE-LINE.

      * | @brief Parses a multi-line NDJSON document into a JSON array
      * value handle.
      * | @param[in] ndjson_buf Multi-line NDJSON text buffer.
      * | @param[in] ndjson_len Byte length of `ndjson_buf`.
      * | @param[out] out_arr_val Receives parsed JSON array value
      * handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-NDJSON-PARSE-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_ndjson_parse_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-NDJSON-PARSE-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-NDJSON-PARSE-STR Invoke C symbol
      * cobol_serde_ndjson_parse_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_ndjson_parse_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-NDJSON-PARSE-STR.

      * | @brief Serializes a JSON array (`arr`) into newline-delimited
      * JSON (`\n`).
      * | @param[in] arr Source JSON array handle.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact NDJSON byte length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-NDJSON-SERIALIZE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_ndjson_serialize.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-NDJSON-SERIALIZE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-NDJSON-SERIALIZE Invoke C symbol
      * cobol_serde_ndjson_serialize.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_ndjson_serialize"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-NDJSON-SERIALIZE.

      * | @brief Escapes a raw reference token per RFC 6901 (`~` ->
      * `~0`, `/` -> `~1`).
      * | @param[in] tok_buf Raw token buffer.
      * | @param[in] tok_len Byte length of `tok_buf`.
      * | @param[in] trim_spaces Non-zero to strip trailing spaces.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives escaped token length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-PTR-ESCAPE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_ptr_escape.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-PTR-ESCAPE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-PTR-ESCAPE Invoke C symbol
      * cobol_serde_ptr_escape.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_ptr_escape"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY REFERENCE LS-ARG-5
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-PTR-ESCAPE.

      * | @brief Unescapes an RFC 6901 reference token (`~1` -> `/`,
      * `~0` -> `~`).
      * | @param[in] tok_buf Escaped token buffer.
      * | @param[in] tok_len Byte length of `tok_buf`.
      * | @param[in] trim_spaces Non-zero to strip trailing spaces.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives unescaped token length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-PTR-UNESCAPE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_ptr_unescape.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-PTR-UNESCAPE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-PTR-UNESCAPE Invoke C symbol
      * cobol_serde_ptr_unescape.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_ptr_unescape"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY REFERENCE LS-ARG-5
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-PTR-UNESCAPE.

      * | @brief Evaluates an RFC 6901 JSON Pointer against `root`
      * (borrowing result).
      * | @param[in] root Root JSON value handle.
      * | @param[in] ptr_buf JSON Pointer string (e.g. `""`,
      * `"/a/b/0"`).
      * | @param[in] ptr_len Byte length of `ptr_buf`.
      * | @param[out] out_val Receives borrowed `cobol_serde_val_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-PTR-GET
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_ptr_get.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-PTR-GET.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-PTR-GET Invoke C symbol
      * cobol_serde_ptr_get.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_ptr_get"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-PTR-GET.

      * | @brief Sets deep-copied `val` at RFC 6901 JSON Pointer
      * `ptr_buf` in `root`.
      * | @param[in,out] root Mutable root JSON value handle.
      * | @param[in] ptr_buf Non-empty RFC 6901 JSON Pointer path.
      * | @param[in] ptr_len Byte length of `ptr_buf`.
      * | @param[in] val Value handle to copy into `root`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-PTR-SET
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_ptr_set.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-PTR-SET.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-PTR-SET Invoke C symbol
      * cobol_serde_ptr_set.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_ptr_set"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-PTR-SET.

      * | @brief Removes the value at RFC 6901 JSON Pointer `ptr_buf` in
      * `root`.
      * | @param[in,out] root Mutable root JSON value handle.
      * | @param[in] ptr_buf Non-empty RFC 6901 JSON Pointer path.
      * | @param[in] ptr_len Byte length of `ptr_buf`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-PTR-REMOVE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_ptr_remove.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-PTR-REMOVE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-PTR-REMOVE Invoke C symbol
      * cobol_serde_ptr_remove.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_ptr_remove"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-PTR-REMOVE.

      * | @brief Evaluates RFC 9535 JSONPath `path_buf` returning first
      * matched node.
      * | @param[in] root Root JSON value handle.
      * | @param[in] path_buf JSONPath expression starting with `$`.
      * | @param[in] path_len Byte length of `path_buf`.
      * | @param[out] out_val Receives borrowed `cobol_serde_val_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-PATH-GET
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_path_get.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-PATH-GET.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-PATH-GET Invoke C symbol
      * cobol_serde_path_get.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_path_get"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-PATH-GET.

      * | @brief Evaluates RFC 9535 JSONPath `path_buf` returning owned
      * array nodelist.
      * | @param[in] root Root JSON value handle.
      * | @param[in] path_buf JSONPath expression starting with `$`.
      * | @param[in] path_len Byte length of `path_buf`.
      * | @param[out] out_arr_val Receives newly allocated JSON array
      * value handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-PATH-QUERY
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_path_query.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-PATH-QUERY.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-PATH-QUERY Invoke C symbol
      * cobol_serde_path_query.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_path_query"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-PATH-QUERY.

      * | @brief Applies RFC 7396 JSON Merge Patch `patch` to `target`.
      * | @param[in] target Baseline JSON value handle.
      * | @param[in] patch Merge Patch JSON value handle.
      * | @param[out] out_patched Receives newly allocated patched JSON
      * value handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-MERGE-PATCH
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_merge_patch.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-MERGE-PATCH.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-MERGE-PATCH Invoke C symbol
      * cobol_serde_merge_patch.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_merge_patch"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-MERGE-PATCH.

      * | @brief Applies RFC 6902 JSON Patch `patch_arr`
      * (`add`/`remove`/`test`...) to
      * | `doc`.
      * | @param[in] doc Baseline JSON value handle.
      * | @param[in] patch_arr JSON array value handle of patch
      * operations.
      * | @param[out] out_patched Receives newly allocated patched JSON
      * value handle.
      * | @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_PATCH_FAILED`.
      * @module COBOL-SERDE-APPLY-PATCH
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_apply_patch.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-APPLY-PATCH.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-APPLY-PATCH Invoke C symbol
      * cobol_serde_apply_patch.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_apply_patch"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-APPLY-PATCH.

      * | @brief Computes RFC 6902 JSON Patch operations transforming
      * `src` into `dst`.
      * | @param[in] src Source JSON value handle.
      * | @param[in] dst Destination JSON value handle.
      * | @param[out] out_patch_arr Receives newly allocated JSON array
      * value handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-DIFF-PATCH
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_diff_patch.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-DIFF-PATCH.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-DIFF-PATCH Invoke C symbol
      * cobol_serde_diff_patch.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_diff_patch"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-DIFF-PATCH.

      * | @brief Validates `instance_val` against Draft 2020-12
      * `schema_val`.
      * | @param[in] schema_val JSON Schema DOM handle.
      * | @param[in] instance_val Instance JSON DOM handle.
      * | @return `COBOL_SERDE_OK` if valid, else
      * `COBOL_SERDE_ERR_SCHEMA_INVALID`.
      * @module COBOL-SERDE-SCHEMA-VALIDATE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_schema_validate.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SCHEMA-VALIDATE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SCHEMA-VALIDATE Invoke C symbol
      * cobol_serde_schema_validate.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_schema_validate"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SCHEMA-VALIDATE.

      * | @brief Parses and validates raw `instance_json` against raw
      * `schema_json`.
      * | @param[in] schema_json JSON Schema text buffer.
      * | @param[in] schema_len Byte length of `schema_json`.
      * | @param[in] instance_json Instance JSON text buffer.
      * | @param[in] instance_len Byte length of `instance_json`.
      * | @return `COBOL_SERDE_OK` if valid, else error code.
      * @module COBOL-SERDE-SCHEMA-VALIDAT-E9C
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_schema_validate_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SCHEMA-VALIDAT-E9C.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SCHEMA-VALIDAT-E9C Invoke C symbol
      * cobol_serde_schema_validate_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_schema_validate_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SCHEMA-VALIDAT-E9C.

      * | @brief Generates Draft 2020-12 / OpenAPI 3.2 JSON Schema from
      * `type_hdl`.
      * | @param[in] type_hdl Parsed Copybook / Record type handle.
      * | @param[out] out_buf Destination space-padded schema JSON
      * buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact JSON Schema length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-TYPE-TO-JSON-S-363
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_type_to_json_schema.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-TYPE-TO-JSON-S-363.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-TYPE-TO-JSON-S-363 Invoke C symbol
      * cobol_serde_type_to_json_schema.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_type_to_json_schema"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-TYPE-TO-JSON-S-363.

      * | @brief Allocates and initializes an incremental push JSON
      * parser handle.
      * | @param[out] out_push Receives new `cobol_serde_push_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-PUSH-NEW
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_push_new.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-PUSH-NEW.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-PUSH-NEW Invoke C symbol
      * cobol_serde_push_new.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_push_new"
           USING
           BY REFERENCE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-PUSH-NEW.

      * | @brief Feeds a chunk of UTF-8 JSON bytes into `push`.
      * | @param[in,out] push Active push parser handle.
      * | @param[in] chunk_buf Input chunk buffer.
      * | @param[in] chunk_len Exact number of bytes in `chunk_buf`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-PUSH-FEED
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_push_feed.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-PUSH-FEED.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-PUSH-FEED Invoke C symbol
      * cobol_serde_push_feed.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_push_feed"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-PUSH-FEED.

      * | @brief Queries current container nesting `depth` and
      * `in_string` state.
      * | @param[in] push Active push parser handle.
      * | @param[out] out_depth Receives current bracket/brace depth.
      * | @param[out] out_in_string Receives `1` if inside string
      * literal, `0` else.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-PUSH-STATE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_push_state.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-PUSH-STATE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-PUSH-STATE Invoke C symbol
      * cobol_serde_push_state.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_push_state"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-PUSH-STATE.

      * | @brief Finalizes `push` and yields the parsed root
      * `cobol_serde_val_t`.
      * | @param[in,out] push Active push parser handle.
      * | @param[out] out_val Receives parsed root JSON value handle.
      * | @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_PUSH_INCOMPLETE`,
      * or `ERR_PARSE`.
      * @module COBOL-SERDE-PUSH-FINISH
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_push_finish.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-PUSH-FINISH.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-PUSH-FINISH Invoke C symbol
      * cobol_serde_push_finish.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_push_finish"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-PUSH-FINISH.

      * | @brief Frees an incremental push parser handle.
      * | @param[in] push Push parser handle to release.
      * | @return `COBOL_SERDE_OK` or handle error code.
      * @module COBOL-SERDE-PUSH-FREE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_push_free.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-PUSH-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-PUSH-FREE Invoke C symbol
      * cobol_serde_push_free.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_push_free"
           USING
           BY VALUE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-PUSH-FREE.

      * | @brief Allocates an imperative Enum / Level-88 descriptor
      * builder.
      * | @param[in] name Enum identifier buffer.
      * | @param[in] name_len Byte length of `name`.
      * | @param[in] case_sensitive Non-zero for exact case matching on
      * wire strings.
      * | @param[out] out_enum Receives new `cobol_serde_enum_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ENUM-NEW
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_enum_new.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ENUM-NEW.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ENUM-NEW Invoke C symbol
      * cobol_serde_enum_new.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_enum_new"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ENUM-NEW.

      * | @brief Appends a variant mapping (`int_val` <-> `wire_str`) to
      * `enm`.
      * | @param[in,out] enm Enum descriptor handle.
      * | @param[in] cobol_name COBOL/C identifier name.
      * | @param[in] cname_len Byte length of `cobol_name`.
      * | @param[in] wire_str Canonical wire string.
      * | @param[in] wire_len Byte length of `wire_str`.
      * | @param[in] int_val Integer discriminant value.
      * | @param[in] is_other_fallback Non-zero if `@cdd(other)`
      * catch-all fallback.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ENUM-ADD-VARIANT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_enum_add_variant.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ENUM-ADD-VARIANT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ENUM-ADD-VARIANT Invoke C symbol
      * cobol_serde_enum_add_variant.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_enum_add_variant"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ENUM-ADD-VARIANT.

      * | @brief Registers an alternative deserialization alias on
      * `variant_idx`.
      * | @param[in,out] enm Enum descriptor handle.
      * | @param[in] variant_idx 0-based variant index.
      * | @param[in] alias_str Accepted alias string.
      * | @param[in] alias_len Byte length of `alias_str`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ENUM-ADD-ALIAS
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_enum_add_alias.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ENUM-ADD-ALIAS.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ENUM-ADD-ALIAS Invoke C symbol
      * cobol_serde_enum_add_alias.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_enum_add_alias"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ENUM-ADD-ALIAS.

      * | @brief Extracts level-88 condition items (`VALUE` & `THRU`)
      * from a Copybook.
      * | @param[in] cpy_src Copybook source text.
      * | @param[in] src_len Byte length of `cpy_src`.
      * | @param[in] field_name Target field identifier (`NULL`/`0` =
      * first 88-field).
      * | @param[in] fname_len Byte length of `field_name`.
      * | @param[in] fmt Copybook column format (`AUTO`, `FIXED`,
      * `FREE`).
      * | @param[in] wire_case Case transform applied to condition-88
      * wire names.
      * | @param[out] out_enum Receives populated `cobol_serde_enum_t`
      * handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ENUM-FROM-COPYBOOK
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_enum_from_copybook.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ENUM-FROM-COPYBOOK.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ENUM-FROM-COPYBOOK Invoke C symbol
      * cobol_serde_enum_from_copybook.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_enum_from_copybook"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ENUM-FROM-COPYBOOK.

      * | @brief Frees a `cobol_serde_enum_t` handle.
      * | @param[in] enm Enum handle to release.
      * | @return `COBOL_SERDE_OK` or handle error code.
      * @module COBOL-SERDE-ENUM-FREE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_enum_free.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ENUM-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ENUM-FREE Invoke C symbol
      * cobol_serde_enum_free.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_enum_free"
           USING
           BY VALUE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ENUM-FREE.

      * | @brief Formats integer discriminant `int_val` into its
      * canonical wire string.
      * | @param[in] enm Enum descriptor handle.
      * | @param[in] int_val Integer discriminant.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact wire string length.
      * | @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_ENUM_UNKNOWN`.
      * @module COBOL-SERDE-ENUM-TO-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_enum_to_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ENUM-TO-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ENUM-TO-STR Invoke C symbol
      * cobol_serde_enum_to_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_enum_to_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ENUM-TO-STR.

      * | @brief Parses wire string / alias / condition name into
      * integer discriminant.
      * | @param[in] enm Enum descriptor handle.
      * | @param[in] str_buf Input wire string buffer.
      * | @param[in] str_len Byte length of `str_buf`.
      * | @param[in] trim_spaces Non-zero to strip trailing spaces.
      * | @param[out] out_int_val Receives matched integer discriminant.
      * | @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_ENUM_UNKNOWN`.
      * @module COBOL-SERDE-ENUM-FROM-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_enum_from_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ENUM-FROM-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ENUM-FROM-STR Invoke C symbol
      * cobol_serde_enum_from_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_enum_from_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ENUM-FROM-STR.

      * | @brief Matches raw COBOL field bytes against level-88
      * conditions -> wire str.
      * | @param[in] enm Copybook-extracted enum handle.
      * | @param[in] field_bytes Raw COBOL wire field bytes.
      * | @param[in] field_len Byte length of `field_bytes`.
      * | @param[in] wire_opts Optional wire options (`NULL` uses
      * defaults).
      * | @param[out] out_buf Destination space-padded wire string
      * buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact wire string length.
      * | @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_ENUM_UNKNOWN`.
      * @module COBOL-SERDE-ENUM-FIELD-TO-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_enum_field_to_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ENUM-FIELD-TO-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ENUM-FIELD-TO-STR Invoke C symbol
      * cobol_serde_enum_field_to_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_enum_field_to_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ENUM-FIELD-TO-STR.

      * | @brief Encodes wire string / condition name into raw COBOL
      * field bytes.
      * | @param[in] enm Copybook-extracted enum handle.
      * | @param[in] str_buf Input wire string / condition name.
      * | @param[in] str_len Byte length of `str_buf`.
      * | @param[in] wire_opts Optional wire options (`NULL` uses
      * defaults).
      * | @param[out] out_field_bytes Destination COBOL wire field
      * buffer.
      * | @param[in] field_cap Capacity of `out_field_bytes`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ENUM-FIELD-FRO-764
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_enum_field_from_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ENUM-FIELD-FRO-764.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ENUM-FIELD-FRO-764 Invoke C symbol
      * cobol_serde_enum_field_from_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_enum_field_from_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ENUM-FIELD-FRO-764.

      * | @brief Validates raw COBOL field bytes against level-88
      * `VALUE` & `THRU`
      * | rules.
      * | @param[in] enm Copybook-extracted enum handle.
      * | @param[in] field_bytes Raw COBOL wire field bytes.
      * | @param[in] field_len Byte length of `field_bytes`.
      * | @param[in] wire_opts Optional wire options (`NULL` uses
      * defaults).
      * | @return `COBOL_SERDE_OK` if valid, else
      * `COBOL_SERDE_ERR_ENUM_UNKNOWN`.
      * @module COBOL-SERDE-ENUM-VALIDATE-41C
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_enum_validate_field.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ENUM-VALIDATE-41C.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ENUM-VALIDATE-41C Invoke C symbol
      * cobol_serde_enum_validate_field.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_enum_validate_field"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ENUM-VALIDATE-41C.

      * | @brief Serializes an array of enum integers into a JSON array
      * of wire
      * | strings.
      * | @param[in] enm Enum descriptor handle.
      * | @param[in] int_arr Array of `count` enum discriminants.
      * | @param[in] count Number of elements in `int_arr`.
      * | @param[out] out_arr_val Receives newly allocated JSON array
      * value handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ENUM-ARR-TO-JSON
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_enum_arr_to_json.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ENUM-ARR-TO-JSON.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ENUM-ARR-TO-JSON Invoke C symbol
      * cobol_serde_enum_arr_to_json.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_enum_arr_to_json"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ENUM-ARR-TO-JSON.

      * | @brief Deserializes a JSON array of wire strings into
      * `out_int_arr`.
      * | @param[in] enm Enum descriptor handle.
      * | @param[in] arr_val JSON array value handle.
      * | @param[out] out_int_arr Destination integer discriminant
      * array.
      * | @param[in] max_items Capacity of `out_int_arr`.
      * | @param[out] out_count Receives total element count.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-ENUM-ARR-FROM-JSON
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_enum_arr_from_json.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-ENUM-ARR-FROM-JSON.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-ENUM-ARR-FROM-JSON Invoke C symbol
      * cobol_serde_enum_arr_from_json.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_enum_arr_from_json"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           BY VALUE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-ENUM-ARR-FROM-JSON.

      * | @brief Parses a COBOL Copybook / `01` Record / `TYPEDEF` /
      * `CLASS-ID` source.
      * | @param[in] cpy_src Copybook text buffer.
      * | @param[in] src_len Byte length of `cpy_src`.
      * | @param[in] fmt Copybook column format (`AUTO`, `FIXED`,
      * `FREE`).
      * | @param[in] wire_opts Optional default wire options (`NULL`
      * uses defaults).
      * | @param[out] out_type Receives newly allocated
      * `cobol_serde_type_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-TYPE-PARSE-CPY
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_type_parse_cpy.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-TYPE-PARSE-CPY.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-TYPE-PARSE-CPY Invoke C symbol
      * cobol_serde_type_parse_cpy.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_type_parse_cpy"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-TYPE-PARSE-CPY.

      * | @brief Reads a Copybook file from disk and parses it into
      * `out_type`.
      * | @param[in] path_buf File path buffer.
      * | @param[in] path_len Byte length of `path_buf`.
      * | @param[in] fmt Copybook column format (`AUTO`, `FIXED`,
      * `FREE`).
      * | @param[in] wire_opts Optional default wire options (`NULL`
      * uses defaults).
      * | @param[out] out_type Receives newly allocated
      * `cobol_serde_type_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-TYPE-PARSE-FILE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_type_parse_file.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-TYPE-PARSE-FILE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-TYPE-PARSE-FILE Invoke C symbol
      * cobol_serde_type_parse_file.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_type_parse_file"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-TYPE-PARSE-FILE.

      * | @brief Retrieves summary wire byte size and field count of
      * `type_hdl`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[out] out_info Receives `cobol_serde_type_info_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-TYPE-INFO
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_type_info.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-TYPE-INFO.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 PIC X(16).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-TYPE-INFO Invoke C symbol
      * cobol_serde_type_info.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_type_info"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-TYPE-INFO.

      * | @brief Validates all level-88 field domains across wire record
      * `rec_buf`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] rec_buf Wire record byte buffer.
      * | @param[in] rec_len Byte length of `rec_buf`.
      * | @param[in] wire_opts Optional wire options (`NULL` uses
      * `type_hdl` defaults).
      * | @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_ENUM_UNKNOWN`.
      * @module COBOL-SERDE-TYPE-VALIDATE-88
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_type_validate_88.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-TYPE-VALIDATE-88.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-TYPE-VALIDATE-88 Invoke C symbol
      * cobol_serde_type_validate_88.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_type_validate_88"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-TYPE-VALIDATE-88.

      * | @brief Frees a `cobol_serde_type_t` handle.
      * | @param[in] type_hdl Type handle to release.
      * | @return `COBOL_SERDE_OK` or handle error code.
      * @module COBOL-SERDE-TYPE-FREE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_type_free.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-TYPE-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-TYPE-FREE Invoke C symbol
      * cobol_serde_type_free.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_type_free"
           USING
           BY VALUE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-TYPE-FREE.

      * | @brief Serializes a COBOL `01` record into a `JSONObject`
      * value handle.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] rec_buf Source wire record bytes.
      * | @param[in] rec_len Byte length of `rec_buf`.
      * | @param[in] ind_buf Optional DCLGEN 16-bit null indicator array
      * (`<0` = null).
      * | @param[in] ind_count Number of indicators in `ind_buf` (`0` if
      * unused).
      * | @param[in] wire_opts Optional wire options (`NULL` uses
      * `type_hdl` defaults).
      * | @param[out] out_val Receives newly allocated JSON object value
      * handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-REC-TO-JSON-VAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_rec_to_json_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-REC-TO-JSON-VAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-SHORT SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 PIC X(16).
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-REC-TO-JSON-VAL Invoke C symbol
      * cobol_serde_rec_to_json_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_rec_to_json_val"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY VALUE LS-ARG-4
           BY REFERENCE LS-ARG-5
           BY REFERENCE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-REC-TO-JSON-VAL.

      * | @brief Hydrates a COBOL `01` record from a `JSONObject` value
      * handle.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] val Source JSON object value handle.
      * | @param[in] wire_opts Optional wire options (`NULL` uses
      * `type_hdl` defaults).
      * | @param[in] validate_88 Non-zero to enforce level-88 domain
      * constraints.
      * | @param[out] out_rec_buf Destination wire record buffer.
      * | @param[in] rec_cap Byte capacity of `out_rec_buf`.
      * | @param[out] out_ind_buf Optional DCLGEN null indicator output
      * (`-1` on null).
      * | @param[in] ind_cap Element capacity of `out_ind_buf` (`0` if
      * unused).
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-REC-FROM-JSON-VAL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_rec_from_json_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-REC-FROM-JSON-VAL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 PIC X(16).
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-SHORT SIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-REC-FROM-JSON-VAL Invoke C symbol
      * cobol_serde_rec_from_json_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_rec_from_json_val"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           BY VALUE LS-ARG-7
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-REC-FROM-JSON-VAL.

      * | @brief Serializes a COBOL `01` record directly into JSON text
      * (`out_buf`).
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] rec_buf Source wire record bytes.
      * | @param[in] rec_len Byte length of `rec_buf`.
      * | @param[in] ind_buf Optional DCLGEN null indicator array.
      * | @param[in] ind_count Number of indicators in `ind_buf`.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] mode JSON output mode (`COMPACT`, `PRETTY`,
      * `CANONICAL_JCS`).
      * | @param[out] out_buf Destination space-padded JSON buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact JSON string length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-REC-TO-JSON-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_rec_to_json_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-REC-TO-JSON-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-SHORT SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 PIC X(16).
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE POINTER.
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-REC-TO-JSON-STR Invoke C symbol
      * cobol_serde_rec_to_json_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_rec_to_json_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY VALUE LS-ARG-4
           BY REFERENCE LS-ARG-5
           BY VALUE LS-ARG-6
           BY VALUE LS-ARG-7
           BY VALUE LS-ARG-8
           BY REFERENCE LS-ARG-9
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-REC-TO-JSON-STR.

      * | @brief Hydrates a COBOL `01` record directly from JSON text
      * (`json_buf`).
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] json_buf Input JSON text buffer.
      * | @param[in] json_len Byte length of `json_buf`.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] validate_88 Non-zero to enforce level-88 domain
      * constraints.
      * | @param[out] out_rec_buf Destination wire record buffer.
      * | @param[in] rec_cap Capacity of `out_rec_buf`.
      * | @param[out] out_ind_buf Optional DCLGEN null indicator output.
      * | @param[in] ind_cap Capacity of `out_ind_buf`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-REC-FROM-JSON-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_rec_from_json_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-REC-FROM-JSON-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE POINTER.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-SHORT SIGNED.
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-REC-FROM-JSON-STR Invoke C symbol
      * cobol_serde_rec_from_json_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_rec_from_json_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY REFERENCE LS-ARG-7
           BY VALUE LS-ARG-8
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-REC-FROM-JSON-STR.

      * | @brief Applies RFC 7396 Merge Patch text in place onto mutable
      * `rec_buf`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in,out] rec_buf Mutable wire record buffer.
      * | @param[in] rec_cap Byte capacity of `rec_buf`.
      * | @param[in] patch_json RFC 7396 Merge Patch JSON text.
      * | @param[in] patch_len Byte length of `patch_json`.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] validate_88 Non-zero to enforce level-88
      * constraints post-patch.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-REC-APPLY-MERG-A06
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_rec_apply_merge_patch.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-REC-APPLY-MERG-A06.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 PIC X(16).
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-REC-APPLY-MERG-A06 Invoke C symbol
      * cobol_serde_rec_apply_merge_patch.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_rec_apply_merge_patch"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY REFERENCE LS-ARG-5
           BY VALUE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-REC-APPLY-MERG-A06.

      * | @brief Applies RFC 6902 JSON Patch text in place onto mutable
      * `rec_buf`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in,out] rec_buf Mutable wire record buffer.
      * | @param[in] rec_cap Byte capacity of `rec_buf`.
      * | @param[in] patch_json RFC 6902 JSON Patch array text.
      * | @param[in] patch_len Byte length of `patch_json`.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] validate_88 Non-zero to enforce level-88
      * constraints post-patch.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-REC-APPLY-JSON-B2B
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_rec_apply_json_patch.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-REC-APPLY-JSON-B2B.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 PIC X(16).
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-REC-APPLY-JSON-B2B Invoke C symbol
      * cobol_serde_rec_apply_json_patch.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_rec_apply_json_patch"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY REFERENCE LS-ARG-5
           BY VALUE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-REC-APPLY-JSON-B2B.

      * | @brief Serializes a contiguous `OCCURS` array of records into
      * `JSONArray`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] rec_array Contiguous array of `row_count *
      * record_byte_size`
      * | bytes.
      * | @param[in] row_count Number of records in `rec_array`.
      * | @param[in] wire_opts Optional wire options.
      * | @param[out] out_arr_val Receives newly allocated JSON array
      * value handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-REC-ARR-TO-JSO-672
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_rec_arr_to_json_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-REC-ARR-TO-JSO-672.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-REC-ARR-TO-JSO-672 Invoke C symbol
      * cobol_serde_rec_arr_to_json_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_rec_arr_to_json_val"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-REC-ARR-TO-JSO-672.

      * | @brief Hydrates a contiguous `OCCURS` array of records from
      * `JSONArray`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] arr_val Source JSON array value handle.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] validate_88 Non-zero to enforce level-88 domain
      * constraints.
      * | @param[out] out_rec_array Destination contiguous wire record
      * table.
      * | @param[in] max_rows Maximum record capacity of
      * `out_rec_array`.
      * | @param[out] out_row_count Receives exact row count in
      * `arr_val`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-REC-ARR-FROM-J-4C1
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_rec_arr_from_json_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-REC-ARR-FROM-J-4C1.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 PIC X(16).
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-REC-ARR-FROM-J-4C1 Invoke C symbol
      * cobol_serde_rec_arr_from_json_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_rec_arr_from_json_val"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-REC-ARR-FROM-J-4C1.

      * | @brief Serializes a contiguous `OCCURS` record array into JSON
      * text.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] rec_array Contiguous wire record array.
      * | @param[in] row_count Number of records.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] mode JSON output mode.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact JSON string length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-REC-ARR-TO-JSO-21D
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_rec_arr_to_json_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-REC-ARR-TO-JSO-21D.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE POINTER.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-REC-ARR-TO-JSO-21D Invoke C symbol
      * cobol_serde_rec_arr_to_json_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_rec_arr_to_json_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY REFERENCE LS-ARG-7
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-REC-ARR-TO-JSO-21D.

      * | @brief Hydrates a contiguous `OCCURS` record array from JSON
      * array text.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] json_buf Input JSON array text.
      * | @param[in] json_len Byte length of `json_buf`.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] validate_88 Non-zero to enforce level-88 domain
      * constraints.
      * | @param[out] out_rec_array Destination contiguous wire record
      * table.
      * | @param[in] max_rows Maximum record capacity of
      * `out_rec_array`.
      * | @param[out] out_row_count Receives exact row count.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-REC-ARR-FROM-J-667
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_rec_arr_from_json_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-REC-ARR-FROM-J-667.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE POINTER.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-REC-ARR-FROM-J-667 Invoke C symbol
      * cobol_serde_rec_arr_from_json_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_rec_arr_from_json_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY REFERENCE LS-ARG-7
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-REC-ARR-FROM-J-667.

      * | @brief Serializes a contiguous `OCCURS` record array into
      * NDJSON lines.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] rec_array Contiguous wire record array.
      * | @param[in] row_count Number of records.
      * | @param[in] wire_opts Optional wire options.
      * | @param[out] out_buf Destination space-padded NDJSON buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact NDJSON length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-REC-ARR-TO-NDJSON
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_rec_arr_to_ndjson.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-REC-ARR-TO-NDJSON.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-REC-ARR-TO-NDJSON Invoke C symbol
      * cobol_serde_rec_arr_to_ndjson.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_rec_arr_to_ndjson"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-REC-ARR-TO-NDJSON.

      * | @brief Hydrates a contiguous `OCCURS` record array from NDJSON
      * lines.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] ndjson_buf Input NDJSON text buffer.
      * | @param[in] ndjson_len Byte length of `ndjson_buf`.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] validate_88 Non-zero to enforce level-88 domain
      * constraints.
      * | @param[out] out_rec_array Destination contiguous wire record
      * table.
      * | @param[in] max_rows Maximum record capacity of
      * `out_rec_array`.
      * | @param[out] out_row_count Receives exact row count.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-REC-ARR-FROM-N-4FD
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_rec_arr_from_ndjson.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-REC-ARR-FROM-N-4FD.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE POINTER.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-REC-ARR-FROM-N-4FD Invoke C symbol
      * cobol_serde_rec_arr_from_ndjson.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_rec_arr_from_ndjson"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY REFERENCE LS-ARG-7
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-REC-ARR-FROM-N-4FD.

      * | @brief Serializes a standalone COBOL scalar into a JSON
      * literal string.
      * | @param[in] scalar_kind Wire scalar kind.
      * | @param[in] bytes Raw COBOL field bytes.
      * | @param[in] byte_len Byte length of `bytes`.
      * | @param[in] digits Total numeric digits.
      * | @param[in] scale Implied fractional digits.
      * | @param[in] is_signed Non-zero if signed numeric.
      * | @param[in] wire_opts Optional wire options.
      * | @param[out] out_buf Destination space-padded JSON buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact JSON literal length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SCALAR-TO-JSON-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_scalar_to_json_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SCALAR-TO-JSON-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 PIC X(16).
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE POINTER.
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SCALAR-TO-JSON-STR Invoke C symbol
      * cobol_serde_scalar_to_json_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_scalar_to_json_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           BY VALUE LS-ARG-7
           BY VALUE LS-ARG-8
           BY REFERENCE LS-ARG-9
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SCALAR-TO-JSON-STR.

      * | @brief Hydrates a standalone COBOL scalar from a JSON literal
      * string.
      * | @param[in] json_buf Input JSON scalar literal.
      * | @param[in] json_len Byte length of `json_buf`.
      * | @param[in] scalar_kind Target wire scalar kind.
      * | @param[in] digits Total numeric digits.
      * | @param[in] scale Implied fractional digits.
      * | @param[in] is_signed Non-zero if signed numeric.
      * | @param[in] wire_opts Optional wire options.
      * | @param[out] out_bytes Destination COBOL scalar buffer.
      * | @param[in] byte_cap Byte width/capacity of `out_bytes`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SCALAR-FROM-JS-77F
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_scalar_from_json_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SCALAR-FROM-JS-77F.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 PIC X(16).
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE POINTER.
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SCALAR-FROM-JS-77F Invoke C symbol
      * cobol_serde_scalar_from_json_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_scalar_from_json_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           BY VALUE LS-ARG-7
           BY VALUE LS-ARG-8
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SCALAR-FROM-JS-77F.

      * | @brief Serializes a contiguous `OCCURS` scalar array into JSON
      * `[...]`.
      * | @param[in] scalar_kind Wire scalar kind.
      * | @param[in] elem_array Contiguous array of `elem_count *
      * elem_stride` bytes.
      * | @param[in] elem_stride Byte stride of each scalar element.
      * | @param[in] elem_count Number of elements.
      * | @param[in] digits Total numeric digits.
      * | @param[in] scale Implied fractional digits.
      * | @param[in] is_signed Non-zero if signed numeric.
      * | @param[in] wire_opts Optional wire options.
      * | @param[out] out_buf Destination space-padded JSON buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact JSON array string length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SCALAR-ARR-TO-99A
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_scalar_arr_to_json_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SCALAR-ARR-TO-99A.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 PIC X(16).
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 USAGE POINTER.
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-10 FFI linkage parameter 10.
       01 LS-ARG-10 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SCALAR-ARR-TO-99A Invoke C symbol
      * cobol_serde_scalar_arr_to_json_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-ARG-10 Linkage argument 10.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-ARG-10 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_scalar_arr_to_json_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY REFERENCE LS-ARG-7
           BY VALUE LS-ARG-8
           BY VALUE LS-ARG-9
           BY REFERENCE LS-ARG-10
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SCALAR-ARR-TO-99A.

      * | @brief Hydrates a contiguous `OCCURS` scalar array from JSON
      * `[...]`.
      * | @param[in] json_buf Input JSON array text.
      * | @param[in] json_len Byte length of `json_buf`.
      * | @param[in] scalar_kind Target wire scalar kind.
      * | @param[in] elem_stride Byte stride of each scalar element.
      * | @param[in] digits Total numeric digits.
      * | @param[in] scale Implied fractional digits.
      * | @param[in] is_signed Non-zero if signed numeric.
      * | @param[in] wire_opts Optional wire options.
      * | @param[out] out_elem_array Destination contiguous COBOL scalar
      * array.
      * | @param[in] max_elems Maximum element capacity of
      * `out_elem_array`.
      * | @param[out] out_count Receives exact element count.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SCALAR-ARR-FRO-373
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_scalar_arr_from_json_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SCALAR-ARR-FRO-373.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 PIC X(16).
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 USAGE POINTER.
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-10 FFI linkage parameter 10.
       01 LS-ARG-10 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SCALAR-ARR-FRO-373 Invoke C symbol
      * cobol_serde_scalar_arr_from_json_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-ARG-10 Linkage argument 10.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-ARG-10 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_scalar_arr_from_json_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY REFERENCE LS-ARG-7
           BY VALUE LS-ARG-8
           BY VALUE LS-ARG-9
           BY REFERENCE LS-ARG-10
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SCALAR-ARR-FRO-373.

      * | @brief Serializes a COBOL `01` record into
      * | `application/x-www-form-urlencoded`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] rec_buf Source wire record bytes.
      * | @param[in] rec_len Byte length of `rec_buf`.
      * | @param[in] wire_opts Optional wire options.
      * | @param[out] out_buf Destination space-padded query/form string
      * buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact form-urlencoded length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-REC-TO-FORM
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_rec_to_form.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-REC-TO-FORM.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-REC-TO-FORM Invoke C symbol
      * cobol_serde_rec_to_form.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_rec_to_form"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-REC-TO-FORM.

      * | @brief Hydrates a COBOL `01` record from
      * `application/x-www-form-urlencoded`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] form_buf Input `k1=v1&k2=v2` buffer (optional
      * leading `?`).
      * | @param[in] form_len Byte length of `form_buf`.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] validate_88 Non-zero to enforce level-88 domain
      * constraints.
      * | @param[out] out_rec_buf Destination wire record buffer.
      * | @param[in] rec_cap Byte capacity of `out_rec_buf`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-REC-FROM-FORM
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_rec_from_form.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-REC-FROM-FORM.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE POINTER.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-REC-FROM-FORM Invoke C symbol
      * cobol_serde_rec_from_form.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_rec_from_form"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-REC-FROM-FORM.

      * | @brief Quotes an identifier safely for `dialect` (`"col"`,
      * MySQL backtick, or
      * | `[col]`).
      * | @param[in] ident_buf Raw SQL identifier buffer.
      * | @param[in] ident_len Byte length of `ident_buf`.
      * | @param[in] dialect Target SQL dialect.
      * | @param[out] out_sql Destination space-padded buffer.
      * | @param[in] sql_cap Capacity of `out_sql`.
      * | @param[out] out_len Receives exact quoted identifier length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-QUOTE-IDENT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_quote_ident.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-QUOTE-IDENT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-QUOTE-IDENT Invoke C symbol
      * cobol_serde_sql_quote_ident.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_quote_ident"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY REFERENCE LS-ARG-5
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-QUOTE-IDENT.

      * | @brief Formats a COBOL scalar into a SQL-injection-safe
      * dialect literal.
      * | @param[in] scalar_kind Wire scalar kind.
      * | @param[in] bytes Raw COBOL field bytes (may be `NULL` when
      * `is_null != 0`).
      * | @param[in] byte_len Byte length of `bytes`.
      * | @param[in] digits Total numeric digits.
      * | @param[in] scale Implied fractional digits.
      * | @param[in] is_signed Non-zero if signed numeric.
      * | @param[in] is_null Non-zero to emit SQL `NULL`.
      * | @param[in] dialect Target SQL dialect.
      * | @param[in] wire_opts Optional wire options.
      * | @param[out] out_sql Destination space-padded SQL literal
      * buffer.
      * | @param[in] sql_cap Capacity of `out_sql`.
      * | @param[out] out_len Receives exact SQL literal length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-SCALAR-TO-959
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_scalar_to_literal.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-SCALAR-TO-959.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 PIC X(16).
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE POINTER.
      * @record LS-ARG-10 FFI linkage parameter 10.
       01 LS-ARG-10 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-11 FFI linkage parameter 11.
       01 LS-ARG-11 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-SCALAR-TO-959 Invoke C symbol
      * cobol_serde_sql_scalar_to_literal.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-ARG-10 Linkage argument 10.
      * @param LS-ARG-11 Linkage argument 11.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-ARG-10 LS-ARG-11 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_scalar_to_literal"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY VALUE LS-ARG-7
           BY REFERENCE LS-ARG-8
           BY VALUE LS-ARG-9
           BY VALUE LS-ARG-10
           BY REFERENCE LS-ARG-11
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-SCALAR-TO-959.

      * | @brief Parses a SQL scalar literal (quoted string, number, hex
      * blob, `NULL`)
      * | into wire bytes.
      * | @param[in] sql_lit Input SQL literal text.
      * | @param[in] lit_len Byte length of `sql_lit`.
      * | @param[in] scalar_kind Target wire scalar kind.
      * | @param[in] digits Total numeric digits.
      * | @param[in] scale Implied fractional digits.
      * | @param[in] is_signed Non-zero if signed numeric.
      * | @param[in] wire_opts Optional wire options.
      * | @param[out] out_bytes Destination COBOL scalar buffer.
      * | @param[in] byte_cap Byte width/capacity of `out_bytes`.
      * | @param[out] out_is_null Optional flag receiving `1` on SQL
      * `NULL` (`NULL` if
      * | non-nullable).
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-SCALAR-FRO-273
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_scalar_from_literal.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-SCALAR-FRO-273.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 PIC X(16).
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE POINTER.
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-SCALAR-FRO-273 Invoke C symbol
      * cobol_serde_sql_scalar_from_literal.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_scalar_from_literal"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           BY VALUE LS-ARG-7
           BY VALUE LS-ARG-8
           BY REFERENCE LS-ARG-9
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-SCALAR-FRO-273.

      * | @brief Extracts column `col_idx` from `row_hdl` into COBOL
      * wire scalar
      * | storage.
      * | @param[in] row_hdl SQL row map handle.
      * | @param[in] col_idx 0-based column index.
      * | @param[in] scalar_kind Target wire scalar kind.
      * | @param[in] digits Total numeric digits.
      * | @param[in] scale Implied fractional digits.
      * | @param[in] is_signed Non-zero if signed numeric.
      * | @param[in] wire_opts Optional wire options.
      * | @param[out] out_bytes Destination COBOL scalar buffer.
      * | @param[in] byte_cap Byte width/capacity of `out_bytes`.
      * | @param[out] out_is_null Optional flag receiving `1` on SQL
      * `NULL`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-SCALAR-FRO-C49
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_scalar_from_row.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-SCALAR-FRO-C49.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 PIC X(16).
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE POINTER.
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-SCALAR-FRO-C49 Invoke C symbol
      * cobol_serde_sql_scalar_from_row.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_scalar_from_row"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           BY VALUE LS-ARG-7
           BY VALUE LS-ARG-8
           BY REFERENCE LS-ARG-9
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-SCALAR-FRO-C49.

      * | @brief Serializes a COBOL `OCCURS` scalar array into SQL `IN
      * (...)` list.
      * | @param[in] scalar_kind Wire scalar kind.
      * | @param[in] elem_array Contiguous scalar array bytes.
      * | @param[in] elem_stride Byte stride of each element.
      * | @param[in] elem_count Number of elements (`>= 1`).
      * | @param[in] digits Total numeric digits.
      * | @param[in] scale Implied fractional digits.
      * | @param[in] is_signed Non-zero if signed numeric.
      * | @param[in] dialect Target SQL dialect.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] param_mode `INLINE` or parameterized (`?`, `$N`,
      * `:N`).
      * | @param[out] out_sql Destination `(v1, v2, ...)` SQL text
      * buffer.
      * | @param[in] sql_cap Capacity of `out_sql`.
      * | @param[out] out_len Receives exact SQL text length.
      * | @param[out] out_params Optional output bind-parameter handle
      * when
      * | parameterized.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-SCALAR-ARR-34D
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_scalar_arr_to_in_list.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-SCALAR-ARR-34D.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 PIC X(16).
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-10 FFI linkage parameter 10.
       01 LS-ARG-10 USAGE POINTER.
      * @record LS-ARG-11 FFI linkage parameter 11.
       01 LS-ARG-11 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-12 FFI linkage parameter 12.
       01 LS-ARG-12 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-13 FFI linkage parameter 13.
       01 LS-ARG-13 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-SCALAR-ARR-34D Invoke C symbol
      * cobol_serde_sql_scalar_arr_to_in_list.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-ARG-10 Linkage argument 10.
      * @param LS-ARG-11 Linkage argument 11.
      * @param LS-ARG-12 Linkage argument 12.
      * @param LS-ARG-13 Linkage argument 13.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-ARG-10 LS-ARG-11 LS-ARG-12 LS-ARG-13 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_scalar_arr_to_in_list"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY VALUE LS-ARG-7
           BY REFERENCE LS-ARG-8
           BY VALUE LS-ARG-9
           BY VALUE LS-ARG-10
           BY VALUE LS-ARG-11
           BY REFERENCE LS-ARG-12
           BY REFERENCE LS-ARG-13
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-SCALAR-ARR-34D.

      * | @brief Serializes a COBOL `OCCURS` scalar array into SQL
      * `ARRAY[...]` or
      * | PostgreSQL brace-list syntax.
      * | @param[in] scalar_kind Wire scalar kind.
      * | @param[in] elem_array Contiguous scalar array bytes.
      * | @param[in] elem_stride Byte stride of each element.
      * | @param[in] elem_count Number of elements.
      * | @param[in] digits Total numeric digits.
      * | @param[in] scale Implied fractional digits.
      * | @param[in] is_signed Non-zero if signed numeric.
      * | @param[in] brace_style Non-zero for PostgreSQL brace-list
      * `{a,b}`, `0` for
      * | `ARRAY[a,b]`.
      * | @param[in] wire_opts Optional wire options.
      * | @param[out] out_sql Destination SQL array literal buffer.
      * | @param[in] sql_cap Capacity of `out_sql`.
      * | @param[out] out_len Receives exact SQL literal length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-SCALAR-ARR-C0D
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_scalar_arr_to_pg_array.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-SCALAR-ARR-C0D.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 PIC X(16).
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE POINTER.
      * @record LS-ARG-10 FFI linkage parameter 10.
       01 LS-ARG-10 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-11 FFI linkage parameter 11.
       01 LS-ARG-11 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-SCALAR-ARR-C0D Invoke C symbol
      * cobol_serde_sql_scalar_arr_to_pg_array.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-ARG-10 Linkage argument 10.
      * @param LS-ARG-11 Linkage argument 11.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-ARG-10 LS-ARG-11 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_scalar_arr_to_pg_array"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY VALUE LS-ARG-7
           BY REFERENCE LS-ARG-8
           BY VALUE LS-ARG-9
           BY VALUE LS-ARG-10
           BY REFERENCE LS-ARG-11
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-SCALAR-ARR-C0D.

      * | @brief Hydrates a COBOL `OCCURS` scalar array from SQL
      * `ARRAY[...]` or
      * | PostgreSQL brace-list syntax.
      * | @param[in] sql_arr Input SQL array literal text.
      * | @param[in] sql_len Byte length of `sql_arr`.
      * | @param[in] scalar_kind Target wire scalar kind.
      * | @param[in] elem_stride Byte stride of each element.
      * | @param[in] digits Total numeric digits.
      * | @param[in] scale Implied fractional digits.
      * | @param[in] is_signed Non-zero if signed numeric.
      * | @param[in] wire_opts Optional wire options.
      * | @param[out] out_elem_array Destination contiguous scalar
      * array.
      * | @param[in] max_elems Element capacity of `out_elem_array`.
      * | @param[out] out_count Receives exact element count.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-SCALAR-ARR-95D
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_scalar_arr_from_pg_array.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-SCALAR-ARR-95D.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 PIC X(16).
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 USAGE POINTER.
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-10 FFI linkage parameter 10.
       01 LS-ARG-10 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-SCALAR-ARR-95D Invoke C symbol
      * cobol_serde_sql_scalar_arr_from_pg_array.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-ARG-10 Linkage argument 10.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-ARG-10 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_scalar_arr_from_pg_array"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY REFERENCE LS-ARG-7
           BY VALUE LS-ARG-8
           BY VALUE LS-ARG-9
           BY REFERENCE LS-ARG-10
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-SCALAR-ARR-95D.

      * | @brief Hydrates column `col_idx` across all rows of
      * `rowset_hdl` into an
      * | `OCCURS` scalar array.
      * | @param[in] rowset_hdl SQL rowset handle.
      * | @param[in] col_idx 0-based column index.
      * | @param[in] scalar_kind Target wire scalar kind.
      * | @param[in] elem_stride Byte stride of each element.
      * | @param[in] digits Total numeric digits.
      * | @param[in] scale Implied fractional digits.
      * | @param[in] is_signed Non-zero if signed numeric.
      * | @param[in] wire_opts Optional wire options.
      * | @param[out] out_elem_array Destination contiguous scalar
      * array.
      * | @param[in] max_elems Element capacity of `out_elem_array`.
      * | @param[out] out_count Receives total row count.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-SCALAR-ARR-558
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_scalar_arr_from_rowset.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-SCALAR-ARR-558.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 PIC X(16).
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 USAGE POINTER.
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-10 FFI linkage parameter 10.
       01 LS-ARG-10 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-SCALAR-ARR-558 Invoke C symbol
      * cobol_serde_sql_scalar_arr_from_rowset.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-ARG-10 Linkage argument 10.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-ARG-10 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_scalar_arr_from_rowset"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY REFERENCE LS-ARG-7
           BY VALUE LS-ARG-8
           BY VALUE LS-ARG-9
           BY REFERENCE LS-ARG-10
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-SCALAR-ARR-558.

      * | @brief Generates dialect `CREATE TABLE` DDL from `type_hdl`.
      * | @param[in] type_hdl Parsed Copybook type handle.
      * | @param[in] table_name Optional SQL table name (`NULL`/`0` uses
      * Copybook
      * | name).
      * | @param[in] tlen Byte length of `table_name`.
      * | @param[in] dialect Target SQL dialect.
      * | @param[out] out_sql Destination DDL buffer.
      * | @param[in] sql_cap Capacity of `out_sql`.
      * | @param[out] out_len Receives exact DDL length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-TYPE-TO-DDL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_type_to_ddl.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-TYPE-TO-DDL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-TYPE-TO-DDL Invoke C symbol
      * cobol_serde_sql_type_to_ddl.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_type_to_ddl"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-TYPE-TO-DDL.

      * | @brief Generates a COBOL Copybook (and optional `DCLGEN`) from
      * SQL `CREATE
      * | TABLE`.
      * | @param[in] sql_ddl SQL `CREATE TABLE` text.
      * | @param[in] ddl_len Byte length of `sql_ddl`.
      * | @param[in] fmt Target Copybook format (`FIXED` or `FREE`).
      * | @param[in] emit_dclgen Non-zero to include `EXEC SQL DECLARE`
      * & `49`
      * | VARCHARs.
      * | @param[out] out_cpy Destination Copybook text buffer.
      * | @param[in] cpy_cap Capacity of `out_cpy`.
      * | @param[out] out_len Receives exact Copybook byte length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-DDL-TO-CPY
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_ddl_to_cpy.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-DDL-TO-CPY.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-DDL-TO-CPY Invoke C symbol
      * cobol_serde_sql_ddl_to_cpy.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_ddl_to_cpy"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-DDL-TO-CPY.

      * | @brief Emits `INSERT INTO tbl (...) VALUES (...)` for a single
      * COBOL `01`
      * | record.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] table_name SQL table name.
      * | @param[in] tlen Byte length of `table_name`.
      * | @param[in] rec_buf Source wire record bytes.
      * | @param[in] rec_len Byte length of `rec_buf`.
      * | @param[in] ind_buf Optional DCLGEN null indicator array.
      * | @param[in] ind_count Number of indicators in `ind_buf`.
      * | @param[in] dialect Target SQL dialect.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] param_mode `INLINE` or parameterized (`?`, `$N`,
      * `:N`).
      * | @param[out] out_sql Destination SQL `INSERT` buffer.
      * | @param[in] sql_cap Capacity of `out_sql`.
      * | @param[out] out_len Receives exact SQL text length.
      * | @param[out] out_params Optional output bind-parameter handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-REC-TO-INSERT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rec_to_insert.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-REC-TO-INSERT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-SHORT SIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 PIC X(16).
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-10 FFI linkage parameter 10.
       01 LS-ARG-10 USAGE POINTER.
      * @record LS-ARG-11 FFI linkage parameter 11.
       01 LS-ARG-11 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-12 FFI linkage parameter 12.
       01 LS-ARG-12 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-13 FFI linkage parameter 13.
       01 LS-ARG-13 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-REC-TO-INSERT Invoke C symbol
      * cobol_serde_sql_rec_to_insert.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-ARG-10 Linkage argument 10.
      * @param LS-ARG-11 Linkage argument 11.
      * @param LS-ARG-12 Linkage argument 12.
      * @param LS-ARG-13 Linkage argument 13.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-ARG-10 LS-ARG-11 LS-ARG-12 LS-ARG-13 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rec_to_insert"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY REFERENCE LS-ARG-5
           BY VALUE LS-ARG-6
           BY VALUE LS-ARG-7
           BY REFERENCE LS-ARG-8
           BY VALUE LS-ARG-9
           BY VALUE LS-ARG-10
           BY VALUE LS-ARG-11
           BY REFERENCE LS-ARG-12
           BY REFERENCE LS-ARG-13
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-REC-TO-INSERT.

      * | @brief Emits dialect-specific `UPSERT` (`ON CONFLICT` / `ON
      * DUPLICATE KEY` /
      * | `MERGE`).
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] table_name SQL table name.
      * | @param[in] tlen Byte length of `table_name`.
      * | @param[in] pk_col Primary key column name.
      * | @param[in] pk_len Byte length of `pk_col`.
      * | @param[in] rec_buf Source wire record bytes.
      * | @param[in] rec_len Byte length of `rec_buf`.
      * | @param[in] ind_buf Optional DCLGEN null indicator array.
      * | @param[in] ind_count Number of indicators in `ind_buf`.
      * | @param[in] dialect Target SQL dialect.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] param_mode `INLINE` or parameterized.
      * | @param[out] out_sql Destination SQL `UPSERT` buffer.
      * | @param[in] sql_cap Capacity of `out_sql`.
      * | @param[out] out_len Receives exact SQL text length.
      * | @param[out] out_params Optional output bind-parameter handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-REC-TO-UPSERT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rec_to_upsert.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-REC-TO-UPSERT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE POINTER.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-SHORT SIGNED.
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-10 FFI linkage parameter 10.
       01 LS-ARG-10 PIC X(16).
      * @record LS-ARG-11 FFI linkage parameter 11.
       01 LS-ARG-11 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-12 FFI linkage parameter 12.
       01 LS-ARG-12 USAGE POINTER.
      * @record LS-ARG-13 FFI linkage parameter 13.
       01 LS-ARG-13 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-14 FFI linkage parameter 14.
       01 LS-ARG-14 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-15 FFI linkage parameter 15.
       01 LS-ARG-15 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-REC-TO-UPSERT Invoke C symbol
      * cobol_serde_sql_rec_to_upsert.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-ARG-10 Linkage argument 10.
      * @param LS-ARG-11 Linkage argument 11.
      * @param LS-ARG-12 Linkage argument 12.
      * @param LS-ARG-13 Linkage argument 13.
      * @param LS-ARG-14 Linkage argument 14.
      * @param LS-ARG-15 Linkage argument 15.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-ARG-10 LS-ARG-11 LS-ARG-12 LS-ARG-13 LS-ARG-14
               LS-ARG-15 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rec_to_upsert"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY REFERENCE LS-ARG-7
           BY VALUE LS-ARG-8
           BY VALUE LS-ARG-9
           BY REFERENCE LS-ARG-10
           BY VALUE LS-ARG-11
           BY VALUE LS-ARG-12
           BY VALUE LS-ARG-13
           BY REFERENCE LS-ARG-14
           BY REFERENCE LS-ARG-15
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-REC-TO-UPSERT.

      * | @brief Emits `UPDATE tbl SET ... WHERE pk = ...` for a COBOL
      * `01` record.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] table_name SQL table name.
      * | @param[in] tlen Byte length of `table_name`.
      * | @param[in] pk_col Primary key column name.
      * | @param[in] pk_len Byte length of `pk_col`.
      * | @param[in] rec_buf Source wire record bytes.
      * | @param[in] rec_len Byte length of `rec_buf`.
      * | @param[in] ind_buf Optional DCLGEN null indicator array.
      * | @param[in] ind_count Number of indicators in `ind_buf`.
      * | @param[in] dialect Target SQL dialect.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] param_mode `INLINE` or parameterized.
      * | @param[out] out_sql Destination SQL `UPDATE` buffer.
      * | @param[in] sql_cap Capacity of `out_sql`.
      * | @param[out] out_len Receives exact SQL text length.
      * | @param[out] out_params Optional output bind-parameter handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-REC-TO-UPDATE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rec_to_update.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-REC-TO-UPDATE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE POINTER.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-SHORT SIGNED.
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-10 FFI linkage parameter 10.
       01 LS-ARG-10 PIC X(16).
      * @record LS-ARG-11 FFI linkage parameter 11.
       01 LS-ARG-11 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-12 FFI linkage parameter 12.
       01 LS-ARG-12 USAGE POINTER.
      * @record LS-ARG-13 FFI linkage parameter 13.
       01 LS-ARG-13 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-14 FFI linkage parameter 14.
       01 LS-ARG-14 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-15 FFI linkage parameter 15.
       01 LS-ARG-15 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-REC-TO-UPDATE Invoke C symbol
      * cobol_serde_sql_rec_to_update.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-ARG-10 Linkage argument 10.
      * @param LS-ARG-11 Linkage argument 11.
      * @param LS-ARG-12 Linkage argument 12.
      * @param LS-ARG-13 Linkage argument 13.
      * @param LS-ARG-14 Linkage argument 14.
      * @param LS-ARG-15 Linkage argument 15.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-ARG-10 LS-ARG-11 LS-ARG-12 LS-ARG-13 LS-ARG-14
               LS-ARG-15 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rec_to_update"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY REFERENCE LS-ARG-7
           BY VALUE LS-ARG-8
           BY VALUE LS-ARG-9
           BY REFERENCE LS-ARG-10
           BY VALUE LS-ARG-11
           BY VALUE LS-ARG-12
           BY VALUE LS-ARG-13
           BY REFERENCE LS-ARG-14
           BY REFERENCE LS-ARG-15
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-REC-TO-UPDATE.

      * | @brief Emits quoted `SELECT` column projection list for
      * `type_hdl`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] table_alias Optional table alias prefix (`NULL`/`0`
      * = unprefixed).
      * | @param[in] alen Byte length of `table_alias`.
      * | @param[in] dialect Target SQL dialect.
      * | @param[out] out_sql Destination column projection buffer.
      * | @param[in] sql_cap Capacity of `out_sql`.
      * | @param[out] out_len Receives exact SQL text length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-REC-TO-SEL-D4C
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rec_to_select_cols.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-REC-TO-SEL-D4C.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-REC-TO-SEL-D4C Invoke C symbol
      * cobol_serde_sql_rec_to_select_cols.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rec_to_select_cols"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-REC-TO-SEL-D4C.

      * | @brief Dehydrates a COBOL `01` record into a driver-agnostic
      * `sql_row_t`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] rec_buf Source wire record bytes.
      * | @param[in] rec_len Byte length of `rec_buf`.
      * | @param[in] ind_buf Optional DCLGEN null indicator array.
      * | @param[in] ind_count Number of indicators in `ind_buf`.
      * | @param[in] wire_opts Optional wire options.
      * | @param[out] out_row Receives newly allocated
      * `cobol_serde_sql_row_t` handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-REC-TO-ROW
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rec_to_row.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-REC-TO-ROW.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-SHORT SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 PIC X(16).
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-REC-TO-ROW Invoke C symbol
      * cobol_serde_sql_rec_to_row.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rec_to_row"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY VALUE LS-ARG-4
           BY REFERENCE LS-ARG-5
           BY REFERENCE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-REC-TO-ROW.

      * | @brief Hydrates a COBOL `01` record from a driver-agnostic
      * `sql_row_t`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] row_hdl Source SQL row map handle.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] validate_88 Non-zero to enforce level-88 domain
      * constraints.
      * | @param[out] out_rec_buf Destination wire record buffer.
      * | @param[in] rec_cap Byte capacity of `out_rec_buf`.
      * | @param[out] out_ind_buf Optional DCLGEN null indicator output.
      * | @param[in] ind_cap Capacity of `out_ind_buf`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-REC-FROM-ROW
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rec_from_row.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-REC-FROM-ROW.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 PIC X(16).
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-SHORT SIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-REC-FROM-ROW Invoke C symbol
      * cobol_serde_sql_rec_from_row.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rec_from_row"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           BY VALUE LS-ARG-7
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-REC-FROM-ROW.

      * | @brief Parses SQL `INSERT INTO ... VALUES (...)` or `VALUES
      * (...)` into
      * | `out_rec_buf`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] insert_sql SQL `INSERT` or `VALUES` text.
      * | @param[in] sql_len Byte length of `insert_sql`.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] validate_88 Non-zero to enforce level-88 domain
      * constraints.
      * | @param[out] out_rec_buf Destination wire record buffer.
      * | @param[in] rec_cap Byte capacity of `out_rec_buf`.
      * | @param[out] out_ind_buf Optional DCLGEN null indicator output.
      * | @param[in] ind_cap Capacity of `out_ind_buf`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-REC-FROM-I-5E4
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rec_from_insert_sql.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-REC-FROM-I-5E4.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE POINTER.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-SHORT SIGNED.
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-REC-FROM-I-5E4 Invoke C symbol
      * cobol_serde_sql_rec_from_insert_sql.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rec_from_insert_sql"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY REFERENCE LS-ARG-7
           BY VALUE LS-ARG-8
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-REC-FROM-I-5E4.

      * | @brief Emits multi-row batch `INSERT INTO tbl (...) VALUES
      * (...), (...)` from
      * | `rec_array`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] table_name SQL table name.
      * | @param[in] tlen Byte length of `table_name`.
      * | @param[in] rec_array Contiguous `OCCURS` wire record table.
      * | @param[in] row_count Number of rows (`>= 1`).
      * | @param[in] dialect Target SQL dialect.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] param_mode `INLINE` or parameterized.
      * | @param[out] out_sql Destination batch `INSERT` SQL buffer.
      * | @param[in] sql_cap Capacity of `out_sql`.
      * | @param[out] out_len Receives exact SQL text length.
      * | @param[out] out_params Optional output bind-parameter handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-REC-ARR-TO-D4A
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rec_arr_to_insert.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-REC-ARR-TO-D4A.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 PIC X(16).
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-8 FFI linkage parameter 8.
       01 LS-ARG-8 USAGE POINTER.
      * @record LS-ARG-9 FFI linkage parameter 9.
       01 LS-ARG-9 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-10 FFI linkage parameter 10.
       01 LS-ARG-10 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-11 FFI linkage parameter 11.
       01 LS-ARG-11 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-REC-ARR-TO-D4A Invoke C symbol
      * cobol_serde_sql_rec_arr_to_insert.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-ARG-8 Linkage argument 8.
      * @param LS-ARG-9 Linkage argument 9.
      * @param LS-ARG-10 Linkage argument 10.
      * @param LS-ARG-11 Linkage argument 11.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-ARG-8 LS-ARG-9
               LS-ARG-10 LS-ARG-11 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rec_arr_to_insert"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           BY VALUE LS-ARG-7
           BY VALUE LS-ARG-8
           BY VALUE LS-ARG-9
           BY REFERENCE LS-ARG-10
           BY REFERENCE LS-ARG-11
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-REC-ARR-TO-D4A.

      * | @brief Dehydrates a contiguous `OCCURS` record array into
      * `sql_rowset_t`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] rec_array Contiguous wire record array.
      * | @param[in] row_count Number of rows.
      * | @param[in] wire_opts Optional wire options.
      * | @param[out] out_rowset Receives newly allocated
      * `cobol_serde_sql_rowset_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-REC-ARR-TO-0CE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rec_arr_to_rowset.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-REC-ARR-TO-0CE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-REC-ARR-TO-0CE Invoke C symbol
      * cobol_serde_sql_rec_arr_to_rowset.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rec_arr_to_rowset"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-REC-ARR-TO-0CE.

      * | @brief Bulk-hydrates a contiguous `OCCURS` record array from
      * `sql_rowset_t`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] rowset_hdl Source SQL rowset handle.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] validate_88 Non-zero to enforce level-88 domain
      * constraints.
      * | @param[out] out_rec_array Destination contiguous wire record
      * table.
      * | @param[in] max_rows Maximum row capacity of `out_rec_array`.
      * | @param[out] out_row_count Receives exact row count.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-REC-ARR-FR-86D
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rec_arr_from_rowset.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-REC-ARR-FR-86D.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 PIC X(16).
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE POINTER.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-REC-ARR-FR-86D Invoke C symbol
      * cobol_serde_sql_rec_arr_from_rowset.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rec_arr_from_rowset"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY REFERENCE LS-ARG-6
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-REC-ARR-FR-86D.

      * | @brief Parses multi-row `INSERT ... VALUES (...), (...)` dump
      * into
      * | `out_rec_array`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[in] sql_text Multi-row SQL `INSERT` or `VALUES` dump
      * text.
      * | @param[in] sql_len Byte length of `sql_text`.
      * | @param[in] wire_opts Optional wire options.
      * | @param[in] validate_88 Non-zero to enforce level-88 domain
      * constraints.
      * | @param[out] out_rec_array Destination contiguous wire record
      * table.
      * | @param[in] max_rows Maximum row capacity of `out_rec_array`.
      * | @param[out] out_row_count Receives exact parsed row count.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-REC-ARR-FR-534
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rec_arr_from_values_sql.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-REC-ARR-FR-534.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(16).
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE POINTER.
      * @record LS-ARG-6 FFI linkage parameter 6.
       01 LS-ARG-6 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-7 FFI linkage parameter 7.
       01 LS-ARG-7 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-REC-ARR-FR-534 Invoke C symbol
      * cobol_serde_sql_rec_arr_from_values_sql.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-ARG-6 Linkage argument 6.
      * @param LS-ARG-7 Linkage argument 7.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-ARG-6 LS-ARG-7 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rec_arr_from_values_sql"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           BY VALUE LS-ARG-6
           BY REFERENCE LS-ARG-7
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-REC-ARR-FR-534.

      * | @brief Allocates a new empty driver-agnostic SQL row map
      * handle.
      * | @param[out] out_row Receives new `cobol_serde_sql_row_t`
      * handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-NEW
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_new.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-NEW.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-NEW Invoke C symbol
      * cobol_serde_sql_row_new.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_new"
           USING
           BY REFERENCE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-NEW.

      * | @brief Returns the number of columns in `row`.
      * | @param[in] row SQL row handle.
      * | @param[out] out_cols Receives column count.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-COL-COUNT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_col_count.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-COL-COUNT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-COL-COUNT Invoke C symbol
      * cobol_serde_sql_row_col_count.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_col_count"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-COL-COUNT.

      * | @brief Copies column name at 0-based `col_idx` in `row` into
      * `out_buf`.
      * | @param[in] row SQL row handle.
      * | @param[in] col_idx 0-based column index.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact column name length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-COL-NAME
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_col_name.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-COL-NAME.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-COL-NAME Invoke C symbol
      * cobol_serde_sql_row_col_name.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_col_name"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-COL-NAME.

      * | @brief Sets or appends a `NULL` column cell on `row`.
      * | @param[in,out] row SQL row handle.
      * | @param[in] col_name Column name buffer.
      * | @param[in] name_len Byte length of `col_name`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-SET-NULL
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_set_null.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-SET-NULL.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-SET-NULL Invoke C symbol
      * cobol_serde_sql_row_set_null.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_set_null"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-SET-NULL.

      * | @brief Sets or appends a 64-bit integer column cell on `row`.
      * | @param[in,out] row SQL row handle.
      * | @param[in] col_name Column name buffer.
      * | @param[in] name_len Byte length of `col_name`.
      * | @param[in] val Signed 64-bit integer value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-SET-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_set_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-SET-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-SET-I64 Invoke C symbol
      * cobol_serde_sql_row_set_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_set_i64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-SET-I64.

      * | @brief Sets or appends a `double` column cell on `row`.
      * | @param[in,out] row SQL row handle.
      * | @param[in] col_name Column name buffer.
      * | @param[in] name_len Byte length of `col_name`.
      * | @param[in] val IEEE-754 double value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-SET-F64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_set_f64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-SET-F64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE COMP-2.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-SET-F64 Invoke C symbol
      * cobol_serde_sql_row_set_f64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_set_f64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-SET-F64.

      * | @brief Sets or appends an exact 38-digit decimal column cell
      * on `row`.
      * | @param[in,out] row SQL row handle.
      * | @param[in] col_name Column name buffer.
      * | @param[in] name_len Byte length of `col_name`.
      * | @param[in] dec Exact decimal value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-SET-DE-DA2
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_set_decimal.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-SET-DE-DA2.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-SET-DE-DA2 Invoke C symbol
      * cobol_serde_sql_row_set_decimal.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_set_decimal"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-SET-DE-DA2.

      * | @brief Sets or appends a UTF-8 string column cell on `row`.
      * | @param[in,out] row SQL row handle.
      * | @param[in] col_name Column name buffer.
      * | @param[in] name_len Byte length of `col_name`.
      * | @param[in] str_buf UTF-8 string buffer.
      * | @param[in] str_len Byte length of `str_buf`.
      * | @param[in] trim_spaces Non-zero to strip trailing spaces.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-SET-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_set_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-SET-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-5 FFI linkage parameter 5.
       01 LS-ARG-5 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-SET-STR Invoke C symbol
      * cobol_serde_sql_row_set_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-ARG-5 Linkage argument 5.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-ARG-5 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_set_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           BY VALUE LS-ARG-5
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-SET-STR.

      * | @brief Sets or appends a raw binary BLOB column cell on `row`.
      * | @param[in,out] row SQL row handle.
      * | @param[in] col_name Column name buffer.
      * | @param[in] name_len Byte length of `col_name`.
      * | @param[in] blob_bytes Raw binary buffer.
      * | @param[in] blob_len Exact byte length of `blob_bytes`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-SET-BLOB
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_set_blob.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-SET-BLOB.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-SET-BLOB Invoke C symbol
      * cobol_serde_sql_row_set_blob.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_set_blob"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY VALUE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-SET-BLOB.

      * | @brief Inspects the value kind at 0-based `col_idx` in `row`.
      * | @param[in] row SQL row handle.
      * | @param[in] col_idx 0-based column index.
      * | @param[out] out_kind Receives `cobol_serde_sql_val_kind_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-GET-TYPE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_get_type.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-GET-TYPE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-GET-TYPE Invoke C symbol
      * cobol_serde_sql_row_get_type.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_get_type"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-GET-TYPE.

      * | @brief Checks if column `col_idx` in `row` is SQL `NULL`.
      * | @param[in] row SQL row handle.
      * | @param[in] col_idx 0-based column index.
      * | @param[out] out_is_null Receives `1` if `NULL`, `0` otherwise.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-GET-IS-F14
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_get_is_null.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-GET-IS-F14.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-GET-IS-F14 Invoke C symbol
      * cobol_serde_sql_row_get_is_null.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_get_is_null"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-GET-IS-F14.

      * | @brief Reads signed 64-bit integer from column `col_idx` in
      * `row`.
      * | @param[in] row SQL row handle.
      * | @param[in] col_idx 0-based column index.
      * | @param[out] out_val Receives signed 64-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-GET-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_get_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-GET-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-GET-I64 Invoke C symbol
      * cobol_serde_sql_row_get_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_get_i64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-GET-I64.

      * | @brief Reads `double` from column `col_idx` in `row`.
      * | @param[in] row SQL row handle.
      * | @param[in] col_idx 0-based column index.
      * | @param[out] out_val Receives `double`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-GET-F64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_get_f64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-GET-F64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE COMP-2.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-GET-F64 Invoke C symbol
      * cobol_serde_sql_row_get_f64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_get_f64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-GET-F64.

      * | @brief Reads exact 38-digit decimal from column `col_idx` in
      * `row`.
      * | @param[in] row SQL row handle.
      * | @param[in] col_idx 0-based column index.
      * | @param[out] out_dec Receives exact decimal value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-GET-DE-920
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_get_decimal.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-GET-DE-920.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-GET-DE-920 Invoke C symbol
      * cobol_serde_sql_row_get_decimal.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_get_decimal"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-GET-DE-920.

      * | @brief Reads UTF-8 string from column `col_idx` in `row` into
      * `out_buf`.
      * | @param[in] row SQL row handle.
      * | @param[in] col_idx 0-based column index.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact string length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-GET-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_get_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-GET-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-GET-STR Invoke C symbol
      * cobol_serde_sql_row_get_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_get_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-GET-STR.

      * | @brief Reads raw BLOB bytes from column `col_idx` in `row`
      * into `out_blob`.
      * | @param[in] row SQL row handle.
      * | @param[in] col_idx 0-based column index.
      * | @param[out] out_blob Destination raw byte buffer.
      * | @param[in] blob_cap Capacity of `out_blob`.
      * | @param[out] out_len Receives exact BLOB byte length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-GET-BLOB
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_get_blob.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-GET-BLOB.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-GET-BLOB Invoke C symbol
      * cobol_serde_sql_row_get_blob.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_get_blob"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-GET-BLOB.

      * | @brief Converts `row` into an owned `JSONObject` value handle.
      * | @param[in] row SQL row handle.
      * | @param[out] out_val Receives newly allocated JSON object value
      * handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-TO-JSO-693
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_to_json_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-TO-JSO-693.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-TO-JSO-693 Invoke C symbol
      * cobol_serde_sql_row_to_json_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_to_json_val"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-TO-JSO-693.

      * | @brief Builds a `cobol_serde_sql_row_t` from a `JSONObject`
      * value handle.
      * | @param[in] val Source JSON object value handle.
      * | @param[out] out_row Receives newly allocated SQL row handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROW-FROM-J-81B
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_from_json_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-FROM-J-81B.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-FROM-J-81B Invoke C symbol
      * cobol_serde_sql_row_from_json_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_from_json_val"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-FROM-J-81B.

      * | @brief Frees a `cobol_serde_sql_row_t` handle.
      * | @param[in] row SQL row handle to release.
      * | @return `COBOL_SERDE_OK` or handle error code.
      * @module COBOL-SERDE-SQL-ROW-FREE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_row_free.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROW-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROW-FREE Invoke C symbol
      * cobol_serde_sql_row_free.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_row_free"
           USING
           BY VALUE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROW-FREE.

      * | @brief Allocates a new empty ordered
      * `cobol_serde_sql_rowset_t` handle.
      * | @param[out] out_rowset Receives new SQL rowset handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROWSET-NEW
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rowset_new.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROWSET-NEW.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROWSET-NEW Invoke C symbol
      * cobol_serde_sql_rowset_new.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rowset_new"
           USING
           BY REFERENCE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROWSET-NEW.

      * | @brief Returns the number of rows in `rowset`.
      * | @param[in] rowset SQL rowset handle.
      * | @param[out] out_count Receives row count.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROWSET-COUNT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rowset_count.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROWSET-COUNT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROWSET-COUNT Invoke C symbol
      * cobol_serde_sql_rowset_count.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rowset_count"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROWSET-COUNT.

      * | @brief Deep-copies `row` and appends it to `rowset`.
      * | @param[in,out] rowset Target SQL rowset handle.
      * | @param[in] row Source SQL row handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROWSET-APPEND
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rowset_append.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROWSET-APPEND.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROWSET-APPEND Invoke C symbol
      * cobol_serde_sql_rowset_append.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rowset_append"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROWSET-APPEND.

      * | @brief Deep-copies the row at 0-based `row_idx` in `rowset`
      * into `out_row`.
      * | @param[in] rowset SQL rowset handle.
      * | @param[in] row_idx 0-based row index.
      * | @param[out] out_row Receives newly allocated row handle copy.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROWSET-AT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rowset_at.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROWSET-AT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROWSET-AT Invoke C symbol
      * cobol_serde_sql_rowset_at.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rowset_at"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROWSET-AT.

      * | @brief Converts `rowset` into a `JSONArray` of `JSONObject`
      * rows.
      * | @param[in] rowset SQL rowset handle.
      * | @param[out] out_arr_val Receives newly allocated JSON array
      * value handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROWSET-TO-FC2
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rowset_to_json_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROWSET-TO-FC2.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROWSET-TO-FC2 Invoke C symbol
      * cobol_serde_sql_rowset_to_json_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rowset_to_json_val"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROWSET-TO-FC2.

      * | @brief Builds a `cobol_serde_sql_rowset_t` from a `JSONArray`
      * of objects.
      * | @param[in] arr_val Source JSON array value handle.
      * | @param[out] out_rowset Receives newly allocated SQL rowset
      * handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-ROWSET-FRO-90A
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rowset_from_json_val.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROWSET-FRO-90A.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROWSET-FRO-90A Invoke C symbol
      * cobol_serde_sql_rowset_from_json_val.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rowset_from_json_val"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROWSET-FRO-90A.

      * | @brief Frees a `cobol_serde_sql_rowset_t` handle and all owned
      * rows.
      * | @param[in] rowset SQL rowset handle to release.
      * | @return `COBOL_SERDE_OK` or handle error code.
      * @module COBOL-SERDE-SQL-ROWSET-FREE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_rowset_free.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-ROWSET-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-ROWSET-FREE Invoke C symbol
      * cobol_serde_sql_rowset_free.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_rowset_free"
           USING
           BY VALUE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-ROWSET-FREE.

      * | @brief Returns the number of bound parameters in `params`.
      * | @param[in] params SQL bind-parameter handle.
      * | @param[out] out_count Receives parameter count.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-PARAMS-COUNT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_params_count.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-PARAMS-COUNT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-PARAMS-COUNT Invoke C symbol
      * cobol_serde_sql_params_count.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_params_count"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-PARAMS-COUNT.

      * | @brief Inspects parameter kind at 0-based `idx` in `params`.
      * | @param[in] params SQL bind-parameter handle.
      * | @param[in] idx 0-based parameter index.
      * | @param[out] out_kind Receives `cobol_serde_sql_val_kind_t`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-PARAMS-GET-CBC
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_params_get_type.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-PARAMS-GET-CBC.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-PARAMS-GET-CBC Invoke C symbol
      * cobol_serde_sql_params_get_type.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_params_get_type"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-PARAMS-GET-CBC.

      * | @brief Checks if parameter `idx` in `params` is SQL `NULL`.
      * | @param[in] params SQL bind-parameter handle.
      * | @param[in] idx 0-based parameter index.
      * | @param[out] out_is_null Receives `1` if `NULL`, `0` otherwise.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-PARAMS-GET-C8B
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_params_get_is_null.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-PARAMS-GET-C8B.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-PARAMS-GET-C8B Invoke C symbol
      * cobol_serde_sql_params_get_is_null.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_params_get_is_null"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-PARAMS-GET-C8B.

      * | @brief Reads signed 64-bit integer from parameter `idx` in
      * `params`.
      * | @param[in] params SQL bind-parameter handle.
      * | @param[in] idx 0-based parameter index.
      * | @param[out] out_val Receives signed 64-bit integer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-PARAMS-GET-I64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_params_get_i64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-PARAMS-GET-I64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-DOUBLE SIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-PARAMS-GET-I64 Invoke C symbol
      * cobol_serde_sql_params_get_i64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_params_get_i64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-PARAMS-GET-I64.

      * | @brief Reads `double` from parameter `idx` in `params`.
      * | @param[in] params SQL bind-parameter handle.
      * | @param[in] idx 0-based parameter index.
      * | @param[out] out_val Receives `double`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-PARAMS-GET-F64
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_params_get_f64.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-PARAMS-GET-F64.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE COMP-2.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-PARAMS-GET-F64 Invoke C symbol
      * cobol_serde_sql_params_get_f64.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_params_get_f64"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-PARAMS-GET-F64.

      * | @brief Reads exact 38-digit decimal from parameter `idx` in
      * `params`.
      * | @param[in] params SQL bind-parameter handle.
      * | @param[in] idx 0-based parameter index.
      * | @param[out] out_dec Receives exact decimal value.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-PARAMS-GET-E56
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_params_get_decimal.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-PARAMS-GET-E56.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 PIC X(44).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-PARAMS-GET-E56 Invoke C symbol
      * cobol_serde_sql_params_get_decimal.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_params_get_decimal"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-PARAMS-GET-E56.

      * | @brief Reads UTF-8 string from parameter `idx` in `params`
      * into `out_buf`.
      * | @param[in] params SQL bind-parameter handle.
      * | @param[in] idx 0-based parameter index.
      * | @param[out] out_buf Destination space-padded buffer.
      * | @param[in] buf_cap Capacity of `out_buf`.
      * | @param[out] out_len Receives exact string length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-PARAMS-GET-STR
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_params_get_str.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-PARAMS-GET-STR.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-PARAMS-GET-STR Invoke C symbol
      * cobol_serde_sql_params_get_str.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_params_get_str"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-PARAMS-GET-STR.

      * | @brief Reads raw BLOB bytes from parameter `idx` in `params`
      * into `out_blob`.
      * | @param[in] params SQL bind-parameter handle.
      * | @param[in] idx 0-based parameter index.
      * | @param[out] out_blob Destination raw byte buffer.
      * | @param[in] blob_cap Capacity of `out_blob`.
      * | @param[out] out_len Receives exact BLOB length.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SQL-PARAMS-GET-B49
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_params_get_blob.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-PARAMS-GET-B49.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-4 FFI linkage parameter 4.
       01 LS-ARG-4 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-PARAMS-GET-B49 Invoke C symbol
      * cobol_serde_sql_params_get_blob.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-ARG-4 Linkage argument 4.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-ARG-4 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_params_get_blob"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY VALUE LS-ARG-3
           BY REFERENCE LS-ARG-4
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-PARAMS-GET-B49.

      * | @brief Frees a `cobol_serde_sql_params_t` handle.
      * | @param[in] params SQL bind-parameter handle to release.
      * | @return `COBOL_SERDE_OK` or handle error code.
      * @module COBOL-SERDE-SQL-PARAMS-FREE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_sql_params_free.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SQL-PARAMS-FREE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SQL-PARAMS-FREE Invoke C symbol
      * cobol_serde_sql_params_free.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_sql_params_free"
           USING
           BY VALUE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SQL-PARAMS-FREE.

      * | @brief Wraps a raw `JSON_Value *` (`void *`) in a
      * `cobol_serde_val_t` handle.
      * | @param[in] raw_json_value_ptr Pointer to `JSON_Value` from
      * `c_cdd`.
      * | @param[in] take_ownership Non-zero to own & free on
      * `val_free`, `0` to
      * | borrow.
      * | @param[out] out_val Receives wrapped `cobol_serde_val_t`
      * handle.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-WRAP-RAW-JSON
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_wrap_raw_json.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-WRAP-RAW-JSON.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-WRAP-RAW-JSON Invoke C symbol
      * cobol_serde_wrap_raw_json.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_wrap_raw_json"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-WRAP-RAW-JSON.

      * | @brief Borrows the underlying `const JSON_Value *` without
      * transferring
      * | ownership.
      * | @param[in] val JSON value handle.
      * | @param[out] out_raw_json_value_ptr Receives `const JSON_Value
      * *` as `const
      * | void *`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-BORROW-RAW-JSON
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_borrow_raw_json.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-BORROW-RAW-JSON.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-BORROW-RAW-JSON Invoke C symbol
      * cobol_serde_borrow_raw_json.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_borrow_raw_json"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-BORROW-RAW-JSON.

      * | @brief Extracts ownership of `JSON_Value *` and frees the
      * owned wrapper
      * | `val`.
      * | @param[in] val Owned JSON value handle (`is_owned != 0`).
      * | @param[out] out_raw_json_value_ptr Receives extracted
      * `JSON_Value *` (`void
      * | `).
      * | @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_STALE_HANDLE` if
      * borrowed.
      * @module COBOL-SERDE-TAKE-RAW-JSON
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_take_raw_json.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-TAKE-RAW-JSON.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-TAKE-RAW-JSON Invoke C symbol
      * cobol_serde_take_raw_json.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_take_raw_json"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-TAKE-RAW-JSON.

      * | @brief Borrows the synchronized `const struct cdd_type_info *`
      * from
      * | `type_hdl`.
      * | @param[in] type_hdl Parsed type handle.
      * | @param[out] out_cdd_type_info_ptr Receives `const struct
      * cdd_type_info *`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-BORROW-CDD-TYP-F90
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_borrow_cdd_type_info.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-BORROW-CDD-TYP-F90.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-BORROW-CDD-TYP-F90 Invoke C symbol
      * cobol_serde_borrow_cdd_type_info.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_borrow_cdd_type_info"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-BORROW-CDD-TYP-F90.

      * | @brief Borrows the synchronized `const struct cdd_enum_info *`
      * from
      * | `enm_hdl`.
      * | @param[in] enm_hdl Enum descriptor handle.
      * | @param[out] out_cdd_enum_info_ptr Receives `const struct
      * cdd_enum_info *`.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-BORROW-CDD-ENU-AE6
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_borrow_cdd_enum_info.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-BORROW-CDD-ENU-AE6.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-BORROW-CDD-ENU-AE6 Invoke C symbol
      * cobol_serde_borrow_cdd_enum_info.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_borrow_cdd_enum_info"
           USING
           BY VALUE LS-ARG-0
           BY REFERENCE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-BORROW-CDD-ENU-AE6.

      * | @brief Registers or looks up a `(slot, gen)` pair in the
      * 256-slot table.
      * | @param[in] kind Handle kind tag.
      * | @param[in] handle Active opaque handle pointer.
      * | @param[out] out_slot Receives 1-based slot index (`1..256`).
      * | @param[out] out_gen Receives 32-bit generation counter.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-SLOT-FROM-HANDLE
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_slot_from_handle.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-SLOT-FROM-HANDLE.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE POINTER.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-SLOT-FROM-HANDLE Invoke C symbol
      * cobol_serde_slot_from_handle.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_slot_from_handle"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY REFERENCE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-SLOT-FROM-HANDLE.

      * | @brief Resolves `(slot, gen)` back to its live opaque handle
      * pointer.
      * | @param[in] kind Handle kind tag.
      * | @param[in] slot 1-based slot index (`1..256`).
      * | @param[in] gen Expected 32-bit generation counter.
      * | @param[out] out_handle Receives validated opaque handle
      * pointer.
      * | @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_HANDLE`, or
      * | `STALE_HANDLE`.
      * @module COBOL-SERDE-HANDLE-FROM-SLOT
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_handle_from_slot.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-HANDLE-FROM-SLOT.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE BINARY-LONG SIGNED.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-2 FFI linkage parameter 2.
       01 LS-ARG-2 USAGE BINARY-LONG UNSIGNED.
      * @record LS-ARG-3 FFI linkage parameter 3.
       01 LS-ARG-3 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-HANDLE-FROM-SLOT Invoke C symbol
      * cobol_serde_handle_from_slot.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-ARG-2 Linkage argument 2.
      * @param LS-ARG-3 Linkage argument 3.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-ARG-2 LS-ARG-3
               LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_handle_from_slot"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           BY VALUE LS-ARG-2
           BY REFERENCE LS-ARG-3
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-HANDLE-FROM-SLOT.

      * | @brief Executes an operation via the `1088`-byte native-binary
      * `COMMAREA`.
      * | @param[in,out] commarea Single-argument `COMMAREA` block.
      * | @return `COBOL_SERDE_OK` or error code (also stored in
      * `commarea->status`).
      * @module COBOL-SERDE-COMMAREA-DISPATCH
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_commarea_dispatch.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-COMMAREA-DISPATCH.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 PIC X(1088).
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-COMMAREA-DISPATCH Invoke C symbol
      * cobol_serde_commarea_dispatch.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_commarea_dispatch"
           USING
           BY REFERENCE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-COMMAREA-DISPATCH.

      * | @brief Executes an operation via the `1152`-byte pure ASCII
      * `USAGE DISPLAY`
      * | block.
      * | @param[in,out] display_buf Endian-independent `PIC 9` / `PIC
      * X` communication
      * | area.
      * | @return `COBOL_SERDE_OK` or error code (also formatted into
      * status digits).
      * @module COBOL-SERDE-DISPLAY-DISPATCH
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_display_dispatch.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-DISPLAY-DISPATCH.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-DISPLAY-DISPATCH Invoke C symbol
      * cobol_serde_display_dispatch.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_display_dispatch"
           USING
           BY VALUE LS-ARG-0
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-DISPLAY-DISPATCH.

      * | @brief Binds a shared `USAGE DISPLAY` buffer for
      * `COBOL-60`..`COBOL-65`
      * | `PERFORM`.
      * | @param[in,out] buf Shared `COBOL_SERDE_DISPLAY_CA_BYTE_SIZE`
      * buffer (or
      * | `NULL`).
      * | @param[in] cap Capacity of `buf` in bytes.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-COMM60-BIND
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_comm60_bind.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-COMM60-BIND.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-ARG-0 FFI linkage parameter 0.
       01 LS-ARG-0 USAGE POINTER.
      * @record LS-ARG-1 FFI linkage parameter 1.
       01 LS-ARG-1 USAGE BINARY-LONG UNSIGNED.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-COMM60-BIND Invoke C symbol
      * cobol_serde_comm60_bind.
      * @param LS-ARG-0 Linkage argument 0.
      * @param LS-ARG-1 Linkage argument 1.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-ARG-0 LS-ARG-1 LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_comm60_bind"
           USING
           BY VALUE LS-ARG-0
           BY VALUE LS-ARG-1
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-COMM60-BIND.

      * | @brief Executes `cobol_serde_display_dispatch` on the bound
      * `COMMON` buffer.
      * | @return `COBOL_SERDE_OK` or error code.
      * @module COBOL-SERDE-COMM60-EXEC
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_comm60_exec.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-COMM60-EXEC.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-COMM60-EXEC Invoke C symbol
      * cobol_serde_comm60_exec.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_comm60_exec"
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-COMM60-EXEC.

      * | @brief Frees all active legacy registry handles and staging
      * buffers.
      * | @return `COBOL_SERDE_OK`.
      * @module COBOL-SERDE-LEGACY-RESET
      * @details Auto-generated COBOL FFI wrapper for C symbol
      * cobol_serde_legacy_reset.
       IDENTIFICATION DIVISION.
       PROGRAM-ID. COBOL-SERDE-LEGACY-RESET.
       DATA DIVISION.
       WORKING-STORAGE SECTION.
       COPY "cobol_serde.cpy".
       LINKAGE SECTION.
      * @record LS-RET FFI scalar return slot.
       01 LS-RET USAGE BINARY-LONG SIGNED.
      * @subprogram COBOL-SERDE-LEGACY-RESET Invoke C symbol
      * cobol_serde_legacy_reset.
      * @param LS-RET Output return slot.
      * @return Populates LS-RET when non-void and executes GOBACK.
      * @errors Propagates C status via LS-RET; zero STOP RUN.
       PROCEDURE DIVISION USING LS-RET.
      * @paragraph MAIN-ENTRY Marshal arguments and invoke C target.
       MAIN-ENTRY.
           CALL "cobol_serde_legacy_reset"
           RETURNING LS-RET
           END-CALL
           GOBACK.
       END PROGRAM COBOL-SERDE-LEGACY-RESET.

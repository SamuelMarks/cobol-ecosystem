/**
 * @file cobol_serde_tool_io.h
 * @brief Strict ISO C89 static analysis, source instrumentation, and coverage
 * verification engine backing `CSRDDOCC`, `CSRDTYPC`, `CSRDLINT`, `CSRDINST`,
 * `CSRDCOVR`, and `CSRDCOVC`.
 * @defgroup cobol_serde_tool_io COBOL Static Verifier & Coverage Engine
 * @{
 */

#ifndef COBOL_SERDE_TOOL_IO_H
/** @brief Include guard for `cobol_serde_tool_io.h`. */
#define COBOL_SERDE_TOOL_IO_H

/* clang-format off */
#include "cobol_serde_error.h"
#include "cobol_serde_export.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * @brief Byte-exact 52-byte wire record shared with `CSRDDOCC.cbl`
 * (`CSRDDOCB`).
 */
typedef struct csrd_doc_stats {
  unsigned int file_tot;   /**< Total COBOL files analyzed */
  unsigned int file_cov;   /**< Files with `@file` and `@brief` */
  unsigned int mod_tot;    /**< Total modules/units analyzed */
  unsigned int mod_cov;    /**< Modules/units with `@module` */
  unsigned int cls_tot;    /**< Total CLASS-ID, 01/77 record, and TYPEDEFs */
  unsigned int cls_cov;    /**< Documented CLASS-ID, record, and TYPEDEFs */
  unsigned int fld_tot;    /**< Total 02..49, 66, and 88 fields */
  unsigned int fld_cov;    /**< Documented 02..49, 66, and 88 fields */
  unsigned int fn_tot;     /**< Total subprograms, methods, UDFs, paragraphs */
  unsigned int fn_cov;     /**< Fully documented callable/procedural units */
  unsigned int arg_tot;    /**< Total PROCEDURE DIVISION USING arguments */
  unsigned int arg_cov;    /**< Positional `@param`-matched USING arguments */
  unsigned int violations; /**< Total documentation violations detected */
} csrd_doc_stats_t;

/**
 * @brief Byte-exact 16-byte wire record shared with `CSRDTYPC.cbl`
 * (`CSRDTYPB`).
 */
typedef struct csrd_type_stats {
  unsigned int handles_checked;   /**< Public handle/envelope records checked */
  unsigned int copybooks_checked; /**< Era-I/Era-II pointerless copybooks */
  unsigned int subprogs_checked;  /**< SDK subprograms verified */
  unsigned int violations;        /**< Total strong-typing violations */
} csrd_type_stats_t;

/**
 * @brief Byte-exact 16-byte wire record shared with `CSRDLINT.cbl`
 * (`CSRDLNTB`).
 */
typedef struct csrd_lint_stats {
  unsigned int files_checked; /**< Library files linted */
  unsigned int calls_checked; /**< CALL statements verified */
  unsigned int lines_checked; /**< Fixed/Dual lines checked for <=72 cols */
  unsigned int violations;    /**< Total lint violations */
} csrd_lint_stats_t;

/**
 * @brief Byte-exact 16-byte wire record shared with `CSRDINST.cbl`
 * (`CSRDINSB`).
 */
typedef struct csrd_inst_stats {
  unsigned int files_inst;    /**< Total COBOL source files instrumented */
  unsigned int fn_probes;     /**< Emitted callable/paragraph probes */
  unsigned int line_probes;   /**< Emitted executable statement line probes */
  unsigned int branch_probes; /**< Emitted branch arm probes */
} csrd_inst_stats_t;

/**
 * @brief Byte-exact 28-byte wire record shared with `CSRDCOVC.cbl`
 * (`CSRDCOVB`).
 */
typedef struct csrd_cov_stats {
  unsigned int fn_tot;   /**< Total function/paragraph probes in manifest */
  unsigned int fn_cov;   /**< Executed function/paragraph probes */
  unsigned int line_tot; /**< Total executable line probes in manifest */
  unsigned int line_cov; /**< Executed line probes */
  unsigned int br_tot;   /**< Total branch arm probes in manifest */
  unsigned int br_cov;   /**< Executed branch arm probes */
  unsigned int missed;   /**< Total uncovered probes across all metrics */
} csrd_cov_stats_t;

/**
 * @brief Overrides the manifest path read by `csrd_tool_check_*_repo`.
 * @param[in] manifest_path NUL-terminated file path, or NULL/empty for default
 * `config/cobol-sources.lst`.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_INVALID_ARG` if path >= 512 B.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_tool_set_manifest(const char *manifest_path);

/**
 * @brief Controls diagnostic stderr logging during verifier checks.
 * @param[in] quiet Non-zero to suppress violation messages during negative
 * tests; zero for normal CLI output.
 * @return `COBOL_SERDE_OK`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_tool_set_quiet(int quiet);

/**
 * @brief Writes a minimal self-test manifest and fixture COBOL program for
 * `TTOOLS.cbl` coverage cycle testing.
 * @param[in] manifest_path NUL-terminated destination manifest file path.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_ARG`, or
 * `COBOL_SERDE_ERR_IO`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_test_write_tiny_manifest(const char *manifest_path);

/**
 * @brief Verifies 100% COBOL documentation coverage on an in-memory buffer.
 * @param[in] vpath Virtual/relative path string.
 * @param[in] vpath_len Active byte length of `vpath`.
 * @param[in] src Source text bytes.
 * @param[in] src_len Active byte length of `src`.
 * @param[in,out] io_stats Accumulator receiving coverage counts and violations.
 * @return `COBOL_SERDE_OK` when zero new violations, else
 * `COBOL_SERDE_ERR_SCHEMA_INVALID` or `COBOL_SERDE_ERR_NULL_POINTER`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_tool_check_doc_buf(const char *vpath, unsigned int vpath_len,
                        const char *src, unsigned int src_len,
                        csrd_doc_stats_t *io_stats);

/**
 * @brief Runs `csrd_tool_check_doc_buf` across every file in the manifest.
 * @param[out] out_stats Receives repository-wide COBOL doc coverage totals.
 * @return `COBOL_SERDE_OK` when 100% covered, `COBOL_SERDE_ERR_SCHEMA_INVALID`,
 * `COBOL_SERDE_ERR_NULL_POINTER`, or `COBOL_SERDE_ERR_IO`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_tool_check_doc_repo(csrd_doc_stats_t *out_stats);

/**
 * @brief Verifies strong-typing invariants on an in-memory COBOL buffer.
 * @param[in] vpath Virtual/relative path string.
 * @param[in] vpath_len Active byte length of `vpath`.
 * @param[in] src Source text bytes.
 * @param[in] src_len Active byte length of `src`.
 * @param[in,out] io_stats Accumulator receiving strong-typing counts.
 * @return `COBOL_SERDE_OK` when valid, else `COBOL_SERDE_ERR_SCHEMA_INVALID`
 * or `COBOL_SERDE_ERR_NULL_POINTER`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_tool_check_type_buf(const char *vpath, unsigned int vpath_len,
                         const char *src, unsigned int src_len,
                         csrd_type_stats_t *io_stats);

/**
 * @brief Runs `csrd_tool_check_type_buf` across every file in the manifest.
 * @param[out] out_stats Receives repository-wide strong-typing totals.
 * @return `COBOL_SERDE_OK` when valid, `COBOL_SERDE_ERR_SCHEMA_INVALID`,
 * `COBOL_SERDE_ERR_NULL_POINTER`, or `COBOL_SERDE_ERR_IO`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_tool_check_type_repo(csrd_type_stats_t *out_stats);

/**
 * @brief Verifies zero-panic, checked-CALL, and 72-column lint invariants on
 * an in-memory COBOL library buffer.
 * @param[in] vpath Virtual/relative path string.
 * @param[in] vpath_len Active byte length of `vpath`.
 * @param[in] src Source text bytes.
 * @param[in] src_len Active byte length of `src`.
 * @param[in,out] io_stats Accumulator receiving lint counts and violations.
 * @return `COBOL_SERDE_OK` when clean, else `COBOL_SERDE_ERR_SCHEMA_INVALID`
 * or `COBOL_SERDE_ERR_NULL_POINTER`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_tool_check_lint_buf(const char *vpath, unsigned int vpath_len,
                         const char *src, unsigned int src_len,
                         csrd_lint_stats_t *io_stats);

/**
 * @brief Runs `csrd_tool_check_lint_buf` across all library files in manifest.
 * @param[out] out_stats Receives repository-wide lint totals.
 * @return `COBOL_SERDE_OK` when clean, `COBOL_SERDE_ERR_SCHEMA_INVALID`,
 * `COBOL_SERDE_ERR_NULL_POINTER`, or `COBOL_SERDE_ERR_IO`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_tool_check_lint_repo(csrd_lint_stats_t *out_stats);

/**
 * @brief Configures probe manifest and runtime hit data file paths and clears
 * the in-process seen-probe bitmap.
 * @param[in] probes_path NUL-terminated TSV path, or NULL/empty for default.
 * @param[in] data_path NUL-terminated binary hit file path, or NULL/empty.
 * @return `COBOL_SERDE_OK` or `COBOL_SERDE_ERR_INVALID_ARG` if path >= 512 B.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_cov_set_paths(const char *probes_path, const char *data_path);

/**
 * @brief Records a runtime coverage hit for a 6-digit probe identifier string
 * (`"000001"`..`"032767"`), persisting newly-seen IDs immediately.
 * @param[in] id6 6-byte ASCII decimal probe identifier.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_ARG`,
 * `COBOL_SERDE_ERR_NULL_POINTER`, or `COBOL_SERDE_ERR_IO`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_cov_hit_str(const char *id6);

/**
 * @brief Instruments an in-memory COBOL source buffer with function, line, and
 * branch coverage probes calling `CSRDCOVR` (or `csrd_cov_hit_str`).
 * @param[in] vpath Virtual/relative source file path.
 * @param[in] vpath_len Active byte length of `vpath`.
 * @param[in] src Input COBOL source text bytes.
 * @param[in] src_len Active byte length of `src`.
 * @param[out] out_src Destination buffer receiving instrumented COBOL text.
 * @param[in] out_cap Byte capacity of `out_src`.
 * @param[out] out_len Receives instrumented COBOL byte length.
 * @param[in,out] io_next_id Next 1-based probe ID counter (`>= 1`).
 * @param[in,out] out_tsv Destination buffer receiving appended TSV probe rows.
 * @param[in] tsv_cap Byte capacity of `out_tsv`.
 * @param[in,out] io_tsv_len Active byte length in `out_tsv`.
 * @param[in,out] io_stats Accumulator receiving emitted probe counts.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_ARG`,
 * `COBOL_SERDE_ERR_NULL_POINTER`, or `COBOL_SERDE_ERR_BUFFER_TOO_SMALL`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_tool_inst_buf(const char *vpath, unsigned int vpath_len, const char *src,
                   unsigned int src_len, char *out_src, unsigned int out_cap,
                   unsigned int *out_len, unsigned int *io_next_id,
                   char *out_tsv, unsigned int tsv_cap,
                   unsigned int *io_tsv_len, csrd_inst_stats_t *io_stats);

/**
 * @brief Instruments every SDK and tool `.cbl` file listed in the active
 * manifest into `out_dir` and writes the probe manifest TSV.
 * @param[in] out_dir Output root directory (space-padded or NUL-terminated).
 * @param[in] out_dir_len Active/buffer byte length of `out_dir`.
 * @param[out] out_stats Receives repository instrumentation totals.
 * @return `COBOL_SERDE_OK`, `COBOL_SERDE_ERR_INVALID_ARG`,
 * `COBOL_SERDE_ERR_NULL_POINTER`, or `COBOL_SERDE_ERR_IO`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_tool_inst_repo(const char *out_dir, unsigned int out_dir_len,
                    csrd_inst_stats_t *out_stats);

/**
 * @brief Evaluates 100.00% function, line, and branch coverage from the active
 * probe manifest TSV and accumulated binary hit file.
 * @param[out] out_stats Receives function, line, branch, and missed counts.
 * @return `COBOL_SERDE_OK` when 100.00% covered,
 * `COBOL_SERDE_ERR_SCHEMA_INVALID` when any probe was missed, or
 * `COBOL_SERDE_ERR_IO` / `COBOL_SERDE_ERR_NULL_POINTER`.
 */
COBOL_SERDE_EXPORT COBOL_SERDE_NO_DISCARD cobol_serde_error_t
csrd_tool_check_cov(csrd_cov_stats_t *out_stats);

#ifdef __cplusplus
}
#endif /* __cplusplus */

/** @} */
#endif /* COBOL_SERDE_TOOL_IO_H */

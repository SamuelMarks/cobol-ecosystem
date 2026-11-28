#!/usr/bin/env python3
"""
@file csrd_py_error.py
@module cobol_serde_quality
@brief Single unified error enumeration shared across all cobol-serde Python
build, formatting, documentation, coverage, and badge verification scripts.
"""

from __future__ import annotations

import enum


class CsrdPyError(enum.IntEnum):
    """Unified integer error enumeration for all cobol-serde Python scripts.

    Attributes:
        OK: Operation succeeded with zero violations.
        UNFORMATTED_FILE: File differs from canonical formatted output.
        INVALID_UTF8: File contains invalid UTF-8 byte sequences or NUL bytes.
        INVALID_JSON: JSON file failed strict syntax parsing.
        COBOL_COLUMN_OVERFLOW: COBOL line exceeds Fixed-72 or Free-120 column bound.
        CLANG_FORMAT_FAILED: ``clang-format`` invocation failed on C89 file.
        IO_FAILURE: Filesystem read or write operation failed.
        DOC_COVERAGE_FAILED: Documentation coverage is below 100.00%.
        MISSING_COVERAGE_ARTIFACTS: Expected coverage report files are missing.
        INVALID_COVERAGE_DATA: Coverage report JSON or text failed validation.
        SHIELD_DRIFT: ``README.md`` shields differ from live coverage metrics.
    """

    OK = 0
    UNFORMATTED_FILE = 1
    INVALID_UTF8 = 2
    INVALID_JSON = 3
    COBOL_COLUMN_OVERFLOW = 4
    CLANG_FORMAT_FAILED = 5
    IO_FAILURE = 6
    DOC_COVERAGE_FAILED = 7
    MISSING_COVERAGE_ARTIFACTS = 8
    INVALID_COVERAGE_DATA = 9
    SHIELD_DRIFT = 10

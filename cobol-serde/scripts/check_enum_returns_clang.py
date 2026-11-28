#!/usr/bin/env python3
"""
@file check_enum_returns_clang.py
@module cobol_serde_lint
@brief Enforces single unified enum return type (cobol_serde_error_t) and
COBOL_SERDE_NO_DISCARD / warn_unused_result across all non-test, non-generated
C89 functions in cobol-serde using libclang.
"""

from __future__ import annotations

import argparse
import fnmatch
import glob
import os
import subprocess
import sys
from collections.abc import Sequence
from pathlib import Path

import clang.cindex
from clang.cindex import (
    CompilationDatabase,
    CompilationDatabaseError,
    CursorKind,
    LibclangError,
    TypeKind,
)

EXEMPT_FUNCTIONS = {
    "cdd_cobol_str_to_pic_x",
    "csrd_json_malloc_cb",
    "csrd_json_free_cb",
}


def configure_libclang(explicit_path: str | None = None) -> None:
    """Locate and bind libclang across macOS, Linux, and Windows.

    Args:
        explicit_path: Optional explicit directory or file path to ``libclang``.
    """
    if explicit_path:
        if os.path.isdir(explicit_path):
            clang.cindex.Config.set_library_path(explicit_path)
        else:
            clang.cindex.Config.set_library_file(explicit_path)
        return
    try:
        _ = clang.cindex.Config().lib
        return
    except (OSError, LibclangError):
        pass_fallback = True
    _ = pass_fallback
    patterns = [
        "/Library/Developer/CommandLineTools/usr/lib/libclang*.dylib",
        "/Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/lib/libclang*.dylib",
        "/opt/homebrew/opt/llvm/lib/libclang*.dylib",
        "/usr/local/opt/llvm/lib/libclang*.dylib",
        "/usr/lib/llvm-*/lib/libclang*.so*",
        "/usr/lib/x86_64-linux-gnu/libclang*.so*",
        "/usr/lib/aarch64-linux-gnu/libclang*.so*",
    ]
    for pat in patterns:
        for cand in glob.glob(pat):
            if "libclang-cpp" not in cand and os.path.isfile(cand):
                try:
                    clang.cindex.Config.set_library_file(cand)
                    _ = clang.cindex.Config().lib
                    return
                except (OSError, LibclangError):
                    pass_fallback = False


def should_exclude(
    filepath: str, exclude_patterns: Sequence[str], use_default_exceptions: bool
) -> bool:
    """Determine whether ``filepath`` should be excluded from AST checks.

    Args:
        filepath: Candidate file path.
        exclude_patterns: User-specified glob exclusions.
        use_default_exceptions: Whether to skip test and generated files.

    Returns:
        ``True`` if excluded, else ``False``.
    """
    path = Path(filepath)
    if any(part.startswith("build") or part == ".git" for part in path.parts):
        return True
    for pat in exclude_patterns:
        if fnmatch.fnmatch(filepath, pat) or fnmatch.fnmatch(path.name, pat):
            return True
    if use_default_exceptions:
        if fnmatch.fnmatch(path.name, "test_*.c") or fnmatch.fnmatch(
            path.name, "test_*.h"
        ):
            return True
        if any(p in path.parts for p in ("tests", "test", "_deps", "generated")):
            return True
    return False


def gather_files(
    paths: Sequence[str],
    exclude_patterns: Sequence[str],
    use_default_exceptions: bool,
) -> list[str]:
    """Gather all C source and header files under ``paths``.

    Args:
        paths: Input file or directory paths.
        exclude_patterns: Glob exclusions.
        use_default_exceptions: Whether to exclude tests and generated files.

    Returns:
        Sorted list of unique file paths.
    """
    found: list[str] = []
    for raw in paths:
        p = Path(raw)
        if p.is_file():
            found.append(str(p))
        elif p.is_dir():
            found.extend(str(x) for x in p.rglob("*.c"))
            found.extend(str(x) for x in p.rglob("*.h"))
    return sorted(
        {
            f
            for f in found
            if not should_exclude(f, exclude_patterns, use_default_exceptions)
        }
    )


def build_parse_args(
    filename: str, base_args: Sequence[str], comp_db: CompilationDatabase | None
) -> list[str]:
    """Construct libclang compiler arguments for ``filename``.

    Args:
        filename: Target C source or header file.
        base_args: Fallback compiler flags.
        comp_db: Optional CMake compilation database.

    Returns:
        List of compiler flags for ``libclang``.
    """
    args = list(base_args)
    if comp_db:
        cmds = comp_db.getCompileCommands(os.path.abspath(filename))
        if not cmds and filename.endswith(".h"):
            probe = os.path.abspath("src/cobol_serde_error.c")
            if os.path.isfile(probe):
                cmds = comp_db.getCompileCommands(probe)
        if cmds:
            raw_args = list(cmds[0].arguments)[1:]
            cmd_file = cmds[0].filename
            filtered: list[str] = []
            skip = False
            for a in raw_args:
                if skip:
                    skip = False
                    continue
                if a == "-o":
                    skip = True
                    continue
                if a in (
                    "-c",
                    filename,
                    os.path.abspath(filename),
                    cmd_file,
                    os.path.abspath(cmd_file),
                ):
                    continue
                filtered.append(a)
            if filename.endswith(".h"):
                hdr_args = ["-x", "c"]
                i = 0
                while i < len(filtered):
                    a = filtered[i]
                    if a in ("-I", "-D", "-isystem", "-isysroot") and i + 1 < len(
                        filtered
                    ):
                        hdr_args.extend([a, filtered[i + 1]])
                        i += 2
                        continue
                    if a.startswith(("-I", "-D", "-std=")):
                        hdr_args.append(a)
                    i += 1
                args = hdr_args
            else:
                args = filtered
    if sys.platform == "darwin" and "-isysroot" not in args:
        try:
            sdk = subprocess.check_output(
                ["xcrun", "--show-sdk-path"], text=True
            ).strip()
        except (OSError, subprocess.SubprocessError):
            sdk = ""
        if sdk and os.path.exists(sdk):
            args.extend(["-isysroot", sdk])
    for inc in (
        "include",
        "src",
        "src/generated",
        "tools",
        "../cdd-c/include",
        "../cdd-c/src",
    ):
        if os.path.isdir(inc) and not any(inc in a for a in args):
            args.append(f"-I{inc}")
    return args


def has_warn_unused_attr(cur: clang.cindex.Cursor, src_lines: list[str]) -> bool:
    """Check whether ``FUNCTION_DECL`` cursor carries warn_unused_result / NO_DISCARD.

    Args:
        cur: Function declaration cursor.
        src_lines: Source file lines for macro-spelling fallback.

    Returns:
        ``True`` if marked ``NO_DISCARD`` or ``warn_unused_result``.
    """
    for child in cur.get_children():
        if child.kind == CursorKind.WARN_UNUSED_RESULT_ATTR:
            return True
    line_idx = max(0, cur.location.line - 1)
    start = max(0, line_idx - 3)
    end = min(len(src_lines), line_idx + 2)
    window = "\n".join(src_lines[start:end])
    return "NO_DISCARD" in window or "warn_unused_result" in window


def check_file(
    filename: str,
    base_args: Sequence[str],
    comp_db: CompilationDatabase | None,
    use_default_exceptions: bool,
) -> int:
    """Parse ``filename`` and verify every function returns an enum with NO_DISCARD.

    Args:
        filename: C file path.
        base_args: Base clang parse arguments.
        comp_db: Optional compilation database.
        use_default_exceptions: Skip ``main`` / ``test_*`` when True.

    Returns:
        Number of violations found in ``filename``.
    """
    idx = clang.cindex.Index.create()
    args = build_parse_args(filename, base_args, comp_db)
    tu = idx.parse(filename, args=args)
    abs_target = os.path.abspath(filename)
    src_lines = Path(filename).read_text(encoding="utf-8").splitlines()
    errors = 0
    seen_decls: set[str] = set()

    for cur in tu.cursor.walk_preorder():
        if cur.kind != CursorKind.FUNCTION_DECL:
            continue
        if (
            not cur.location.file
            or os.path.abspath(cur.location.file.name) != abs_target
        ):
            continue
        if cur.spelling in EXEMPT_FUNCTIONS:
            continue
        if use_default_exceptions and (
            cur.spelling == "main" or cur.spelling.startswith("test_")
        ):
            continue
        canon = cur.result_type.get_canonical()
        if canon.kind != TypeKind.ENUM or "cobol_serde_error" not in canon.spelling:
            print(
                f"{filename}:{cur.location.line}:{cur.location.column}: "
                f"error: function '{cur.spelling}' must return single unified "
                f"cobol_serde_error_t (returned '{cur.result_type.spelling}')",
                file=sys.stderr,
            )
            errors += 1
        if cur.spelling not in seen_decls:
            seen_decls.add(cur.spelling)
            if (
                (not cur.is_definition() or filename.endswith(".c"))
                and not has_warn_unused_attr(cur, src_lines)
                and filename.endswith(".h")
            ):
                print(
                    f"{filename}:{cur.location.line}:{cur.location.column}: "
                    f"error: declaration '{cur.spelling}' missing COBOL_SERDE_NO_DISCARD",
                    file=sys.stderr,
                )
                errors += 1
    return errors


def main() -> int:
    """CLI entry point for enum-return and NO_DISCARD enforcement.

    Returns:
        ``0`` when all files pass, ``1`` otherwise.
    """
    parser = argparse.ArgumentParser(
        description="Enforce enum return types and NO_DISCARD via libclang."
    )
    parser.add_argument("paths", nargs="+", help="Files or directories to check")
    parser.add_argument(
        "-p", "--build-dir", help="Build directory with compile_commands.json"
    )
    parser.add_argument("--libclang-path", help="Explicit libclang library path")
    parser.add_argument(
        "--exclude-files", action="append", default=[], help="Glob exclusions"
    )
    parser.add_argument(
        "--no-default-exceptions", action="store_true", help="Check tests too"
    )
    args = parser.parse_args()

    configure_libclang(args.libclang_path)
    comp_db = None
    if args.build_dir:
        try:
            comp_db = CompilationDatabase.fromDirectory(args.build_dir)
        except CompilationDatabaseError as exc:
            print(
                f"Error loading compile_commands.json from {args.build_dir}: {exc}",
                file=sys.stderr,
            )
            return 1

    files = gather_files(args.paths, args.exclude_files, not args.no_default_exceptions)
    total = 0
    for f in files:
        total += check_file(
            f, ["-x", "c", "-std=c90"], comp_db, not args.no_default_exceptions
        )
    if total == 0:
        print(f"OK: {len(files)} C files passed enum-return & NO_DISCARD enforcement.")
    return 1 if total > 0 else 0


if __name__ == "__main__":
    sys.exit(main())

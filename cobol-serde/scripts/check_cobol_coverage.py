#!/usr/bin/env python3
"""
@file check_cobol_coverage.py
@module cobol_serde_coverage
@brief Measures real execution-instrumented function, line, and branch coverage
across both free-format (`cobol/free/cobol_serde_lib.cbl`) and fixed 80-column
(`cobol/fixed/cobol_serde_lib.cbl`) COBOL wrapper libraries by compiling GnuCOBOL
generated C (`cobc -C -fsource-location`) with `--coverage`, running the full
E2E COBOL test suites, and mapping `gcov -b` line/branch counters back to exact
COBOL source lines and `IF`/`EVALUATE` conditions. Also verifies 10/10 COBOL
standard era coverage (`COBOL-60` .. `COBOL-2023`).
"""

from __future__ import annotations

import argparse
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import TypedDict

MARKER_RE = re.compile(
    r"/\*\s*Line:\s*(\d+)\s*:\s*([A-Za-z0-9_-]+)(?:\s+([A-Za-z0-9_-]+))?\s*:\s*[^*]+\*/"
)
GCOV_LINE_RE = re.compile(r"^\s*([^:]+):\s*(\d+):(.*)$")
BRANCH_RE = re.compile(r"^branch\s+\d+\s+taken\s+(\d+)")
BRANCH_NEVER_RE = re.compile(r"^branch\s+\d+\s+never\s+executed")
LABEL_ONLY_RE = re.compile(r"^\s*l_\d+:\s*;\s*$")

COND_STMTS = {"IF", "EVALUATE"}
IGNORED_STMTS = {"last"}


class CobolCovReport(TypedDict):
    """Typed coverage summary produced by :func:`parse_cobol_gcov`."""

    label: str
    fn_hit: int
    fn_total: int
    line_hit: int
    line_total: int
    br_hit: int
    br_total: int
    missed_fn: list[str]
    missed_lines: list[tuple[int, str]]
    missed_br: list[tuple[int, int]]


def find_ffi_library(root: Path, build_dir: Path) -> Path | None:
    """Locate the built ``libcobol_serde_ffi`` shared library.

    Args:
        root: Repository root directory path.
        build_dir: Active CMake build directory path.

    Returns:
        Resolved ``Path`` to ``libcobol_serde_ffi`` if found, else ``None``.
    """
    exts = ("libcobol_serde_ffi.dylib", "libcobol_serde_ffi.so", "cobol_serde_ffi.dll")
    dirs = (
        build_dir / "src",
        build_dir,
        root / "build-cov" / "src",
        root / "build-cov",
        root / "build" / "src",
        root / "build",
    )
    for d in dirs:
        for name in exts:
            cand = d / name
            if cand.is_file():
                return cand.resolve()
    return None


def find_cobc_inc_dirs() -> list[str]:
    """Discover all GnuCOBOL C header include directories (``libcob.h``, ``gmp.h``, etc.).

    Returns:
        Ordered list of existing include directory strings from ``cobc --info`` and system paths.
    """
    found: list[str] = []
    try:
        out = subprocess.check_output(
            ["cobc", "--info"], text=True, stderr=subprocess.STDOUT
        )
    except (OSError, subprocess.SubprocessError):
        out = ""
    for cand in re.findall(r"-I\s*(\S+)", out):
        if Path(cand).is_dir() and cand not in found:
            found.append(cand)
    for d in ("/opt/homebrew/include", "/usr/local/include", "/usr/include"):
        if Path(d).is_dir() and d not in found:
            found.append(d)
    return found


def has_cobc_json_library() -> bool:
    """Detect whether ``cobc`` was built with a working JSON library for ``JSON GENERATE``.

    Returns:
        ``True`` if ``cobc --info`` reports an active JSON library, ``False`` otherwise.
    """
    try:
        out = subprocess.check_output(
            ["cobc", "--info"], text=True, stderr=subprocess.STDOUT
        )
    except (OSError, subprocess.SubprocessError):
        return False
    m = re.search(r"JSON library\s*:\s*(.+)", out)
    if not m:
        return False
    lib = m.group(1).strip().lower()
    return lib not in ("", "not found", "disabled", "none", "no")


def is_clang_compiler(cc: str) -> bool:
    """Determine whether ``cc`` identifies itself as Clang/LLVM.

    Args:
        cc: C compiler executable name or path.

    Returns:
        ``True`` if Clang/LLVM, ``False`` otherwise.
    """
    try:
        out = subprocess.check_output(
            [cc, "--version"], text=True, stderr=subprocess.STDOUT
        )
        return "clang" in out.lower()
    except (OSError, subprocess.SubprocessError):
        return False


def get_gcov_cmd(cc: str = "cc") -> list[str]:
    """Return the appropriate ``gcov`` invocation vector matching ``cc``.

    Args:
        cc: C compiler executable name or path.

    Returns:
        Command list for invoking ``gcov`` with branch and count flags.
    """
    if sys.platform == "darwin" and shutil.which("xcrun"):
        return ["xcrun", "llvm-cov", "gcov", "-b", "-c"]
    if is_clang_compiler(cc) and shutil.which("llvm-cov"):
        return ["llvm-cov", "gcov", "-b", "-c"]
    return ["gcov", "-b", "-c"]


def parse_cobol_gcov(gcov_file: Path, label: str) -> CobolCovReport:
    """Map GnuCOBOL C ``gcov`` line/branch counters back to COBOL units, lines, and branches.

    Args:
        gcov_file: Generated ``.c.gcov`` report path.
        label: Relative COBOL library source path label.

    Returns:
        Dictionary summarizing hit/total counts and any missed functions, lines, or branches.
    """
    lines = gcov_file.read_text(encoding="utf-8", errors="replace").splitlines()

    entries: dict[str, int] = {}
    stmt_lines: dict[tuple[int, str], int] = {}
    branches: dict[int, list[int]] = {}

    cur_entry: str | None = None
    cur_stmt_key: tuple[int, str] | None = None
    cur_cond_line: int | None = None
    cond_if_seen = False

    for raw in lines:
        bm = BRANCH_RE.match(raw)
        if bm:
            if cur_cond_line is not None and cond_if_seen:
                branches.setdefault(cur_cond_line, []).append(int(bm.group(1)))
        elif BRANCH_NEVER_RE.match(raw):
            if cur_cond_line is not None and cond_if_seen:
                branches.setdefault(cur_cond_line, []).append(0)
        else:
            gm = GCOV_LINE_RE.match(raw)
            if gm:
                count_str = gm.group(1).strip()
                code = gm.group(3)
                mm = MARKER_RE.search(code)
                if mm:
                    cob_line = int(mm.group(1))
                    stmt_kind = mm.group(2)
                    arg_tok = mm.group(3)
                    cur_cond_line = None
                    cond_if_seen = False

                    if stmt_kind == "Entry" and arg_tok:
                        cur_entry = arg_tok
                        entries.setdefault(cur_entry, 0)
                        cur_stmt_key = None
                    elif stmt_kind in IGNORED_STMTS:
                        cur_stmt_key = None
                    else:
                        cur_stmt_key = (cob_line, stmt_kind)
                        if stmt_kind in COND_STMTS:
                            cur_cond_line = cob_line
                            branches.setdefault(cob_line, [])
                else:
                    exec_cnt: int | None = None
                    if count_str.isdigit():
                        exec_cnt = int(count_str)
                    elif count_str.endswith("*") and count_str[:-1].isdigit():
                        exec_cnt = int(count_str[:-1])
                    elif count_str.startswith("#") and not LABEL_ONLY_RE.match(code):
                        exec_cnt = 0

                    if exec_cnt is not None:
                        if (
                            cur_entry is not None
                            and entries[cur_entry] == 0
                            and exec_cnt > 0
                        ):
                            entries[cur_entry] = exec_cnt

                        if cur_stmt_key is not None:
                            stmt_lines[cur_stmt_key] = max(
                                stmt_lines.get(cur_stmt_key, 0), exec_cnt
                            )

                        if (
                            cur_cond_line is not None
                            and not cond_if_seen
                            and "if (" in code
                        ):
                            cond_if_seen = True
                        elif (
                            cur_cond_line is not None
                            and cond_if_seen
                            and len(branches[cur_cond_line]) >= 2
                        ):
                            cond_if_seen = False

    fn_total = len(entries)
    fn_hit = sum(1 for v in entries.values() if v > 0)
    line_total = len(stmt_lines)
    line_hit = sum(1 for v in stmt_lines.values() if v > 0)

    br_total = 0
    br_hit = 0
    missed_br: list[tuple[int, int]] = []
    for cob_line, taken_list in sorted(branches.items()):
        outcomes = taken_list[-2:] if len(taken_list) >= 2 else taken_list
        br_total += len(outcomes)
        for idx, cnt in enumerate(outcomes):
            if cnt > 0:
                br_hit += 1
            else:
                missed_br.append((cob_line, idx))

    missed_fn = sorted(k for k, v in entries.items() if v == 0)
    missed_lines = sorted(k for k, v in stmt_lines.items() if v == 0)

    return {
        "label": label,
        "fn_hit": fn_hit,
        "fn_total": fn_total,
        "line_hit": line_hit,
        "line_total": line_total,
        "br_hit": br_hit,
        "br_total": br_total,
        "missed_fn": missed_fn,
        "missed_lines": missed_lines,
        "missed_br": missed_br,
    }


def measure_cobol_lib(
    root: Path,
    mode: str,
    lib_rel: str,
    test_rel: str,
    copybook_dir: str,
    ffi_lib: Path,
    cobc_inc: list[str],
) -> CobolCovReport:
    """Compile a COBOL wrapper library with ``--coverage``, run its E2E suite, and collect ``gcov`` metrics.

    Args:
        root: Repository root directory.
        mode: Source format mode (``"free"`` or ``"fixed"``).
        lib_rel: Relative path to ``cobol_serde_lib.cbl``.
        test_rel: Relative path to the E2E COBOL test suite.
        copybook_dir: Relative path to format-matching copybook directory.
        ffi_lib: Resolved ``libcobol_serde_ffi`` shared library path.
        cobc_inc: Optional ``libcob.h`` include directory.

    Returns:
        Parsed coverage metrics dictionary from :func:`parse_cobol_gcov`.
    """
    fmt_flag = "-free" if mode == "free" else "-fixed"
    lib_src = (root / lib_rel).resolve()
    test_src = (root / test_rel).resolve()
    cpy_inc = (root / copybook_dir).resolve()
    era_inc = (root / "copybooks" / "era").resolve()
    gen_inc = (root / "generated" / mode).resolve()

    with tempfile.TemporaryDirectory(prefix=f"csrd_cob_cov_{mode}_") as tmp:
        tmp_path = Path(tmp)
        gen_c = tmp_path / f"cobol_serde_lib_{mode}.c"
        gen_o = tmp_path / f"cobol_serde_lib_{mode}.o"
        runner = tmp_path / f"runner_{mode}"

        subprocess.run(
            [
                "cobc",
                "-C",
                "-static",
                fmt_flag,
                "-fsource-location",
                "-Wall",
                "-Wextra",
                "-Werror",
                "-I",
                str(cpy_inc),
                "-I",
                str(gen_inc),
                "-o",
                str(gen_c),
                str(lib_src),
            ],
            check=True,
            cwd=str(tmp_path),
        )

        cc = os.environ.get("CC", "cc")
        cc_cmd = [cc, "-c", "-w", "--coverage", "-O0", "-g", "-I", str(tmp_path)]
        for inc_d in cobc_inc:
            cc_cmd.extend(["-I", inc_d])
        cc_cmd.extend([str(gen_c), "-o", str(gen_o)])
        subprocess.run(cc_cmd, check=True, cwd=str(tmp_path))

        cobc_link = [
            "cobc",
            "-x",
            "-static",
            fmt_flag,
            "-Wall",
            "-Wextra",
            "-Werror",
            "-I",
            str(cpy_inc),
            "-I",
            str(era_inc),
            "-o",
            str(runner),
            str(test_src),
            str(gen_o),
        ]
        if sys.platform.startswith("linux"):
            cobc_link.extend(
                [
                    "-Q",
                    "-Wl,--no-as-needed",
                    "-Q",
                    str(ffi_lib),
                    "-Q",
                    "-Wl,--as-needed",
                    "-Q",
                    f"-Wl,-rpath,{ffi_lib.parent}",
                    "-Q",
                    "-Wl,--export-dynamic",
                    "-Q",
                    "--coverage",
                ]
            )
        else:
            cobc_link.extend(
                [
                    str(ffi_lib),
                    "-Q",
                    f"-Wl,-rpath,{ffi_lib.parent}",
                    "-Q",
                    "--coverage",
                ]
            )
        subprocess.run(cobc_link, check=True, cwd=str(tmp_path))

        subprocess.run([str(runner)], check=True, cwd=str(root))

        gcov_cmd = get_gcov_cmd(cc) + [str(gen_c)]
        subprocess.run(
            gcov_cmd,
            check=True,
            cwd=str(tmp_path),
            capture_output=True,
        )

        gcov_file = tmp_path / f"{gen_c.name}.gcov"
        if not gcov_file.is_file():
            raise RuntimeError(f"Expected gcov output not found: {gcov_file}")

        return parse_cobol_gcov(gcov_file, lib_rel)


def measure_era_suite(
    root: Path,
    era_key: str,
    src_rel: str,
    fmt_flag: str,
    std_flags: list[str],
    inc_dirs: list[str],
    extra_cob_src: str | None,
    pass_banner: str,
    ffi_lib: Path,
    cobc_inc: list[str],
) -> CobolCovReport:
    """Compile one Era conformance COBOL suite with ``--coverage``, run it, and collect ``gcov`` metrics.

    Args:
        root: Repository root directory.
        era_key: Short era identifier (e.g. ``"cobol85"``).
        src_rel: Relative path to the Era ``.cbl`` source file.
        fmt_flag: ``"-fixed"`` or ``"-free"``.
        std_flags: Dialect/warning flags passed to ``cobc``.
        inc_dirs: Relative Copybook include directories.
        extra_cob_src: Optional companion COBOL SDK source (for ``cobol2023``).
        pass_banner: Expected stdout pass substring.
        ffi_lib: Resolved ``libcobol_serde_ffi`` shared library path.
        cobc_inc: Optional ``libcob.h`` include directory.

    Returns:
        Parsed coverage metrics dictionary from :func:`parse_cobol_gcov`.
    """
    era_src = (root / src_rel).resolve()
    with tempfile.TemporaryDirectory(prefix=f"csrd_era_cov_{era_key}_") as tmp:
        tmp_path = Path(tmp)
        gen_c = tmp_path / f"era_{era_key}.c"
        gen_o = tmp_path / f"era_{era_key}.o"
        runner = tmp_path / f"run_{era_key}"

        cobc_c_cmd = ["cobc", "-C", "-x", "-static", fmt_flag, "-fsource-location"]
        cobc_c_cmd.extend(std_flags)
        for inc in inc_dirs:
            cobc_c_cmd.extend(["-I", str((root / inc).resolve())])
        cobc_c_cmd.extend(["-o", str(gen_c), str(era_src)])
        subprocess.run(cobc_c_cmd, check=True, cwd=str(tmp_path))

        cc = os.environ.get("CC", "cc")
        cc_cmd = [cc, "-c", "-w", "--coverage", "-O0", "-g", "-I", str(tmp_path)]
        for inc_d in cobc_inc:
            cc_cmd.extend(["-I", inc_d])
        cc_cmd.extend([str(gen_c), "-o", str(gen_o)])
        subprocess.run(cc_cmd, check=True, cwd=str(tmp_path))

        link_cmd = ["cobc", "-x", "-static", fmt_flag]
        for inc in inc_dirs:
            link_cmd.extend(["-I", str((root / inc).resolve())])
        if extra_cob_src:
            link_cmd.extend(["-I", str((root / "generated" / "free").resolve())])
        link_cmd.extend(["-o", str(runner), str(gen_o)])
        if extra_cob_src:
            link_cmd.append(str((root / extra_cob_src).resolve()))
        if sys.platform.startswith("linux"):
            link_cmd.extend(
                [
                    "-Q",
                    "-Wl,--no-as-needed",
                    "-Q",
                    str(ffi_lib),
                    "-Q",
                    "-Wl,--as-needed",
                    "-Q",
                    f"-Wl,-rpath,{ffi_lib.parent}",
                    "-Q",
                    "-Wl,--export-dynamic",
                    "-Q",
                    "--coverage",
                ]
            )
        else:
            link_cmd.extend(
                [
                    str(ffi_lib),
                    "-Q",
                    f"-Wl,-rpath,{ffi_lib.parent}",
                    "-Q",
                    "--coverage",
                ]
            )
        subprocess.run(link_cmd, check=True, cwd=str(tmp_path))

        proc = subprocess.run(
            [str(runner)],
            check=True,
            cwd=str(root),
            capture_output=True,
            text=True,
        )
        if pass_banner not in proc.stdout:
            raise RuntimeError(
                f"Era suite {src_rel} did not emit '{pass_banner}': {proc.stdout}"
            )

        gcov_cmd = get_gcov_cmd(cc) + [str(gen_c)]
        subprocess.run(
            gcov_cmd,
            check=True,
            cwd=str(tmp_path),
            capture_output=True,
        )
        gcov_file = tmp_path / f"{gen_c.name}.gcov"
        if not gcov_file.is_file():
            raise RuntimeError(f"Expected gcov output not found: {gcov_file}")
        return parse_cobol_gcov(gcov_file, src_rel)


def main() -> int:
    """CLI entry point for real execution-based COBOL coverage verification.

    Returns:
        ``0`` when 100.00% function, line, branch, and 10-era coverage pass, else ``1``.
    """
    parser = argparse.ArgumentParser(
        description="Verify 100% COBOL wrapper function, line, and branch coverage + 10-era matrix."
    )
    parser.add_argument("--root", default=".", help="Repository root directory")
    parser.add_argument(
        "--build-dir",
        default="build",
        help="CMake build directory containing libcobol_serde_ffi",
    )
    args = parser.parse_args()
    root = Path(args.root).resolve()

    ffi_lib = find_ffi_library(root, (root / args.build_dir).resolve())
    if not ffi_lib:
        print(
            "FAIL: libcobol_serde_ffi shared library not found; build the project first.",
            file=sys.stderr,
        )
        return 1

    cobc_inc = find_cobc_inc_dirs()
    era_dirs = [
        "cobol60",
        "cobol61",
        "cobol61x",
        "cobol65",
        "cobol68",
        "cobol74",
        "cobol85",
        "cobol2002",
        "cobol2014",
        "cobol2023",
    ]
    missing_eras = [
        e for e in era_dirs if not list((root / "cobol" / "era" / e).glob("*.cbl"))
    ]
    if missing_eras:
        for e in missing_eras:
            print(
                f"FAIL: missing COBOL standard era directory 'cobol/era/{e}'",
                file=sys.stderr,
            )
        return 1

    targets = [
        (
            "free",
            "cobol/free/cobol_serde_lib.cbl",
            "tests/cobol/test_e2e_free.cbl",
            "copybooks/free",
        ),
        (
            "fixed",
            "cobol/fixed/cobol_serde_lib.cbl",
            "tests/cobol/test_e2e_fixed.cbl",
            "copybooks/fixed",
        ),
    ]

    failed = False
    tot_fn_hit = tot_fn = tot_ln_hit = tot_ln = tot_br_hit = tot_br = 0
    for mode, lib_rel, test_rel, cpy_dir in targets:
        res = measure_cobol_lib(
            root, mode, lib_rel, test_rel, cpy_dir, ffi_lib, cobc_inc
        )
        fn_hit = res["fn_hit"]
        fn_tot = res["fn_total"]
        ln_hit = res["line_hit"]
        ln_tot = res["line_total"]
        br_hit = res["br_hit"]
        br_tot = res["br_total"]

        tot_fn_hit += fn_hit
        tot_fn += fn_tot
        tot_ln_hit += ln_hit
        tot_ln += ln_tot
        tot_br_hit += br_hit
        tot_br += br_tot

        print(
            f"[{mode}] {res['label']}: "
            f"functions {fn_hit}/{fn_tot}, "
            f"lines {ln_hit}/{ln_tot}, "
            f"branches {br_hit}/{br_tot}"
        )
        missed_fn = res["missed_fn"]
        missed_lines = res["missed_lines"]
        missed_br = res["missed_br"]
        if missed_fn or missed_lines or missed_br:
            failed = True
            for fn in missed_fn:
                print(
                    f"  FAIL: uncovered PROGRAM-ID '{fn}' in {res['label']}",
                    file=sys.stderr,
                )
            for ln, kind in missed_lines:
                print(
                    f"  FAIL: uncovered COBOL line {ln} ({kind}) in {res['label']}",
                    file=sys.stderr,
                )
            for ln, bidx in missed_br:
                print(
                    f"  FAIL: uncovered COBOL branch {bidx} at line {ln} in {res['label']}",
                    file=sys.stderr,
                )

    if failed or tot_fn == 0 or tot_ln == 0 or tot_br == 0:
        return 1

    era2023_flags = [
        f"-conf={root / 'config/dialects/cobol2023.conf'}",
        "-Wall",
        "-Wextra",
        "-Werror",
    ]
    if has_cobc_json_library():
        era2023_flags.append("-DCSRD-NATIVE-JSON-GEN")

    era_specs = [
        (
            "cobol60",
            "cobol/era/cobol60/csrd_era60.cbl",
            "-fixed",
            [f"-conf={root / 'config/dialects/cobol60.conf'}", "-Wall", "-Werror"],
            ["copybooks/era"],
            None,
            "PASS: COBOL-60",
        ),
        (
            "cobol61",
            "cobol/era/cobol61/csrd_era61.cbl",
            "-fixed",
            [f"-conf={root / 'config/dialects/cobol61.conf'}", "-Wall", "-Werror"],
            ["copybooks/era"],
            None,
            "PASS: COBOL-61",
        ),
        (
            "cobol61x",
            "cobol/era/cobol61x/csrd_era61x.cbl",
            "-fixed",
            [f"-conf={root / 'config/dialects/cobol61ext.conf'}", "-Wall", "-Werror"],
            ["copybooks/era"],
            None,
            "PASS: COBOL-61X",
        ),
        (
            "cobol65",
            "cobol/era/cobol65/csrd_era65.cbl",
            "-fixed",
            [f"-conf={root / 'config/dialects/cobol65.conf'}", "-Wall", "-Werror"],
            ["copybooks/era"],
            None,
            "PASS: COBOL-65",
        ),
        (
            "cobol68",
            "cobol/era/cobol68/csrd_era68.cbl",
            "-fixed",
            [f"-conf={root / 'config/dialects/cobol68.conf'}", "-Wall", "-Werror"],
            ["copybooks/era"],
            None,
            "PASS: COBOL-68",
        ),
        (
            "cobol74",
            "cobol/era/cobol74/csrd_era74.cbl",
            "-fixed",
            [f"-conf={root / 'config/dialects/cobol74.conf'}", "-Wall", "-Werror"],
            ["copybooks/era"],
            None,
            "PASS: COBOL-74",
        ),
        (
            "cobol85",
            "cobol/era/cobol85/csrd_era85.cbl",
            "-fixed",
            ["-std=cobol85", "-Wall", "-Wextra", "-Werror"],
            ["copybooks/era"],
            None,
            "PASS: COBOL-85",
        ),
        (
            "cobol2002",
            "cobol/era/cobol2002/csrd_era2002.cbl",
            "-fixed",
            ["-std=cobol2002", "-Wall", "-Wextra", "-Werror"],
            ["copybooks/era"],
            None,
            "PASS: COBOL-2002",
        ),
        (
            "cobol2014",
            "cobol/era/cobol2014/csrd_era2014.cbl",
            "-free",
            ["-std=cobol2014", "-Wall", "-Wextra", "-Werror"],
            ["copybooks/free", "copybooks/era"],
            "cobol/free/cobol_serde_lib.cbl",
            "PASS: COBOL-2014",
        ),
        (
            "cobol2023",
            "cobol/era/cobol2023/csrd_era2023.cbl",
            "-free",
            era2023_flags,
            ["copybooks/free", "copybooks/era"],
            "cobol/free/cobol_serde_lib.cbl",
            "PASS: COBOL-2023",
        ),
    ]

    era_fn_hit = era_fn = era_ln_hit = era_ln = era_br_hit = era_br = 0
    for ekey, esrc, efmt, estd, einc, eextra, ebanner in era_specs:
        eres = measure_era_suite(
            root, ekey, esrc, efmt, estd, einc, eextra, ebanner, ffi_lib, cobc_inc
        )
        efh = eres["fn_hit"]
        eft = eres["fn_total"]
        elh = eres["line_hit"]
        elt = eres["line_total"]
        ebh = eres["br_hit"]
        ebt = eres["br_total"]
        era_fn_hit += efh
        era_fn += eft
        era_ln_hit += elh
        era_ln += elt
        era_br_hit += ebh
        era_br += ebt
        print(
            f"[era:{ekey}] {eres['label']}: "
            f"functions {efh}/{eft}, lines {elh}/{elt}, branches {ebh}/{ebt}"
        )
        em_fn = eres["missed_fn"]
        em_ln = eres["missed_lines"]
        em_br = eres["missed_br"]
        if em_fn or em_ln or em_br:
            failed = True
            for fn in em_fn:
                print(
                    f"  FAIL: uncovered PROGRAM-ID '{fn}' in {eres['label']}",
                    file=sys.stderr,
                )
            for ln, kind in em_ln:
                print(
                    f"  FAIL: uncovered COBOL line {ln} ({kind}) in {eres['label']}",
                    file=sys.stderr,
                )
            for ln, bidx in em_br:
                print(
                    f"  FAIL: uncovered COBOL branch {bidx} at line {ln} in {eres['label']}",
                    file=sys.stderr,
                )

    if failed or era_fn == 0 or era_ln == 0 or era_br == 0:
        return 1

    bdir = (root / args.build_dir).resolve()
    if bdir.is_dir():
        (bdir / "era-coverage.txt").write_text(
            f"[ERA-COV] function: {era_fn_hit} / {era_fn}\n"
            f"[ERA-COV] line: {era_ln_hit} / {era_ln}\n"
            f"[ERA-COV] branch: {era_br_hit} / {era_br}\n",
            encoding="utf-8",
        )

    print(
        f"OK: 100.0% COBOL coverage — SDK functions {tot_fn_hit}/{tot_fn}, "
        f"lines {tot_ln_hit}/{tot_ln}, branches {tot_br_hit}/{tot_br}; "
        f"10-Era functions {era_fn_hit}/{era_fn}, lines {era_ln_hit}/{era_ln}, "
        f"branches {era_br_hit}/{era_br} (COBOL-60..COBOL-2023)."
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())

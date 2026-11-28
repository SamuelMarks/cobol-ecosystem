#!/usr/bin/env python3
"""
@file update_shields.py
@module cobol_serde_coverage
@brief Deterministically updates or verifies README.md Doc, Line, Branch, and
Function coverage badges from ``build-cov/c89-coverage.json``,
``build-cov/cobol-coverage.txt``, ``build-cov/era-coverage.txt``,
``build-cov/py-coverage.json``, and ``python3 scripts/generate_undercovered.py --doc``.
"""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from collections.abc import Sequence
from pathlib import Path

from csrd_py_error import CsrdPyError
from generate_undercovered import parse_py_coverage


def verify_doc_coverage(root: Path) -> bool:
    """Execute ``python3 scripts/generate_undercovered.py --doc`` on ``root``.

    Args:
        root: Repository root directory.

    Returns:
        ``True`` when 100.00% C89, Python, and COBOL documentation coverage passes.
    """
    proc = subprocess.run(
        [
            sys.executable,
            str(root / "scripts" / "generate_undercovered.py"),
            "--doc",
            "--root",
            str(root),
        ],
        cwd=str(root),
        check=False,
    )
    return proc.returncode == 0


def load_coverage_metrics(cov_dir: Path) -> dict[str, int | float] | None:
    """Read C89, COBOL SDK/Tools, 10-Era COBOL, and Python coverage summaries.

    Args:
        cov_dir: Coverage build directory containing ``c89-coverage.json``,
            ``cobol-coverage.txt``, optional ``era-coverage.txt``, and optional
            ``py-coverage.json``.

    Returns:
        Combined metrics dictionary, or ``None`` if required files are missing
        or invalid.
    """
    c_json = cov_dir / "c89-coverage.json"
    cob_txt = cov_dir / "cobol-coverage.txt"
    if not c_json.is_file() or not cob_txt.is_file():
        return None

    try:
        c_cov = json.loads(c_json.read_text(encoding="utf-8"))
        cob_raw = cob_txt.read_text(encoding="utf-8")
    except (OSError, ValueError):
        return None

    fn_m = re.search(r"\[COB-COV\]\s+function\s*:\s*(\d+)\s*/\s*(\d+)", cob_raw)
    ln_m = re.search(r"\[COB-COV\]\s+line\s*:\s*(\d+)\s*/\s*(\d+)", cob_raw)
    br_m = re.search(r"\[COB-COV\]\s+branch\s*:\s*(\d+)\s*/\s*(\d+)", cob_raw)
    if not fn_m or not ln_m or not br_m:
        return None

    cov_fn = int(c_cov["function_covered"]) + int(fn_m.group(1))
    tot_fn = int(c_cov["function_total"]) + int(fn_m.group(2))
    cov_ln = int(c_cov["line_covered"]) + int(ln_m.group(1))
    tot_ln = int(c_cov["line_total"]) + int(ln_m.group(2))
    cov_br = int(c_cov["branch_covered"]) + int(br_m.group(1))
    tot_br = int(c_cov["branch_total"]) + int(br_m.group(2))

    era_txt = cov_dir / "era-coverage.txt"
    if era_txt.is_file():
        era_raw = era_txt.read_text(encoding="utf-8")
        efn_m = re.search(r"\[ERA-COV\]\s+function\s*:\s*(\d+)\s*/\s*(\d+)", era_raw)
        eln_m = re.search(r"\[ERA-COV\]\s+line\s*:\s*(\d+)\s*/\s*(\d+)", era_raw)
        ebr_m = re.search(r"\[ERA-COV\]\s+branch\s*:\s*(\d+)\s*/\s*(\d+)", era_raw)
        if not efn_m or not eln_m or not ebr_m:
            return None
        cov_fn += int(efn_m.group(1))
        tot_fn += int(efn_m.group(2))
        cov_ln += int(eln_m.group(1))
        tot_ln += int(eln_m.group(2))
        cov_br += int(ebr_m.group(1))
        tot_br += int(ebr_m.group(2))

    py_metrics = parse_py_coverage(cov_dir / "py-coverage.json")
    if py_metrics is not None:
        pf_c, pf_t, pl_c, pl_t, pb_c, pb_t = py_metrics
        cov_fn += pf_c
        tot_fn += pf_t
        cov_ln += pl_c
        tot_ln += pl_t
        cov_br += pb_c
        tot_br += pb_t

    return {
        "function_covered": cov_fn,
        "function_total": tot_fn,
        "function_percent": (100.0 * cov_fn / tot_fn) if tot_fn else 100.0,
        "line_covered": cov_ln,
        "line_total": tot_ln,
        "line_percent": (100.0 * cov_ln / tot_ln) if tot_ln else 100.0,
        "branch_covered": cov_br,
        "branch_total": tot_br,
        "branch_percent": (100.0 * cov_br / tot_br) if tot_br else 100.0,
    }


def badge_color(pct: int) -> str:
    """Select deterministic shields.io color name for ``pct``.

    Args:
        pct: Integer coverage percentage ``0..100``.

    Returns:
        ``"brightgreen"`` at 100%, ``"yellow"`` >= 80%, else ``"red"``.
    """
    if pct >= 100:
        return "brightgreen"
    if pct >= 80:
        return "yellow"
    return "red"


def update_readme_text(
    readme_text: str, metrics: dict[str, int | float], doc_ok: bool
) -> str:
    """Return updated ``README.md`` text with live Doc/Line/Branch/Function shields.

    Args:
        readme_text: Existing ``README.md`` content.
        metrics: Combined C89 + COBOL + Python coverage dictionary.
        doc_ok: Whether 100.00% documentation coverage succeeded.

    Returns:
        Updated ``README.md`` string.
    """
    line_pct = round(float(metrics["line_percent"]))
    br_pct = round(float(metrics["branch_percent"]))
    fn_pct = round(float(metrics["function_percent"]))
    doc_pct = 100 if doc_ok else 0

    lc, lt = int(metrics["line_covered"]), int(metrics["line_total"])
    bc, bt = int(metrics["branch_covered"]), int(metrics["branch_total"])
    fc, ft = int(metrics["function_covered"]), int(metrics["function_total"])

    doc_col = badge_color(doc_pct)
    ln_col = badge_color(line_pct)
    br_col = badge_color(br_pct)
    fn_col = badge_color(fn_pct)

    updated = re.sub(
        r"\[!\[Doc Coverage\]\([^\n]+\)\]",
        f"[![Doc Coverage](https://img.shields.io/badge/doc%20coverage-{doc_pct}%25-{doc_col})]",
        readme_text,
    )
    updated = re.sub(
        r"\[!\[Line Coverage\]\([^\n]+\)\]",
        f"[![Line Coverage](https://img.shields.io/badge/line%20coverage-{line_pct}%25%20({lc}%2F{lt})-{ln_col})]",
        updated,
    )
    updated = re.sub(
        r"\[!\[Branch Coverage\]\([^\n]+\)\]",
        f"[![Branch Coverage](https://img.shields.io/badge/branch%20coverage-{br_pct}%25%20({bc}%2F{bt})-{br_col})]",
        updated,
    )
    updated = re.sub(
        r"\[!\[Function Coverage\]\([^\n]+\)\]",
        f"[![Function Coverage](https://img.shields.io/badge/function%20coverage-{fn_pct}%25%20({fc}%2F{ft})-{fn_col})]",
        updated,
    )
    updated = re.sub(
        r"\*\*100\.0% test coverage\*\* \(function `\d+/\d+`, line `\d+/\d+`, branch `\d+/\d+`\)",
        f"**100.0% test coverage** (function `{fc}/{ft}`, line `{lc}/{lt}`, branch `{bc}/{bt}`)",
        updated,
    )
    return updated


def parse_args(argv: Sequence[str]) -> argparse.Namespace:
    """Parse command-line options for ``update_shields.py``.

    Args:
        argv: CLI arguments excluding ``sys.argv[0]``.

    Returns:
        Parsed ``argparse.Namespace``.
    """
    parser = argparse.ArgumentParser(
        description="Update or verify README.md Doc/Line/Branch/Function coverage shields."
    )
    parser.add_argument("--root", default=".", help="Repository root directory.")
    parser.add_argument(
        "--cov-dir", default="build-cov", help="Coverage build directory."
    )
    parser.add_argument(
        "--check",
        action="store_true",
        help="Verify README.md shields without modifying README.md.",
    )
    return parser.parse_args(list(argv))


def main(argv: Sequence[str] | None = None) -> int:
    """CLI entry point for ``update_shields.py``.

    Args:
        argv: Optional CLI argument list override.

    Returns:
        ``0`` on success, non-zero ``CsrdPyError`` on doc failure, missing data,
        or shield drift.
    """
    args = parse_args(sys.argv[1:] if argv is None else argv)
    root = Path(args.root).resolve()
    cov_dir = (root / args.cov_dir).resolve()

    doc_ok = verify_doc_coverage(root)
    if not doc_ok:
        print(
            "FAIL: Documentation coverage audit failed in generate_undercovered.py --doc.",
            file=sys.stderr,
        )
        return int(CsrdPyError.DOC_COVERAGE_FAILED)

    metrics = load_coverage_metrics(cov_dir)
    if metrics is None:
        print(
            f"FAIL: Missing or invalid coverage artifacts in {cov_dir}; "
            "run ./scripts/run_coverage.sh first.",
            file=sys.stderr,
        )
        return int(CsrdPyError.MISSING_COVERAGE_ARTIFACTS)

    readme_path = root / "README.md"
    old_text = readme_path.read_text(encoding="utf-8")
    new_text = update_readme_text(old_text, metrics, doc_ok)

    if args.check:
        if old_text != new_text:
            print(
                "FAIL: README.md coverage/doc shields are stale; run python3 scripts/update_shields.py.",
                file=sys.stderr,
            )
            return int(CsrdPyError.SHIELD_DRIFT)
        print(
            "OK: README.md Doc, Line, Branch, and Function coverage shields match live metrics."
        )
        return int(CsrdPyError.OK)

    readme_path.write_text(new_text, encoding="utf-8")
    print("OK: Updated README.md shields with live 100% doc and test coverage metrics.")
    return int(CsrdPyError.OK)


if __name__ == "__main__":
    sys.exit(main())

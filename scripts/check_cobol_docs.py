#!/usr/bin/env python3
"""
@file check_cobol_docs.py
@module cobol_serde_docs
@brief Cross-checks 100.00% COBOL documentation coverage across all Free,
Fixed-80, Generated, Tool, Test, Example, and 10-Era (.cbl/.cpy) files across
file (@file/@brief), module (@module), class (@class/@record/@typedef),
field (@field), function (@subprogram/@method/@function/@section/@paragraph +
@return/@errors), and arg (ordered @param matching PROCEDURE DIVISION USING).
"""

from __future__ import annotations

import argparse
import re
import sys
from collections.abc import Sequence
from pathlib import Path
from typing import TypedDict

PARAM_SKIP = {
    "BY",
    "REFERENCE",
    "VALUE",
    "CONTENT",
    "OPTIONAL",
    "SIZE",
    "IS",
}


class CobolDocState(TypedDict):
    """Mutable per-file COBOL documentation tag tracking state."""

    has_file: bool
    has_brief: bool
    has_mod: bool
    pend_mod: bool
    pend_class: bool
    pend_typedef: bool
    pend_record: bool
    pend_field: bool
    pend_subprog: bool
    pend_method: bool
    pend_func: bool
    pend_section: bool
    pend_para: bool
    pend_return: bool
    pend_errors: bool
    pend_params: list[str]


def is_free_cobol(path: Path, lines: Sequence[str]) -> bool:
    """Detect whether ``path`` uses Free-format COBOL vs Fixed-80.

    Args:
        path: Target COBOL ``.cbl`` or ``.cpy`` file path.
        lines: Raw file lines.

    Returns:
        ``True`` if Free-format, ``False`` if Fixed-80 / Dual.
    """
    posix = path.as_posix()
    if any(
        seg in posix
        for seg in (
            "/free/",
            "/cobol2014/",
            "/cobol2023/",
            "tools/",
            "tests/cobol/TTOOLS.cbl",
        )
    ):
        return not posix.endswith("generated/free/cobol_serde.cpy")
    for raw in lines:
        s = raw.strip()
        if not s:
            continue
        if s.upper().startswith(">>SOURCE FORMAT IS FREE") or raw.startswith("*>"):
            return True
        break
    return False


def strip_inline_comment(code: str) -> str:
    """Strip inline ``*>`` comments outside quoted string literals.

    Args:
        code: Source code slice.

    Returns:
        Code text prior to any unquoted ``*>`` token.
    """
    quote = ""
    for i, ch in enumerate(code):
        if quote:
            if ch == quote:
                quote = ""
        elif ch in ('"', "'"):
            quote = ch
        elif ch == "*" and i + 1 < len(code) and code[i + 1] == ">":
            return code[:i]
    return code


def parse_doc_tags(text: str, state: CobolDocState, header_only: bool) -> None:
    """Extract ``@`` documentation tags from a comment or REMARKS line.

    Args:
        text: Comment body string.
        state: Mutable per-file tag state dictionary.
        header_only: ``True`` when scanning Era-I ``REMARKS.`` metadata.
    """
    s = text.strip()
    if not header_only and s.startswith("|"):
        return
    tokens = s.replace(",", " ").split()
    i = 0
    while i < len(tokens):
        tok = tokens[i].rstrip('".')
        low = tok.lower()
        if low == "@file":
            state["has_file"] = True
        elif low == "@brief":
            state["has_brief"] = True
        elif low == "@module":
            state["has_mod"] = True
            if not header_only:
                state["pend_mod"] = True
        elif low == "@class":
            if not header_only:
                state["pend_class"] = True
        elif low == "@typedef":
            if not header_only:
                state["pend_typedef"] = True
        elif low == "@record":
            if not header_only:
                state["pend_record"] = True
        elif low == "@field":
            if not header_only:
                state["pend_field"] = True
        elif low == "@subprogram":
            state["pend_subprog"] = True
        elif low == "@method":
            if not header_only:
                state["pend_method"] = True
        elif low == "@function":
            if not header_only:
                state["pend_func"] = True
        elif low == "@section":
            if not header_only:
                state["pend_section"] = True
        elif low == "@paragraph":
            if not header_only:
                state["pend_para"] = True
        elif low == "@return":
            state["pend_return"] = True
        elif low == "@errors":
            state["pend_errors"] = True
        elif low.startswith("@param"):
            i += 1
            if i < len(tokens) and tokens[i].startswith("["):
                i += 1
            if i < len(tokens):
                pname = tokens[i].rstrip(".")
                state["pend_params"].append(pname)
        i += 1


def extract_using_params(proc_hdr: str) -> list[str]:
    """Extract formal parameter names from a ``PROCEDURE DIVISION`` header.

    Args:
        proc_hdr: Complete ``PROCEDURE DIVISION ... .`` header text.

    Returns:
        Ordered list of parameter identifiers.
    """
    cleaned = proc_hdr.replace(".", " ").replace(",", " ")
    toks = cleaned.split()
    in_using = False
    out: list[str] = []
    for t in toks:
        up = t.upper()
        if up == "USING":
            in_using = True
            continue
        if up == "RETURNING":
            break
        if in_using:
            if up in PARAM_SKIP or up.isdigit():
                continue
            out.append(t)
    return out


def check_cobol_file(path: Path) -> list[str]:
    """Audit 100.00% COBOL doc coverage for a single ``.cpy`` or ``.cbl`` file.

    Args:
        path: File path to inspect.

    Returns:
        List of human-readable error strings (empty when 100% compliant).
    """
    raw_lines = path.read_text(encoding="utf-8").splitlines()
    free = is_free_cobol(path, raw_lines)
    errors: list[str] = []

    st: CobolDocState = {
        "has_file": False,
        "has_brief": False,
        "has_mod": False,
        "pend_mod": False,
        "pend_class": False,
        "pend_typedef": False,
        "pend_record": False,
        "pend_field": False,
        "pend_subprog": False,
        "pend_method": False,
        "pend_func": False,
        "pend_section": False,
        "pend_para": False,
        "pend_return": False,
        "pend_errors": False,
        "pend_params": [],
    }

    if not free:
        in_rem = False
        for raw in raw_lines:
            if len(raw) > 6 and raw[6] not in ("*", "/"):
                c = raw[6:72].strip()
                up = c.upper()
                if up.startswith("REMARKS"):
                    in_rem = True
                elif up.startswith(("ENVIRONMENT", "DATA", "PROCEDURE")):
                    in_rem = False
                elif in_rem:
                    parse_doc_tags(c, st, header_only=True)

    div = 0
    seen_unit = False
    cur_unit_doc = bool(st["pend_subprog"])
    in_proc_hdr = False
    proc_hdr = ""

    for lineno, raw in enumerate(raw_lines, start=1):
        is_cont = False
        if free:
            lstripped = raw.lstrip()
            if lstripped.startswith("*>"):
                parse_doc_tags(lstripped[2:], st, header_only=False)
                continue
            code = strip_inline_comment(raw)
        else:
            if len(raw) <= 6:
                continue
            ind = raw[6]
            if ind in ("*", "/"):
                body = raw[7:].removeprefix(">")
                parse_doc_tags(body, st, header_only=False)
                continue
            is_cont = ind == "-"
            code = strip_inline_comment(raw[6:72])

        stripped = code.strip()
        if not stripped or stripped.startswith(">>"):
            continue

        if in_proc_hdr:
            proc_hdr += " " + stripped
            if "." in stripped:
                in_proc_hdr = False
                div = 4
                errors.extend(verify_proc_doc(path, lineno, proc_hdr, cur_unit_doc, st))
                cur_unit_doc = False
        else:
            toks = stripped.replace(",", " ").split()
            t1_raw = toks[0]
            t2_raw = toks[1] if len(toks) > 1 else ""
            d1 = t1_raw.endswith(".")
            t1 = t1_raw.rstrip(".").upper()
            t2 = t2_raw.rstrip(".").upper()

            if t1 == "IDENTIFICATION":
                div = 1
            elif t1 == "ENVIRONMENT":
                div = 2
            elif t1 == "DATA":
                div = 3
            elif t1 == "PROCEDURE" and t2 == "DIVISION":
                proc_hdr = stripped
                if "." in stripped:
                    div = 4
                    errors.extend(
                        verify_proc_doc(path, lineno, proc_hdr, cur_unit_doc, st)
                    )
                    cur_unit_doc = False
                else:
                    in_proc_hdr = True
            elif t1 == "END" and t2 in ("PROGRAM", "METHOD", "FUNCTION", "CLASS"):
                div = 0
            elif div == 1:
                if t1 in ("CLASS-ID", "PROGRAM-ID", "FUNCTION-ID"):
                    if not (st["pend_mod"] or st["has_mod"]):
                        errors.append(f"{path}:{lineno}: missing @module on {t2_raw}")
                    st["pend_mod"] = False
                    seen_unit = True
                if t1 == "CLASS-ID":
                    if not st["pend_class"]:
                        errors.append(f"{path}:{lineno}: missing @class on {t2_raw}")
                    st["pend_class"] = False
                elif t1 == "PROGRAM-ID":
                    cur_unit_doc = bool(st["pend_subprog"])
                    st["pend_subprog"] = False
                elif t1 == "FUNCTION-ID":
                    cur_unit_doc = bool(st["pend_func"])
                    st["pend_func"] = False
                elif t1 == "METHOD-ID":
                    cur_unit_doc = bool(st["pend_method"])
                    st["pend_method"] = False
            elif div in (0, 3) and not is_cont and t1.isdigit():
                lvl = int(t1)
                if ((1 <= lvl <= 49) or lvl in (66, 77, 88)) and t2:
                    stmt_upper = stripped.upper()
                    look = lineno
                    while "." not in stmt_upper and look < len(raw_lines):
                        nxt = raw_lines[look]
                        nxt_c = nxt if free else (nxt[6:72] if len(nxt) > 6 else "")
                        stmt_upper += " " + nxt_c.upper()
                        look += 1
                    is_td = bool(re.search(r"\bTYPEDEF\b", stmt_upper))
                    if is_td:
                        if not st["pend_typedef"]:
                            errors.append(f"{path}:{lineno}: missing @typedef on {t2}")
                        st["pend_typedef"] = False
                    elif lvl in (1, 77):
                        if not st["pend_record"]:
                            errors.append(f"{path}:{lineno}: missing @record on {t2}")
                        st["pend_record"] = False
                    else:
                        if not st["pend_field"]:
                            errors.append(f"{path}:{lineno}: missing @field on {t2}")
                        st["pend_field"] = False
            elif div == 4 and not is_cont:
                area_a = (
                    bool(code and code[0].isalpha())
                    if free
                    else bool(len(code) > 1 and code[1:5].strip())
                )
                if area_a and t1 != "DECLARATIVES":
                    if t2 == "SECTION":
                        if not st["pend_section"]:
                            errors.append(f"{path}:{lineno}: missing @section on {t1}")
                        st["pend_section"] = False
                    elif d1:
                        if not st["pend_para"]:
                            errors.append(
                                f"{path}:{lineno}: missing @paragraph on {t1}"
                            )
                        st["pend_para"] = False

    if not (st["has_file"] and st["has_brief"]):
        errors.append(f"{path}:1: missing @file or @brief")
    if not seen_unit and not st["has_mod"]:
        errors.append(f"{path}:1: missing @module on copybook")
    return errors


def verify_proc_doc(
    path: Path,
    lineno: int,
    proc_hdr: str,
    cur_unit_doc: bool,
    st: CobolDocState,
) -> list[str]:
    """Verify callable unit tags and ordered ``@param`` tags against ``USING``.

    Args:
        path: File path.
        lineno: 1-based line number of ``PROCEDURE DIVISION``.
        proc_hdr: Full ``PROCEDURE DIVISION`` header text.
        cur_unit_doc: Whether ``@subprogram``/``@function``/``@method`` preceded ID.
        st: Mutable tag state dictionary.

    Returns:
        List of violation messages.
    """
    errs: list[str] = []
    has_unit = bool(
        cur_unit_doc or st["pend_subprog"] or st["pend_method"] or st["pend_func"]
    )
    if not (has_unit and st["pend_return"] and st["pend_errors"]):
        errs.append(
            f"{path}:{lineno}: incomplete callable doc "
            "(@subprogram/@method/@function + @return + @errors)"
        )
    uparams = extract_using_params(proc_hdr)
    dparams = list(st["pend_params"])
    for idx, up in enumerate(uparams):
        if idx >= len(dparams) or dparams[idx].upper() != up.upper():
            got = dparams[idx] if idx < len(dparams) else "<missing>"
            errs.append(
                f"{path}:{lineno}: @param[{idx}] mismatch: expected '{up}', got '{got}'"
            )
    if len(dparams) > len(uparams):
        errs.append(f"{path}:{lineno}: extra @param without USING parameter")
    st["pend_subprog"] = False
    st["pend_method"] = False
    st["pend_func"] = False
    st["pend_return"] = False
    st["pend_errors"] = False
    st["pend_params"] = []
    return errs


def main() -> int:
    """CLI entry point for COBOL documentation coverage cross-checking.

    Returns:
        ``0`` on 100.00% COBOL doc coverage, ``1`` on any violation.
    """
    parser = argparse.ArgumentParser(
        description="Enforce 100.00% COBOL documentation coverage."
    )
    parser.add_argument("paths", nargs="+", help="COBOL files or directories to audit")
    args = parser.parse_args()

    files: list[Path] = []
    for raw in args.paths:
        p = Path(raw)
        if p.is_file():
            files.append(p)
        elif p.is_dir():
            for ext in ("*.cpy", "*.cbl"):
                files.extend(sorted(p.rglob(ext)))

    unique_files = sorted(set(files))
    all_errors: list[str] = []
    for f in unique_files:
        all_errors.extend(check_cobol_file(f))

    if all_errors:
        for e in all_errors:
            print(e, file=sys.stderr)
        print(
            f"FAIL: {len(all_errors)} COBOL documentation coverage gaps found.",
            file=sys.stderr,
        )
        return 1

    print(f"OK: {len(unique_files)} COBOL files achieved 100.00% doc coverage.")
    return 0


if __name__ == "__main__":
    sys.exit(main())

#!/usr/bin/env python3
"""
@file check_c_docs.py
@module cobol_serde_docs
@brief Enforces 100.00% C89 documentation coverage across file, module, class
(structs, unions, enums, typedefs, struct fields, enum constants), function
(@brief + @return), and arg (ordered @param matching formal parameters) using
Doxygen (WARN_AS_ERROR=YES) and Doxygen XML inspection.
"""

from __future__ import annotations

import glob
import os
import re
import subprocess
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent


def has_text(elem: ET.Element | None) -> bool:
    """Return True if an XML element has non-whitespace text content.

    Args:
        elem: Doxygen XML element or ``None``.

    Returns:
        ``True`` if ``elem`` contains non-whitespace text, else ``False``.
    """
    if elem is None:
        return False
    return bool("".join(elem.itertext()).strip())


def discover_c_files(root: Path) -> list[Path]:
    """Discover all auditable C89 headers and sources under include/, src/, and tests/c/.

    Args:
        root: Repository root directory.

    Returns:
        Sorted list of repository-relative C89 ``.h`` and ``.c`` paths.
    """
    rels: list[Path] = []
    for sub in ("include", "src", "tests/c"):
        base = root / sub
        if not base.is_dir():
            continue
        for ext in ("*.h", "*.c"):
            for p in base.rglob(ext):
                rels.append(p.relative_to(root))
    return sorted(set(rels))


def main() -> int:
    """Run Doxygen and verify 100.00% C89 doc coverage across all 5 granularities.

    Returns:
        ``0`` on 100.00% doc coverage, ``1`` on any missing documentation.
    """
    os.chdir(REPO_ROOT)
    (REPO_ROOT / "build" / "doxygen").mkdir(parents=True, exist_ok=True)
    proc = subprocess.run(
        ["doxygen", "Doxyfile.in"],
        cwd=str(REPO_ROOT),
        capture_output=True,
        text=True,
        check=False,
    )
    if proc.returncode != 0:
        sys.stderr.write("[C-DOC] Doxygen failed with warnings/errors:\n")
        sys.stderr.write(proc.stdout + proc.stderr)
        return 1

    totals = {"file": 0, "module": 0, "class": 0, "function": 0, "arg": 0}
    covered = {"file": 0, "module": 0, "class": 0, "function": 0, "arg": 0}
    errors: list[str] = []

    target_files = discover_c_files(REPO_ROOT)
    for rel in target_files:
        src = (REPO_ROOT / rel).read_text(encoding="utf-8")
        totals["file"] += 1
        if "@file" in src and "@brief" in src:
            covered["file"] += 1
        else:
            errors.append(f"{rel.as_posix()}: missing @file or @brief")

        totals["module"] += 1
        if re.search(r"@(defgroup|ingroup|module)\b", src):
            covered["module"] += 1
        else:
            errors.append(f"{rel.as_posix()}: missing @defgroup/@ingroup/@module")

    xml_dir = REPO_ROOT / "build" / "doxygen" / "xml"
    seen_compounds: set[str] = set()
    seen_members: set[str] = set()

    for xml_path in sorted(glob.glob(str(xml_dir / "*.xml"))):
        base = os.path.basename(xml_path)
        if base in ("index.xml", "combine.xslt"):
            continue
        tree = ET.parse(xml_path)
        root = tree.getroot()
        for cdef in root.findall("compounddef"):
            cid = cdef.get("id", "")
            kind = cdef.get("kind", "")
            cname = cdef.findtext("compoundname", "")

            if kind in ("struct", "union"):
                if cid in seen_compounds:
                    continue
                seen_compounds.add(cid)
                totals["class"] += 1
                if has_text(cdef.find("briefdescription")) or has_text(
                    cdef.find("detaileddescription")
                ):
                    covered["class"] += 1
                else:
                    errors.append(f"Undocumented {kind}: {cname}")
                for mdef in cdef.findall(".//memberdef[@kind='variable']"):
                    mname = mdef.findtext("name", "")
                    totals["class"] += 1
                    if has_text(mdef.find("briefdescription")) or has_text(
                        mdef.find("detaileddescription")
                    ):
                        covered["class"] += 1
                    else:
                        errors.append(f"Undocumented field {cname}::{mname}")

            if kind in ("file", "group"):
                for mdef in cdef.findall(".//memberdef"):
                    mid = mdef.get("id", "")
                    if mid and mid in seen_members:
                        continue
                    if mid:
                        seen_members.add(mid)
                    mkind = mdef.get("kind", "")
                    mname = mdef.findtext("name", "")
                    if mkind in ("enum", "typedef"):
                        totals["class"] += 1
                        if has_text(mdef.find("briefdescription")) or has_text(
                            mdef.find("detaileddescription")
                        ):
                            covered["class"] += 1
                        else:
                            errors.append(f"Undocumented {mkind}: {mname}")
                        if mkind == "enum":
                            for ev in mdef.findall("enumvalue"):
                                ev_name = ev.findtext("name", "")
                                totals["class"] += 1
                                if has_text(ev.find("briefdescription")) or has_text(
                                    ev.find("detaileddescription")
                                ):
                                    covered["class"] += 1
                                else:
                                    errors.append(
                                        f"Undocumented enum constant {mname}::{ev_name}"
                                    )
                    elif mkind == "function":
                        totals["function"] += 1
                        has_brief = has_text(mdef.find("briefdescription")) or has_text(
                            mdef.find("detaileddescription")
                        )
                        type_el = mdef.find("type")
                        ret_type = (
                            "".join(type_el.itertext()).strip()
                            if type_el is not None
                            else ""
                        )
                        has_ret = (ret_type == "void") or (
                            mdef.find(".//simplesect[@kind='return']") is not None
                        )
                        if has_brief and has_ret:
                            covered["function"] += 1
                        else:
                            errors.append(
                                f"Incomplete function doc (@brief/@return): {mname}"
                            )

                        param_doc_order: list[str] = []
                        for pi in mdef.findall(".//parameteritem"):
                            for pn in pi.findall(".//parametername"):
                                if pn.text:
                                    param_doc_order.append(pn.text.strip())

                        formal_params: list[str] = []
                        for p in mdef.findall("param"):
                            ptype_el = p.find("type")
                            ptype = (
                                "".join(ptype_el.itertext()).strip()
                                if ptype_el is not None
                                else ""
                            )
                            decl = p.findtext("declname", "").strip()
                            if ptype == "void" and not decl:
                                continue
                            formal_params.append(decl)

                        for idx, decl in enumerate(formal_params):
                            totals["arg"] += 1
                            if (
                                decl
                                and idx < len(param_doc_order)
                                and param_doc_order[idx] == decl
                            ):
                                covered["arg"] += 1
                            else:
                                got = (
                                    param_doc_order[idx]
                                    if idx < len(param_doc_order)
                                    else "<missing>"
                                )
                                errors.append(
                                    f"Parameter doc mismatch in {mname}[{idx}]: "
                                    f"expected '{decl}', got '{got}'"
                                )

    for key in ("file", "module", "class", "function", "arg"):
        tot = totals[key]
        cov = covered[key]
        pct = 100.0 if tot == 0 else (100.0 * cov / tot)
        print(f"[C-DOC] {key:8s}: {cov:4d}/{tot:4d} ({pct:6.2f}%)")
        if cov != tot or tot == 0:
            errors.append(f"C89 {key} doc coverage < 100.00%")

    if errors:
        for err in errors:
            sys.stderr.write(f"[C-DOC] ERROR: {err}\n")
        return 1

    print("[C-DOC] PASS: 100.00% C89 doc coverage across all 5 granularities.")
    return 0


if __name__ == "__main__":
    sys.exit(main())

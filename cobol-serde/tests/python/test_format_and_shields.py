"""
@file test_format_and_shields.py
@module cobol_serde_py_tests
@brief Exhaustive branch-coverage unit test suite for ``csrd_py_error.py``,
``format_code.py``, ``update_shields.py``, ``generate_undercovered.py``, and
``check_py_docs.py``.
"""

from __future__ import annotations

import ast
import json
import pathlib
import runpy
import subprocess
import sys
from pathlib import Path
from typing import Any

import pytest

REPO_ROOT = Path(__file__).resolve().parent.parent.parent
SCRIPTS_DIR = REPO_ROOT / "scripts"
if str(SCRIPTS_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPTS_DIR))

import check_py_docs
import csrd_py_error
import format_code
import generate_undercovered
import update_shields


def _make_completed(
    returncode: int = 0, stdout: bytes | str = b"", stderr: bytes | str = b""
) -> subprocess.CompletedProcess[object]:
    """Build a synthetic ``subprocess.CompletedProcess`` for monkeypatched runs.

    Args:
        returncode: Exit code to report.
        stdout: Captured standard output payload.
        stderr: Captured standard error payload.

    Returns:
        Constructed ``CompletedProcess`` object.
    """
    return subprocess.CompletedProcess(
        args=["cmd"], returncode=returncode, stdout=stdout, stderr=stderr
    )


def test_csrd_py_error_variants() -> None:
    """Verify all unified ``CsrdPyError`` enum variants and integer codes."""
    assert int(csrd_py_error.CsrdPyError.OK) == 0
    assert int(csrd_py_error.CsrdPyError.SHIELD_DRIFT) == 10
    assert len(list(csrd_py_error.CsrdPyError)) == 11


def test_format_code_helpers_and_discovery(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise path filtering, discovery modes, newline/EOF normalization, and COBOL width helpers.

    Args:
        tmp_path: Temporary pytest directory fixture.
        monkeypatch: Pytest monkeypatch fixture.
    """
    assert format_code.default_repo_root() == REPO_ROOT
    assert (
        format_code.FormatDiagnostic(
            csrd_py_error.CsrdPyError.IO_FAILURE, "a.c", 0, "err"
        ).render()
        == "[IO_FAILURE] a.c: err"
    )
    assert (
        format_code.FormatDiagnostic(
            csrd_py_error.CsrdPyError.IO_FAILURE, "a.c", 5, "err"
        ).render()
        == "[IO_FAILURE] a.c:5: err"
    )

    assert format_code.is_ignored_rel_path(Path())
    assert format_code.is_ignored_rel_path(Path("build-cov/x.c"))
    assert format_code.is_ignored_rel_path(Path("docs/html/index.html"))
    assert format_code.is_ignored_rel_path(Path("foo/bin/a.txt"))
    assert not format_code.is_ignored_rel_path(Path("docs/API.md"))

    assert format_code.is_preserved_generated_path(Path("generated/free/a.cbl"))
    assert format_code.is_preserved_generated_path(Path("ffi/cobol_serde_ffi.json"))
    assert not format_code.is_preserved_generated_path(Path("src/x.c"))

    assert format_code.is_makefile_path(Path("Makefile"))
    assert format_code.is_makefile_path(Path("rules.mk"))
    assert not format_code.is_makefile_path(Path("README.md"))

    # Build a synthetic workspace tree for explicit, git, and fallback discovery
    (tmp_path / "a.txt").write_text("hi\n", encoding="utf-8")
    (tmp_path / "b.o").write_bytes(b"\x00")
    sub = tmp_path / "sub"
    sub.mkdir()
    (sub / "nested.c").write_text("int x;\n", encoding="utf-8")
    (sub / "nested.o").write_bytes(b"\x00")
    (sub / "inner").mkdir()
    (tmp_path / "build-x").mkdir()
    (tmp_path / "build-x" / "skip.c").write_text("x\n", encoding="utf-8")
    outside = tmp_path.parent / f"outside_{tmp_path.name}.txt"
    outside.write_text("out\n", encoding="utf-8")

    explicit = format_code.discover_files(
        tmp_path,
        [str(tmp_path / "a.txt"), "b.o", "sub", "missing.txt", str(outside)],
    )
    assert explicit == [Path("a.txt"), Path("sub/nested.c")]
    outside.unlink()

    # Git discovery with NUL chunks (empty, ignored, binary, missing, valid)
    git_stdout = b"\x00build-x/skip.c\x00b.o\x00missing.c\x00a.txt\x00"
    monkeypatch.setattr(
        subprocess, "run", lambda *a, **kw: _make_completed(0, stdout=git_stdout)
    )
    assert format_code.discover_files(tmp_path, [], use_git=True) == [Path("a.txt")]

    # Git returns empty valid list -> falls back to rglob
    monkeypatch.setattr(
        subprocess,
        "run",
        lambda *a, **kw: _make_completed(0, stdout=b"\x00missing.c\x00"),
    )
    assert Path("a.txt") in format_code.discover_files(tmp_path, [], use_git=True)

    # Git non-zero exit -> fallback
    monkeypatch.setattr(
        subprocess, "run", lambda *a, **kw: _make_completed(1, stdout=b"")
    )
    assert Path("a.txt") in format_code.discover_files(tmp_path, [], use_git=True)

    # Git OSError -> fallback
    def _raise_os(*_a: object, **_kw: object) -> object:
        """Raise OSError to test git fallback path.

        Args:
            _a: Ignored positional arguments.
            _kw: Ignored keyword arguments.

        Returns:
            Never returns; always raises ``OSError``.
        """
        raise OSError("no git")

    monkeypatch.setattr(subprocess, "run", _raise_os)
    assert Path("a.txt") in format_code.discover_files(tmp_path, [], use_git=True)
    assert Path("a.txt") in format_code.discover_files(tmp_path, [], use_git=False)

    # Newlines, EOF, COBOL detection, and width limits
    assert format_code.normalize_newlines("a\r\nb\rc") == "a\nb\nc"
    assert format_code.finalize_eof(["", ""]) == ""
    assert format_code.finalize_eof(["a", ""]) == "a\n"

    assert not format_code.is_free_format_cobol(
        Path("generated/free/cobol_serde.cpy"), ""
    )
    assert format_code.is_free_format_cobol(Path("cobol/free/x.cbl"), "")
    assert format_code.is_free_format_cobol(
        Path("x.cbl"), "\n\n>>SOURCE FORMAT IS FREE\n"
    )
    assert format_code.is_free_format_cobol(Path("x.cbl"), "*> doc\n")
    assert not format_code.is_free_format_cobol(
        Path("x.cbl"), "       IDENTIFICATION DIVISION.\n"
    )
    assert not format_code.is_free_format_cobol(Path("x.cbl"), "\n   \n")

    assert format_code.cobol_column_limit(Path("x.cbl"), False) == 72
    assert format_code.cobol_column_limit(Path("generated/free/x.cbl"), True) == 255
    assert format_code.cobol_column_limit(Path("cobol/free/x.cbl"), True) == 120


def test_format_code_formatters_and_runner(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise all language formatters, error paths, ``--fix``, ``--check``, and ``__main__``.

    Args:
        tmp_path: Temporary pytest directory fixture.
        monkeypatch: Pytest monkeypatch fixture.
    """
    # COBOL formatting + column overflow + generated preservation
    _, diags = format_code.format_cobol_text(
        Path("cobol/fixed/a.cbl"), "       " + "A" * 66 + "\n"
    )
    assert diags and diags[0].code == csrd_py_error.CsrdPyError.COBOL_COLUMN_OVERFLOW
    raw_gen = b"       IDENTIFICATION DIVISION.   \n"
    out_b, gen_diags = format_code.compute_formatted_bytes(
        tmp_path, Path("generated/fixed/a.cbl"), raw_gen, None
    )
    assert out_b == raw_gen and gen_diags == []

    # Invalid UTF-8
    out_b, u_diags = format_code.compute_formatted_bytes(
        tmp_path, Path("bad.txt"), b"\xff\xfe", None
    )
    assert out_b is None and u_diags[0].code == csrd_py_error.CsrdPyError.INVALID_UTF8

    # Generated JSON valid & invalid & generated C preserved
    out_b, d1 = format_code.compute_formatted_bytes(
        tmp_path, Path("ffi/cobol_serde_ffi.json"), b"{}", None
    )
    assert out_b == b"{}" and d1 == []
    out_b, d2 = format_code.compute_formatted_bytes(
        tmp_path, Path("ffi/cobol_serde_ffi.json"), b"{bad", None
    )
    assert out_b is None and d2[0].code == csrd_py_error.CsrdPyError.INVALID_JSON
    out_b, d3 = format_code.compute_formatted_bytes(
        tmp_path, Path("src/generated/a.c"), b"int x;", None
    )
    assert out_b == b"int x;" and d3 == []

    # C formatting with clang-format disabled, succeeding, and failing
    c_txt, c_d = format_code.format_c_text(tmp_path, Path("a.c"), "int x;\n", None)
    assert c_txt == "int x;\n" and c_d == []
    monkeypatch.setattr(
        subprocess, "run", lambda *a, **kw: _make_completed(0, stdout="int x;\n")
    )
    c_out, c_d = format_code.compute_formatted_bytes(
        tmp_path, Path("a.c"), b"int x;\n", "clang-format"
    )
    assert c_out == b"int x;\n" and c_d == []
    monkeypatch.setattr(
        subprocess, "run", lambda *a, **kw: _make_completed(1, stderr="boom")
    )
    c_out, c_d = format_code.compute_formatted_bytes(
        tmp_path, Path("a.c"), b"int x;\n", "clang-format"
    )
    assert (
        c_out is None and c_d[0].code == csrd_py_error.CsrdPyError.CLANG_FORMAT_FAILED
    )

    # Regular JSON valid & invalid
    j_out, j_d = format_code.compute_formatted_bytes(
        tmp_path, Path("d.json"), b'{"a":1}', None
    )
    assert j_out == b'{\n  "a": 1\n}\n' and j_d == []
    j_out, j_d = format_code.compute_formatted_bytes(
        tmp_path, Path("d.json"), b"{bad", None
    )
    assert j_out is None and j_d[0].code == csrd_py_error.CsrdPyError.INVALID_JSON

    # Makefile, Markdown (2-space line break vs stripped), Generic (4-space & 2-space), non-generated COBOL
    mk_out, _ = format_code.compute_formatted_bytes(
        tmp_path, Path("Makefile"), b"all:\n\techo hi  \n", None
    )
    assert mk_out == b"all:\n\techo hi\n"
    md_out, _ = format_code.compute_formatted_bytes(
        tmp_path, Path("README.md"), b"line1  \nline2   \n", None
    )
    assert md_out == b"line1  \nline2\n"
    py_out, _ = format_code.compute_formatted_bytes(
        tmp_path, Path("a.py"), b"\tx = 1 \n", None
    )
    assert py_out == b"    x = 1\n"
    cob_out, _ = format_code.compute_formatted_bytes(
        tmp_path, Path("cobol/free/a.cbl"), b"*> hi  \n", None
    )
    assert cob_out == b"*> hi\n"

    # run_formatter --check, --fix, clean check, read error, write error, invalid utf8
    f1 = tmp_path / "dirty.txt"
    f1.write_text("hi   \n", encoding="utf-8")
    code, diags = format_code.run_formatter(
        False, ["dirty.txt"], root=tmp_path, clang_format_bin=None, use_git=False
    )
    assert code == csrd_py_error.CsrdPyError.UNFORMATTED_FILE and len(diags) == 1
    code, _ = format_code.run_formatter(
        True, ["dirty.txt"], root=tmp_path, clang_format_bin=None, use_git=False
    )
    assert code == csrd_py_error.CsrdPyError.OK
    code, _ = format_code.run_formatter(
        False, ["dirty.txt"], root=tmp_path, clang_format_bin=None, use_git=False
    )
    assert code == csrd_py_error.CsrdPyError.OK

    f_bad = tmp_path / "bad.txt"
    f_bad.write_bytes(b"\xff")
    code, _ = format_code.run_formatter(
        False, ["bad.txt"], root=tmp_path, clang_format_bin=None, use_git=False
    )
    assert code == csrd_py_error.CsrdPyError.INVALID_UTF8
    f_bad.unlink()

    # Simulate read OSError and write OSError via Path methods
    orig_read_bytes = pathlib.Path.read_bytes
    orig_write_bytes = pathlib.Path.write_bytes

    def _fail_read(self: Path) -> bytes:
        """Raise OSError when reading dirty.txt.

        Returns:
            File bytes for non-target paths.
        """
        if self.name == "dirty.txt":
            raise OSError("read denied")
        return orig_read_bytes(self)

    monkeypatch.setattr(pathlib.Path, "read_bytes", _fail_read)
    code, _ = format_code.run_formatter(
        False, ["dirty.txt"], root=tmp_path, clang_format_bin=None, use_git=False
    )
    assert code == csrd_py_error.CsrdPyError.IO_FAILURE
    monkeypatch.setattr(pathlib.Path, "read_bytes", orig_read_bytes)

    f1.write_text("hi   \n", encoding="utf-8")

    def _fail_write(self: Path, data: bytes) -> int:
        """Raise OSError when writing dirty.txt.

        Args:
            data: Byte payload to write.

        Returns:
            Byte count written for non-target paths.
        """
        if self.name == "dirty.txt":
            raise OSError("write denied")
        return orig_write_bytes(self, data)

    monkeypatch.setattr(pathlib.Path, "write_bytes", _fail_write)
    code, _ = format_code.run_formatter(
        True, ["dirty.txt"], root=tmp_path, clang_format_bin=None, use_git=False
    )
    assert code == csrd_py_error.CsrdPyError.IO_FAILURE
    monkeypatch.setattr(pathlib.Path, "write_bytes", orig_write_bytes)

    # main() with default root / AUTO clang-format and __main__ entrypoint
    monkeypatch.setattr(
        format_code, "run_formatter", lambda **kw: (csrd_py_error.CsrdPyError.OK, [])
    )
    assert format_code.main(["--check"]) == 0
    monkeypatch.setattr(
        format_code,
        "run_formatter",
        lambda **kw: (csrd_py_error.CsrdPyError.IO_FAILURE, []),
    )
    assert format_code.main(["--fix"]) == 1

    # Also test default root=None with AUTO clang_format_bin on a single clean file in repo
    monkeypatch.undo()
    code, _ = format_code.run_formatter(
        False, ["LICENSE-MIT"], root=None, clang_format_bin="AUTO", use_git=False
    )
    assert code == csrd_py_error.CsrdPyError.OK

    monkeypatch.setattr(sys, "argv", ["format_code.py", "--check", "LICENSE-MIT"])
    with pytest.raises(SystemExit) as exc:
        runpy.run_path(str(SCRIPTS_DIR / "format_code.py"), run_name="__main__")
    assert exc.value.code == 0


def test_generate_undercovered_and_update_shields(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise 100% of branches in ``generate_undercovered.py`` and ``update_shields.py``.

    Args:
        tmp_path: Temporary pytest directory fixture.
        monkeypatch: Pytest monkeypatch fixture.
    """
    cov_dir = tmp_path / "build-cov"
    cov_dir.mkdir()

    # parse_py_coverage: missing, invalid JSON, valid JSON with covered & uncovered funcs
    assert generate_undercovered.parse_py_coverage(cov_dir / "py-coverage.json") is None
    (cov_dir / "py-coverage.json").write_text("{bad", encoding="utf-8")
    assert generate_undercovered.parse_py_coverage(cov_dir / "py-coverage.json") is None

    py_cov_payload: dict[str, Any] = {
        "totals": {
            "covered_lines": 10,
            "num_statements": 10,
            "covered_branches": 4,
            "num_branches": 4,
        },
        "files": {
            "scripts/a.py": {
                "functions": {
                    "": {"summary": {"covered_lines": 2}},
                    "f_ok": {"summary": {"covered_lines": 5}},
                    "f_zero": {"summary": {"covered_lines": 0}},
                }
            }
        },
    }
    (cov_dir / "py-coverage.json").write_text(
        json.dumps(py_cov_payload), encoding="utf-8"
    )
    assert generate_undercovered.parse_py_coverage(cov_dir / "py-coverage.json") == (
        1,
        2,
        10,
        10,
        4,
        4,
    )

    # run_doc_audit: with and without extra dirs, pass and fail
    monkeypatch.setattr(subprocess, "run", lambda *a, **kw: _make_completed(0))
    assert generate_undercovered.run_doc_audit(tmp_path) == 0
    (tmp_path / "tests" / "cobol").mkdir(parents=True)
    (tmp_path / "examples").mkdir()
    assert generate_undercovered.run_doc_audit(tmp_path) == 0
    monkeypatch.setattr(subprocess, "run", lambda *a, **kw: _make_completed(1))
    assert generate_undercovered.run_doc_audit(tmp_path) == 1

    # write_undercovered_md: missing files
    assert generate_undercovered.write_undercovered_md(tmp_path, cov_dir) == 1

    c_json = cov_dir / "c89-coverage.json"
    cob_txt = cov_dir / "cobol-coverage.txt"
    c_json.write_text(
        json.dumps(
            {
                "function_covered": 10,
                "function_total": 10,
                "function_percent": 100.0,
                "line_covered": 20,
                "line_total": 20,
                "line_percent": 100.0,
                "branch_covered": 6,
                "branch_total": 6,
                "branch_percent": 100.0,
            }
        ),
        encoding="utf-8",
    )
    cob_txt.write_text("malformed\n", encoding="utf-8")
    assert generate_undercovered.write_undercovered_md(tmp_path, cov_dir) == 1

    cob_txt.write_text(
        "[COB-COV] function: 5 / 5\n[COB-COV] line: 10 / 10\n[COB-COV] branch: 2 / 2\n",
        encoding="utf-8",
    )
    # Without era-coverage.txt and with uncovered python function -> returns 1
    assert generate_undercovered.write_undercovered_md(tmp_path, cov_dir) == 1

    # Fix python coverage to 100% and remove py-coverage.json to test absent branch too
    (cov_dir / "py-coverage.json").unlink()
    assert generate_undercovered.write_undercovered_md(tmp_path, cov_dir) == 0

    # Malformed era-coverage.txt -> returns 1
    era_txt = cov_dir / "era-coverage.txt"
    era_txt.write_text("bad era\n", encoding="utf-8")
    assert generate_undercovered.write_undercovered_md(tmp_path, cov_dir) == 1

    # Valid era-coverage.txt + 100% py-coverage.json -> returns 0
    era_txt.write_text(
        "[ERA-COV] function: 12 / 12\n[ERA-COV] line: 100 / 100\n[ERA-COV] branch: 24 / 24\n",
        encoding="utf-8",
    )
    py_cov_payload["files"]["scripts/a.py"]["functions"]["f_zero"]["summary"][
        "covered_lines"
    ] = 3
    (cov_dir / "py-coverage.json").write_text(
        json.dumps(py_cov_payload), encoding="utf-8"
    )
    assert generate_undercovered.write_undercovered_md(tmp_path, cov_dir) == 0

    # generate_undercovered.main (--doc and default) + __main__
    monkeypatch.setattr(subprocess, "run", lambda *a, **kw: _make_completed(0))
    monkeypatch.setattr(
        sys, "argv", ["generate_undercovered.py", "--doc", "--root", str(tmp_path)]
    )
    assert generate_undercovered.main() == 0
    monkeypatch.setattr(
        sys,
        "argv",
        [
            "generate_undercovered.py",
            "--root",
            str(tmp_path),
            "--cov-dir",
            str(cov_dir),
        ],
    )
    with pytest.raises(SystemExit) as exc:
        runpy.run_path(
            str(SCRIPTS_DIR / "generate_undercovered.py"), run_name="__main__"
        )
    assert exc.value.code == 0

    # update_shields: badge_color, verify_doc_coverage, load_coverage_metrics, update_readme_text, main, __main__
    assert update_shields.badge_color(100) == "brightgreen"
    assert update_shields.badge_color(85) == "yellow"
    assert update_shields.badge_color(50) == "red"

    monkeypatch.setattr(subprocess, "run", lambda *a, **kw: _make_completed(0))
    assert update_shields.verify_doc_coverage(tmp_path) is True
    monkeypatch.setattr(subprocess, "run", lambda *a, **kw: _make_completed(1))
    assert update_shields.verify_doc_coverage(tmp_path) is False

    # load_coverage_metrics edge cases
    empty_dir = tmp_path / "empty_cov"
    empty_dir.mkdir()
    assert update_shields.load_coverage_metrics(empty_dir) is None
    (empty_dir / "c89-coverage.json").write_text("{bad", encoding="utf-8")
    (empty_dir / "cobol-coverage.txt").write_text("x", encoding="utf-8")
    assert update_shields.load_coverage_metrics(empty_dir) is None
    (empty_dir / "c89-coverage.json").write_text(
        c_json.read_text(encoding="utf-8"), encoding="utf-8"
    )
    assert update_shields.load_coverage_metrics(empty_dir) is None
    (empty_dir / "cobol-coverage.txt").write_text(
        cob_txt.read_text(encoding="utf-8"), encoding="utf-8"
    )
    # Valid without era or py files
    m_min = update_shields.load_coverage_metrics(empty_dir)
    assert m_min is not None and m_min["function_total"] == 15
    # Malformed era file
    (empty_dir / "era-coverage.txt").write_text("bad", encoding="utf-8")
    assert update_shields.load_coverage_metrics(empty_dir) is None

    # Full 4-layer load_coverage_metrics
    m_full = update_shields.load_coverage_metrics(cov_dir)
    assert m_full is not None and m_full["function_total"] == 29

    readme = tmp_path / "README.md"
    readme.write_text(
        "[![Doc Coverage](x)]\n"
        "[![Line Coverage](x)]\n"
        "[![Branch Coverage](x)]\n"
        "[![Function Coverage](x)]\n"
        "**100.0% test coverage** (function `1/1`, line `1/1`, branch `1/1`)\n",
        encoding="utf-8",
    )
    # main: doc fail
    monkeypatch.setattr(update_shields, "verify_doc_coverage", lambda _r: False)
    assert update_shields.main(
        ["--root", str(tmp_path), "--cov-dir", str(cov_dir)]
    ) == int(csrd_py_error.CsrdPyError.DOC_COVERAGE_FAILED)
    # main: missing artifacts
    monkeypatch.setattr(update_shields, "verify_doc_coverage", lambda _r: True)
    assert update_shields.main(
        ["--root", str(tmp_path), "--cov-dir", str(tmp_path / "nope")]
    ) == int(csrd_py_error.CsrdPyError.MISSING_COVERAGE_ARTIFACTS)
    # main: --check drift -> write -> --check clean
    assert update_shields.main(
        ["--root", str(tmp_path), "--cov-dir", str(cov_dir), "--check"]
    ) == int(csrd_py_error.CsrdPyError.SHIELD_DRIFT)
    assert update_shields.main(
        ["--root", str(tmp_path), "--cov-dir", str(cov_dir)]
    ) == int(csrd_py_error.CsrdPyError.OK)
    assert update_shields.main(
        ["--root", str(tmp_path), "--cov-dir", str(cov_dir), "--check"]
    ) == int(csrd_py_error.CsrdPyError.OK)

    # __main__ entrypoint for update_shields
    monkeypatch.setattr(subprocess, "run", lambda *a, **kw: _make_completed(0))
    monkeypatch.setattr(
        sys,
        "argv",
        [
            "update_shields.py",
            "--root",
            str(tmp_path),
            "--cov-dir",
            str(cov_dir),
            "--check",
        ],
    )
    with pytest.raises(SystemExit) as exc2:
        runpy.run_path(str(SCRIPTS_DIR / "update_shields.py"), run_name="__main__")
    assert exc2.value.code == 0


def test_check_py_docs_all_branches(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise 100% of branches in ``check_py_docs.py``.

    Args:
        tmp_path: Temporary pytest directory fixture.
        monkeypatch: Pytest monkeypatch fixture.
    """
    doc = "Summary.\n\nArgs:\n    a: First arg.\n    *args: Varargs.\n    **kwargs: Kwargs.\n\nReturns:\n    Nothing.\n"
    assert check_py_docs.extract_documented_args(doc) == {"a", "args", "kwargs"}
    assert check_py_docs.extract_documented_args("No args section.\n") == set()
    # Non-matching line inside Args section
    assert check_py_docs.extract_documented_args(
        "Args:\n    continuation line\n    x: Val.\n"
    ) == {"x"}

    # Build a temp repo with valid & invalid Python files covering every AST branch
    scripts_d = tmp_path / "scripts"
    scripts_d.mkdir()
    tests_py_d = tmp_path / "tests" / "python"
    tests_py_d.mkdir(parents=True)

    good_py = scripts_d / "good.py"
    good_py.write_text(
        '"""\n@file good.py\n@module mod\n@brief Good file.\n"""\n'
        "class C:\n"
        '    """Class doc."""\n'
        "    def m(self, a, /, b, *va, c, **kw) -> None:\n"
        '        """Method.\n\n        Args:\n            a: a\n            b: b\n            va: va\n            c: c\n            kw: kw\n        """\n'
        "        return None\n"
        "def ret_const_none() -> None:\n"
        '    """Ret none."""\n'
        "    return\n"
        "def ret_unannotated_val():\n"
        '    """Ret val.\n\n    Returns:\n        int.\n    """\n'
        "    return 1\n"
        "def ret_unannotated_none():\n"
        '    """Ret nothing."""\n'
        "    return None\n"
        "def ret_annotated() -> int:\n"
        '    """Ret int.\n\n    Returns:\n        int.\n    """\n'
        "    return 2\n",
        encoding="utf-8",
    )
    # Test ast.Constant(None) return annotation directly
    fn_const = ast.FunctionDef(
        name="f",
        args=ast.arguments(
            posonlyargs=[], args=[], kwonlyargs=[], kw_defaults=[], defaults=[]
        ),
        body=[ast.Pass()],
        decorator_list=[],
        returns=ast.Constant(value=None),
    )
    assert check_py_docs.function_needs_returns_doc(fn_const) is False

    assert check_py_docs.audit_python_files(tmp_path) == int(
        csrd_py_error.CsrdPyError.OK
    )

    bad_py = tests_py_d / "bad.py"
    bad_py.write_text(
        "class Undoc:\n    pass\ndef bad_fn(x) -> int:\n    return x\n",
        encoding="utf-8",
    )
    assert check_py_docs.audit_python_files(tmp_path) == int(
        csrd_py_error.CsrdPyError.DOC_COVERAGE_FAILED
    )

    # Empty dir where tests/python does not exist
    empty_root = tmp_path / "empty_root"
    (empty_root / "scripts").mkdir(parents=True)
    assert check_py_docs.audit_python_files(empty_root) == int(
        csrd_py_error.CsrdPyError.DOC_COVERAGE_FAILED
    )

    # Real repo check via main() and __main__
    assert check_py_docs.main() == int(csrd_py_error.CsrdPyError.OK)
    monkeypatch.setattr(sys, "argv", ["check_py_docs.py"])
    with pytest.raises(SystemExit) as exc:
        runpy.run_path(str(SCRIPTS_DIR / "check_py_docs.py"), run_name="__main__")
    assert exc.value.code == 0

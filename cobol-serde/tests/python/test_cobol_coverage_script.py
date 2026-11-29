"""
@file test_cobol_coverage_script.py
@module cobol_serde_py_tests
@brief Exhaustive branch-coverage unit test suite for ``check_cobol_coverage.py``.
"""

from __future__ import annotations

import runpy
import shutil
import subprocess
import sys
from pathlib import Path

import pytest

REPO_ROOT = Path(__file__).resolve().parent.parent.parent
SCRIPTS_DIR = REPO_ROOT / "scripts"
if str(SCRIPTS_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPTS_DIR))

import check_cobol_coverage


def _make_completed(
    returncode: int = 0, stdout: str = "", stderr: str = ""
) -> subprocess.CompletedProcess[str]:
    """Build a synthetic ``CompletedProcess`` for mocked compiler/runner invocations.

    Args:
        returncode: Exit code to report.
        stdout: Captured standard output.
        stderr: Captured standard error.

    Returns:
        Constructed ``CompletedProcess[str]``.
    """
    return subprocess.CompletedProcess(
        args=["cmd"], returncode=returncode, stdout=stdout, stderr=stderr
    )


def test_helpers_and_parse_cobol_gcov(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise library discovery, compiler probes, ``gcov`` command selection, and ``parse_cobol_gcov``.

    Args:
        tmp_path: Temporary pytest directory fixture.
        monkeypatch: Pytest monkeypatch fixture.
    """
    # find_ffi_library: missing vs found
    assert check_cobol_coverage.find_ffi_library(tmp_path, tmp_path / "b") is None
    lib_dir = tmp_path / "b" / "src"
    lib_dir.mkdir(parents=True)
    lib_file = lib_dir / "libcobol_serde_ffi.so"
    lib_file.write_bytes(b"")
    assert (
        check_cobol_coverage.find_ffi_library(tmp_path, tmp_path / "b")
        == lib_file.resolve()
    )

    # find_cobc_inc_dirs: success with valid/duplicate/missing dirs, and subprocess failure
    inc_a = tmp_path / "inc_a"
    inc_a.mkdir()
    monkeypatch.setattr(
        subprocess,
        "check_output",
        lambda *a, **kw: f"-I {inc_a} -I {inc_a} -I /nonexistent_csrd_inc_999",
    )
    found = check_cobol_coverage.find_cobc_inc_dirs()
    assert str(inc_a) in found

    monkeypatch.setattr(
        subprocess,
        "check_output",
        lambda *a, **kw: (_ for _ in ()).throw(OSError("no cobc")),
    )
    assert isinstance(check_cobol_coverage.find_cobc_inc_dirs(), list)

    # has_cobc_json_library: json-c, not found, missing line, OSError
    monkeypatch.setattr(
        subprocess,
        "check_output",
        lambda *a, **kw: "JSON library             : json-c\n",
    )
    assert check_cobol_coverage.has_cobc_json_library() is True
    monkeypatch.setattr(
        subprocess,
        "check_output",
        lambda *a, **kw: "JSON library             : not found\n",
    )
    assert check_cobol_coverage.has_cobc_json_library() is False
    monkeypatch.setattr(
        subprocess, "check_output", lambda *a, **kw: "GnuCOBOL info without json\n"
    )
    assert check_cobol_coverage.has_cobc_json_library() is False
    monkeypatch.setattr(
        subprocess,
        "check_output",
        lambda *a, **kw: (_ for _ in ()).throw(OSError("no cobc")),
    )
    assert check_cobol_coverage.has_cobc_json_library() is False

    # is_clang_compiler: True, False, OSError
    monkeypatch.setattr(subprocess, "check_output", lambda *a, **kw: "Apple clang 21")
    assert check_cobol_coverage.is_clang_compiler("cc") is True
    monkeypatch.setattr(subprocess, "check_output", lambda *a, **kw: "gcc 14")
    assert check_cobol_coverage.is_clang_compiler("cc") is False
    monkeypatch.setattr(
        subprocess,
        "check_output",
        lambda *a, **kw: (_ for _ in ()).throw(OSError("no cc")),
    )
    assert check_cobol_coverage.is_clang_compiler("cc") is False

    # get_gcov_cmd across darwin/xcrun, linux/clang/llvm-cov, and gcc fallback
    monkeypatch.setattr(sys, "platform", "darwin")
    monkeypatch.setattr(
        shutil, "which", lambda cmd: "/usr/bin/xcrun" if cmd == "xcrun" else None
    )
    assert check_cobol_coverage.get_gcov_cmd("cc") == [
        "xcrun",
        "llvm-cov",
        "gcov",
        "-b",
        "-c",
    ]

    monkeypatch.setattr(sys, "platform", "linux")
    monkeypatch.setattr(check_cobol_coverage, "is_clang_compiler", lambda _cc: True)
    monkeypatch.setattr(
        shutil, "which", lambda cmd: "/usr/bin/llvm-cov" if cmd == "llvm-cov" else None
    )
    assert check_cobol_coverage.get_gcov_cmd("clang") == [
        "llvm-cov",
        "gcov",
        "-b",
        "-c",
    ]

    monkeypatch.setattr(check_cobol_coverage, "is_clang_compiler", lambda _cc: False)
    assert check_cobol_coverage.get_gcov_cmd("gcc") == ["gcov", "-b", "-c"]
    monkeypatch.undo()

    # parse_cobol_gcov covering all marker kinds, starred counts, non-numeric counts,
    # branches taken (>0 and 0), branch never executed, >2 branch outcomes, and missed items
    gcov_sample = tmp_path / "sample.c.gcov"
    gcov_sample.write_text(
        "non-gcov header line\n"
        "branch  0 taken 1\n"
        "branch  1 never executed\n"
        "        -:   10:  /* Line: 10 : Entry PROG-A : a.cbl */\n"
        "        1:   11:  entry_stmt();\n"
        "        -:   12:  /* Line: 12 : MOVE : a.cbl */\n"
        "       2*:   13:  move_stmt();\n"
        "        -:   14:  /* Line: 14 : IF : a.cbl */\n"
        "        2:   15:  if (cond) {\n"
        "branch  0 taken 1\n"
        "branch  1 taken 0\n"
        "branch  2 taken 1\n"
        "branch  3 never executed\n"
        "        1:   16:  after_two_branches();\n"
        "        -:   17:  /* Line: 17 : IF : a.cbl */\n"
        "        1:   18:  if (single_br) {\n"
        "branch  0 never executed\n"
        "        -:   19:  /* Line: 19 : last : a.cbl */\n"
        "        1:   20:  ignored_last();\n"
        "        -:   21:  /* Line: 21 : Entry PROG-UNHIT : a.cbl */\n"
        "    #####:   22:  never_hit();\n"
        "        -:   23:  /* Line: 23 : DISPLAY : a.cbl */\n"
        "    #####:   24:  unhit_disp();\n"
        "        -:   25:  /* Line: 25 : Paragraph P-LABEL : a.cbl */\n"
        "    #####:   26:  l_7:;\n"
        "        -:   27:  /* label only with no executable C line */\n",
        encoding="utf-8",
    )
    rep = check_cobol_coverage.parse_cobol_gcov(gcov_sample, "a.cbl")
    assert rep["fn_hit"] == 1 and rep["fn_total"] == 2
    assert rep["missed_fn"] == ["PROG-UNHIT"]
    assert (23, "DISPLAY") in rep["missed_lines"]
    assert (25, "Paragraph") not in rep["missed_lines"]
    assert (14, 1) in rep["missed_br"] and (17, 0) in rep["missed_br"]


def test_measure_functions_and_main_all_branches(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise ``measure_cobol_lib``, ``measure_era_suite``, ``main``, and ``__main__`` across all platforms and failure modes.

    Args:
        tmp_path: Temporary pytest directory fixture.
        monkeypatch: Pytest monkeypatch fixture.
    """
    ffi_lib = tmp_path / "build" / "src" / "libcobol_serde_ffi.so"
    ffi_lib.parent.mkdir(parents=True)
    ffi_lib.write_bytes(b"")

    gcov_ok_text = (
        "        -:    1:  /* Line: 1 : Entry P1 : x.cbl */\n"
        "        1:    2:  start();\n"
        "        -:    3:  /* Line: 3 : IF : x.cbl */\n"
        "        2:    4:  if (x) {\n"
        "branch  0 taken 1\n"
        "branch  1 taken 1\n"
    )

    def _make_fake_run(emit_gcov: bool = True, banner: str = "PASS: ERA") -> object:
        """Create a fake ``subprocess.run`` that writes a synthetic ``.gcov`` file.

        Args:
            emit_gcov: Whether to create the expected ``.gcov`` file on ``gcov`` runs.
            banner: Stdout text returned when executing the compiled runner.

        Returns:
            Callable replacement for ``subprocess.run``.
        """

        def _fake_run(
            cmd: list[str], **_kw: object
        ) -> subprocess.CompletedProcess[str]:
            """Simulate cobc, cc, runner, and gcov commands.

            Args:
                cmd: Command vector.
                **_kw: Keyword arguments passed to ``subprocess.run``.

            Returns:
                Synthetic ``CompletedProcess[str]``.
            """
            if any("gcov" in part for part in cmd):
                if emit_gcov:
                    src_c = Path(cmd[-1])
                    (src_c.parent / f"{src_c.name}.gcov").write_text(
                        gcov_ok_text, encoding="utf-8"
                    )
                return _make_completed(0)
            if cmd and Path(cmd[0]).name.startswith("run_"):
                return _make_completed(0, stdout=banner + "\n")
            return _make_completed(0)

        return _fake_run

    # Test measure_cobol_lib on linux and darwin, plus missing gcov RuntimeError
    monkeypatch.setattr(subprocess, "run", _make_fake_run(emit_gcov=True))
    monkeypatch.setattr(sys, "platform", "linux")
    res_l = check_cobol_coverage.measure_cobol_lib(
        tmp_path, "free", "a.cbl", "t.cbl", "cpy", ffi_lib, ["/inc1"]
    )
    assert res_l["fn_hit"] == 1

    monkeypatch.setattr(sys, "platform", "darwin")
    res_d = check_cobol_coverage.measure_cobol_lib(
        tmp_path, "fixed", "a.cbl", "t.cbl", "cpy", ffi_lib, []
    )
    assert res_d["br_hit"] == 2

    monkeypatch.setattr(subprocess, "run", _make_fake_run(emit_gcov=False))
    with pytest.raises(RuntimeError, match="Expected gcov output not found"):
        check_cobol_coverage.measure_cobol_lib(
            tmp_path, "free", "a.cbl", "t.cbl", "cpy", ffi_lib, []
        )

    # Test measure_era_suite on linux (with extra_cob_src), darwin (without), bad banner, missing gcov
    monkeypatch.setattr(
        subprocess, "run", _make_fake_run(emit_gcov=True, banner="PASS: OK")
    )
    monkeypatch.setattr(sys, "platform", "linux")
    eres_l = check_cobol_coverage.measure_era_suite(
        tmp_path,
        "cobol2023",
        "e.cbl",
        "-free",
        ["-Wall"],
        ["inc"],
        "extra.cbl",
        "PASS: OK",
        ffi_lib,
        ["/inc1"],
    )
    assert eres_l["fn_hit"] == 1

    monkeypatch.setattr(sys, "platform", "darwin")
    eres_d = check_cobol_coverage.measure_era_suite(
        tmp_path,
        "cobol60",
        "e.cbl",
        "-fixed",
        ["-Wall"],
        ["inc"],
        None,
        "PASS: OK",
        ffi_lib,
        [],
    )
    assert eres_d["fn_hit"] == 1

    monkeypatch.setattr(
        subprocess, "run", _make_fake_run(emit_gcov=True, banner="FAIL: BAD")
    )
    with pytest.raises(RuntimeError, match="did not emit"):
        check_cobol_coverage.measure_era_suite(
            tmp_path,
            "cobol60",
            "e.cbl",
            "-fixed",
            ["-Wall"],
            ["inc"],
            None,
            "PASS: OK",
            ffi_lib,
            [],
        )

    monkeypatch.setattr(
        subprocess, "run", _make_fake_run(emit_gcov=False, banner="PASS: OK")
    )
    with pytest.raises(RuntimeError, match="Expected gcov output not found"):
        check_cobol_coverage.measure_era_suite(
            tmp_path,
            "cobol60",
            "e.cbl",
            "-fixed",
            ["-Wall"],
            ["inc"],
            None,
            "PASS: OK",
            ffi_lib,
            [],
        )
    monkeypatch.undo()

    # Test main() failure branches: missing ffi_lib, missing era dir, missed SDK cov, missed era cov, and full pass
    monkeypatch.setattr(
        sys,
        "argv",
        ["check_cobol_coverage.py", "--root", str(tmp_path), "--build-dir", "no_b"],
    )
    assert check_cobol_coverage.main() == 1

    # Missing era dirs when ffi_lib exists
    monkeypatch.setattr(
        sys,
        "argv",
        ["check_cobol_coverage.py", "--root", str(tmp_path), "--build-dir", "build"],
    )
    assert check_cobol_coverage.main() == 1

    # Create all 10 era dirs
    for era in (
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
    ):
        ed = tmp_path / "cobol" / "era" / era
        ed.mkdir(parents=True, exist_ok=True)
        (ed / f"{era}.cbl").write_text("", encoding="utf-8")

    ok_rep: check_cobol_coverage.CobolCovReport = {
        "label": "x.cbl",
        "fn_hit": 1,
        "fn_total": 1,
        "line_hit": 2,
        "line_total": 2,
        "br_hit": 2,
        "br_total": 2,
        "missed_fn": [],
        "missed_lines": [],
        "missed_br": [],
    }
    miss_rep: check_cobol_coverage.CobolCovReport = {
        "label": "x.cbl",
        "fn_hit": 0,
        "fn_total": 1,
        "line_hit": 0,
        "line_total": 1,
        "br_hit": 0,
        "br_total": 1,
        "missed_fn": ["P1"],
        "missed_lines": [(10, "MOVE")],
        "missed_br": [(12, 0)],
    }

    # SDK coverage failure
    monkeypatch.setattr(check_cobol_coverage, "measure_cobol_lib", lambda *_a: miss_rep)
    assert check_cobol_coverage.main() == 1

    # Era coverage failure
    monkeypatch.setattr(check_cobol_coverage, "measure_cobol_lib", lambda *_a: ok_rep)
    monkeypatch.setattr(check_cobol_coverage, "measure_era_suite", lambda *_a: miss_rep)
    assert check_cobol_coverage.main() == 1

    # Full pass (with existing build dir writing era-coverage.txt; native JSON on)
    monkeypatch.setattr(check_cobol_coverage, "has_cobc_json_library", lambda: True)
    monkeypatch.setattr(check_cobol_coverage, "measure_era_suite", lambda *_a: ok_rep)
    assert check_cobol_coverage.main() == 0
    assert (tmp_path / "build" / "era-coverage.txt").is_file()

    # Full pass when --build-dir does not exist (found via root/build fallback; native JSON off)
    monkeypatch.setattr(check_cobol_coverage, "has_cobc_json_library", lambda: False)
    monkeypatch.setattr(
        sys,
        "argv",
        [
            "check_cobol_coverage.py",
            "--root",
            str(tmp_path),
            "--build-dir",
            "nonexistent_dir",
        ],
    )
    assert check_cobol_coverage.main() == 0

    # __main__ entrypoint via monkeypatched find_ffi_library returning None (fast, hits __main__ cleanly)
    monkeypatch.setattr(
        sys,
        "argv",
        ["check_cobol_coverage.py", "--root", str(tmp_path), "--build-dir", "nope"],
    )
    # Temporarily remove ffi_lib so __main__ exits 1 cleanly without invoking cobc
    ffi_lib.unlink()
    with pytest.raises(SystemExit) as exc:
        runpy.run_path(
            str(SCRIPTS_DIR / "check_cobol_coverage.py"), run_name="__main__"
        )
    assert exc.value.code == 1

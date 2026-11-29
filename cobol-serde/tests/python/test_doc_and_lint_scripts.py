"""
@file test_doc_and_lint_scripts.py
@module cobol_serde_py_tests
@brief Exhaustive branch-coverage unit test suite for ``check_c_docs.py``,
``check_cobol_docs.py``, ``check_enum_returns_clang.py``, and
``check_no_discard_void_clang.py``.
"""

from __future__ import annotations

import glob
import os
import runpy
import subprocess
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

import pytest

REPO_ROOT = Path(__file__).resolve().parent.parent.parent
SCRIPTS_DIR = REPO_ROOT / "scripts"
if str(SCRIPTS_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPTS_DIR))

import check_c_docs
import check_cobol_docs
import check_enum_returns_clang
import check_no_discard_void_clang


def _make_completed(
    returncode: int = 0, stdout: str = "", stderr: str = ""
) -> subprocess.CompletedProcess[str]:
    """Build a synthetic ``CompletedProcess`` for mocked subprocess calls.

    Args:
        returncode: Exit code to return.
        stdout: Standard output text.
        stderr: Standard error text.

    Returns:
        Constructed ``CompletedProcess[str]``.
    """
    return subprocess.CompletedProcess(
        args=["cmd"], returncode=returncode, stdout=stdout, stderr=stderr
    )


def test_check_c_docs_all_branches(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise 100% of branches in ``check_c_docs.py`` including Doxygen failures and XML checks.

    Args:
        tmp_path: Temporary pytest directory fixture.
        monkeypatch: Pytest monkeypatch fixture.
    """
    assert check_c_docs.has_text(None) is False
    assert check_c_docs.has_text(ET.fromstring("<brief>   </brief>")) is False
    assert check_c_docs.has_text(ET.fromstring("<brief>ok</brief>")) is True

    # discover_c_files when subdirs are missing vs present
    assert check_c_docs.discover_c_files(tmp_path) == []

    inc = tmp_path / "include"
    inc.mkdir()
    (inc / "good.h").write_text(
        "/** @file good.h @brief ok @defgroup g G */\n", encoding="utf-8"
    )
    (inc / "bad.h").write_text("int x;\n", encoding="utf-8")
    assert len(check_c_docs.discover_c_files(tmp_path)) == 2

    monkeypatch.setattr(check_c_docs, "REPO_ROOT", tmp_path)

    # Doxygen non-zero exit
    monkeypatch.setattr(
        subprocess, "run", lambda *a, **kw: _make_completed(1, stderr="doxy fail")
    )
    assert check_c_docs.main() == 1

    # Doxygen OK + synthetic XML exercising every compounddef/memberdef branch (pass + fail)
    xml_dir = tmp_path / "build" / "doxygen" / "xml"
    xml_dir.mkdir(parents=True, exist_ok=True)
    (xml_dir / "index.xml").write_text("<doxygenindex/>", encoding="utf-8")
    (xml_dir / "combine.xslt").write_text("<x/>", encoding="utf-8")
    (xml_dir / "a_structs.xml").write_text(
        """<doxygen>
        <compounddef id="s_ok" kind="struct">
            <compoundname>SGood</compoundname>
            <briefdescription><para>Good struct.</para></briefdescription>
            <sectiondef>
                <memberdef kind="variable"><name>f_ok</name><briefdescription><para>Doc.</para></briefdescription></memberdef>
                <memberdef kind="variable"><name>f_bad</name><briefdescription/></memberdef>
            </sectiondef>
        </compounddef>
        <compounddef id="s_ok" kind="struct">
            <compoundname>SGoodDup</compoundname>
        </compounddef>
        <compounddef id="s_bad" kind="union">
            <compoundname>UBad</compoundname>
            <briefdescription/>
        </compounddef>
        <compounddef id="f1" kind="file">
            <compoundname>good.h</compoundname>
            <sectiondef>
                <memberdef id="m_td_ok" kind="typedef"><name>t_ok</name><briefdescription><para>Doc.</para></briefdescription></memberdef>
                <memberdef id="m_td_ok" kind="typedef"><name>t_ok</name><briefdescription><para>Dup.</para></briefdescription></memberdef>
                <memberdef id="m_td_bad" kind="typedef"><name>t_bad</name><briefdescription/></memberdef>
                <memberdef id="m_en_ok" kind="enum">
                    <name>e_ok</name><briefdescription><para>Enum.</para></briefdescription>
                    <enumvalue><name>E1</name><briefdescription><para>One.</para></briefdescription></enumvalue>
                    <enumvalue><name>E2</name><briefdescription/></enumvalue>
                </memberdef>
                <memberdef id="m_fn_ok" kind="function">
                    <name>fn_ok</name>
                    <type>int</type>
                    <briefdescription><para>Doc.</para></briefdescription>
                    <detaileddescription>
                        <para><parameterlist kind="param"><parameteritem><parameternamelist><parametername>a</parametername><parametername/></parameternamelist></parameteritem></parameterlist></para>
                        <para><simplesect kind="return"><para>int</para></simplesect></para>
                    </detaileddescription>
                    <param><type>int</type><declname>a</declname></param>
                </memberdef>
                <memberdef kind="function">
                    <name>fn_void_bad</name>
                    <type>void</type>
                    <briefdescription/>
                    <param><type>void</type></param>
                    <param><type>int</type><declname>b</declname></param>
                </memberdef>
                <memberdef id="m_other" kind="define"><name>M</name></memberdef>
            </sectiondef>
        </compounddef>
        </doxygen>""",
        encoding="utf-8",
    )
    monkeypatch.setattr(subprocess, "run", lambda *a, **kw: _make_completed(0))
    assert check_c_docs.main() == 1

    # Now make a 100%-passing synthetic XML + file set
    (inc / "bad.h").unlink()
    (xml_dir / "a_structs.xml").write_text(
        """<doxygen>
        <compounddef id="s_ok" kind="struct">
            <compoundname>SGood</compoundname>
            <briefdescription><para>Good struct.</para></briefdescription>
            <sectiondef>
                <memberdef kind="variable"><name>f_ok</name><briefdescription><para>Doc.</para></briefdescription></memberdef>
            </sectiondef>
        </compounddef>
        <compounddef id="f1" kind="file">
            <compoundname>good.h</compoundname>
            <sectiondef>
                <memberdef id="m_fn_ok" kind="function">
                    <name>fn_ok</name>
                    <type>int</type>
                    <briefdescription><para>Doc.</para></briefdescription>
                    <detaileddescription>
                        <para><parameterlist kind="param"><parameteritem><parameternamelist><parametername>a</parametername></parameternamelist></parameteritem></parameterlist></para>
                        <para><simplesect kind="return"><para>int</para></simplesect></para>
                    </detaileddescription>
                    <param><type>int</type><declname>a</declname></param>
                </memberdef>
            </sectiondef>
        </compounddef>
        </doxygen>""",
        encoding="utf-8",
    )
    assert check_c_docs.main() == 0

    # __main__ entrypoint against real repo (mocking doxygen to avoid slow re-run if xml exists, or real run)
    monkeypatch.undo()
    monkeypatch.setattr(sys, "argv", ["check_c_docs.py"])
    with pytest.raises(SystemExit) as exc:
        runpy.run_path(str(SCRIPTS_DIR / "check_c_docs.py"), run_name="__main__")
    assert exc.value.code == 0


def test_check_cobol_docs_all_branches(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise 100% of branches in ``check_cobol_docs.py``.

    Args:
        tmp_path: Temporary pytest directory fixture.
        monkeypatch: Pytest monkeypatch fixture.
    """
    # is_free_cobol detection
    assert (
        check_cobol_docs.is_free_cobol(Path("generated/free/cobol_serde.cpy"), [])
        is False
    )
    assert check_cobol_docs.is_free_cobol(Path("cobol/free/x.cbl"), []) is True
    assert check_cobol_docs.is_free_cobol(Path("x.cbl"), ["", "*> doc"]) is True
    assert (
        check_cobol_docs.is_free_cobol(
            Path("x.cbl"), ["       IDENTIFICATION DIVISION."]
        )
        is False
    )
    assert check_cobol_docs.is_free_cobol(Path("x.cbl"), ["   "]) is False

    # strip_inline_comment
    assert (
        check_cobol_docs.strip_inline_comment('MOVE "*>" TO A *> tail')
        == 'MOVE "*>" TO A '
    )
    assert check_cobol_docs.strip_inline_comment("MOVE 1 TO A") == "MOVE 1 TO A"

    # extract_using_params
    assert check_cobol_docs.extract_using_params(
        "PROCEDURE DIVISION USING BY VALUE SIZE 4 A BY REFERENCE B RETURNING C."
    ) == ["A", "B"]

    # Comprehensive Free-format file hitting all documented tags + violations + multiline PROCEDURE + continuation
    free_dir = tmp_path / "free"
    free_dir.mkdir()
    good_free = free_dir / "good.cbl"
    good_free.write_text(
        ">>SOURCE FORMAT IS FREE\n"
        "*> @file good.cbl\n"
        "*> @brief Good free file.\n"
        "*> @module M1\n"
        "*> | table border ignored\n"
        "*> @class C1\n"
        "IDENTIFICATION DIVISION.\n"
        "CLASS-ID. C1.\n"
        "*> @method M1\n"
        "*> @param [in] LS-A Arg A.\n"
        "*> @return ok\n"
        "*> @errors none\n"
        "IDENTIFICATION DIVISION.\n"
        "METHOD-ID. M1.\n"
        "ENVIRONMENT DIVISION.\n"
        "DATA DIVISION.\n"
        "WORKING-STORAGE SECTION.\n"
        "*> @typedef TD1\n"
        "01 TD1\n"
        "   IS TYPEDEF PIC X(4).\n"
        "*> @record R1\n"
        "01 R1.\n"
        "   *> @field F1\n"
        "   05 F1 PIC X(4).\n"
        "   99.\n"
        "PROCEDURE DIVISION\n"
        "   USING\n"
        "   LS-A.\n"
        "*> @section S1\n"
        "S1 SECTION.\n"
        "*> @paragraph P1\n"
        "P1.\n"
        "GOBACK\n"
        "    .\n"
        "END METHOD M1.\n"
        "END CLASS C1.\n"
        "*> @module M2\n"
        "*> @function F1\n"
        "*> @return ok\n"
        "*> @errors none\n"
        "IDENTIFICATION DIVISION.\n"
        "FUNCTION-ID. F1.\n"
        "PROCEDURE DIVISION.\n"
        "*> @paragraph PF1\n"
        "PF1.\n"
        "    GOBACK.\n"
        "END FUNCTION F1.\n",
        encoding="utf-8",
    )
    assert check_cobol_docs.check_cobol_file(good_free) == []

    # Fixed-80 file with REMARKS header_only, *>, short line, continuation, and every missing-tag error
    fixed_bad = tmp_path / "bad_fixed.cbl"
    fixed_bad.write_text(
        "000100 IDENTIFICATION DIVISION.\n"
        "000200 PROGRAM-ID. BADP.\n"
        "000300 REMARKS.\n"
        "000400     @module REM @class X @typedef X @record X @field X\n"
        "000500     @subprogram BADP @method X @function X @section X\n"
        "000600     @paragraph X @return ok @errors none @param [in] X\n"
        "000700 ENVIRONMENT DIVISION.\n"
        "000800 DATA DIVISION.\n"
        "short\n"
        "      *> comment with > prefix\n"
        "       01 TD1 IS TYPEDEF PIC X(2).\n"
        "       01 R1.\n"
        "          05 F1 PIC X(2).\n"
        "       PROCEDURE DIVISION USING A.\n"
        "       S1 SECTION.\n"
        "       P1.\n"
        "           GOBACK.\n"
        "       END PROGRAM BADP.\n",
        encoding="utf-8",
    )
    errs_fixed = check_cobol_docs.check_cobol_file(fixed_bad)
    assert any("missing @typedef" in e for e in errs_fixed)
    assert any("missing @record" in e for e in errs_fixed)
    assert any("missing @field" in e for e in errs_fixed)
    assert any("missing @section" in e for e in errs_fixed)
    assert any("missing @paragraph" in e for e in errs_fixed)
    assert any("missing @file or @brief" in e for e in errs_fixed)
    assert any("@param[0] mismatch" in e for e in errs_fixed)

    # Extra @param, missing @module on CLASS-ID/copybook, missing @class, missing callable doc, bare @param
    bad_free = free_dir / "bad_free.cbl"
    bad_free.write_text(
        "*> @param\n"
        "*> @param [in] EXTRA\n"
        "IDENTIFICATION DIVISION.\n"
        "CLASS-ID. C2.\n"
        "PROCEDURE DIVISION.\n"
        "    GOBACK.\n",
        encoding="utf-8",
    )
    errs_bf = check_cobol_docs.check_cobol_file(bad_free)
    assert any("missing @module" in e for e in errs_bf)
    assert any("missing @class" in e for e in errs_bf)
    assert any("incomplete callable doc" in e for e in errs_bf)
    assert any("extra @param" in e for e in errs_bf)

    # Copybook missing @module
    bad_cpy = tmp_path / "bad.cpy"
    bad_cpy.write_text(
        "      * @file bad.cpy @brief b\n      * @record R\n       01 R PIC X.\n",
        encoding="utf-8",
    )
    assert any(
        "missing @module on copybook" in e
        for e in check_cobol_docs.check_cobol_file(bad_cpy)
    )

    # CLI main() on file, directory, missing path, fail & pass, plus __main__
    monkeypatch.setattr(
        sys, "argv", ["check_cobol_docs.py", str(free_dir), str(tmp_path / "missing")]
    )
    assert check_cobol_docs.main() == 1
    monkeypatch.setattr(sys, "argv", ["check_cobol_docs.py", str(good_free)])
    with pytest.raises(SystemExit) as exc:
        runpy.run_path(str(SCRIPTS_DIR / "check_cobol_docs.py"), run_name="__main__")
    assert exc.value.code == 0


def test_clang_ast_linters_all_branches(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise 100% of branches in ``check_enum_returns_clang.py`` and ``check_no_discard_void_clang.py``.

    Args:
        tmp_path: Temporary pytest directory fixture.
        monkeypatch: Pytest monkeypatch fixture.
    """
    import clang.cindex

    # configure_libclang branches: explicit dir, explicit file, default lib hit,
    # default lib failure -> glob hit, glob non-file/libclang-cpp/error skips
    calls: list[tuple[str, str]] = []
    monkeypatch.setattr(
        clang.cindex.Config, "set_library_path", lambda p: calls.append(("dir", p))
    )
    monkeypatch.setattr(
        clang.cindex.Config, "set_library_file", lambda p: calls.append(("file", p))
    )

    check_enum_returns_clang.configure_libclang(str(tmp_path))
    assert calls[-1] == ("dir", str(tmp_path))
    f_lib = tmp_path / "libclang.dylib"
    f_lib.write_bytes(b"")
    check_enum_returns_clang.configure_libclang(str(f_lib))
    assert calls[-1] == ("file", str(f_lib))

    class _FailConfig:
        """Config stub that raises LibclangError on initial access and fails first candidate."""

        attempts = 0

        @property
        def lib(self) -> object:
            """Simulate failing libclang lookups before succeeding on attempt 3.

            Returns:
                Dummy library object on the 3rd attempt.
            """
            _FailConfig.attempts += 1
            if _FailConfig.attempts <= 2:
                raise clang.cindex.LibclangError("nope")
            return object()

    f_lib2 = tmp_path / "libclang_good.dylib"
    f_lib2.write_bytes(b"")
    monkeypatch.setattr(clang.cindex, "Config", _FailConfig)
    _FailConfig.set_library_file = staticmethod(lambda p: calls.append(("cand", p)))  # type: ignore[attr-defined]
    monkeypatch.setattr(
        glob,
        "glob",
        lambda _p: [str(tmp_path / "libclang-cpp.dylib"), str(f_lib), str(f_lib2)],
    )
    check_enum_returns_clang.configure_libclang(None)
    assert calls[-1] == ("cand", str(f_lib2))

    # Also test glob returning no working library (loop completes naturally)
    class _AlwaysFailConfig:
        """Config stub that always raises OSError."""

        @property
        def lib(self) -> object:
            """Always raise OSError.

            Returns:
                Never returns; always raises ``OSError``.
            """
            raise OSError("missing")

    monkeypatch.setattr(clang.cindex, "Config", _AlwaysFailConfig)
    _AlwaysFailConfig.set_library_file = staticmethod(lambda _p: None)  # type: ignore[attr-defined]
    monkeypatch.setattr(glob, "glob", lambda _p: [])
    check_enum_returns_clang.configure_libclang(None)

    monkeypatch.undo()
    # Default configure_libclang succeeds directly
    check_enum_returns_clang.configure_libclang(None)

    # should_exclude & gather_files branches
    assert check_enum_returns_clang.should_exclude("build/a.c", [], True) is True
    assert (
        check_enum_returns_clang.should_exclude("src/a.c", ["*.xyz", "*.c"], False)
        is True
    )
    assert check_enum_returns_clang.should_exclude("src/a.c", ["*.xyz"], False) is False
    assert check_enum_returns_clang.should_exclude("src/test_x.c", [], True) is True
    assert check_enum_returns_clang.should_exclude("tests/x.c", [], True) is True
    assert check_enum_returns_clang.should_exclude("src/ok.c", [], True) is False

    c_dir = tmp_path / "csrc"
    c_dir.mkdir()
    c_good = c_dir / "good.c"
    h_bad = c_dir / "bad.h"
    c_bad = c_dir / "bad.c"
    h_bad.write_text(
        "typedef enum cobol_serde_error { COBOL_SERDE_OK = 0 } cobol_serde_error_t;\n"
        "cobol_serde_error_t missing_nodiscard(void);\n"
        "cobol_serde_error_t missing_nodiscard(void);\n"
        "\n\n\n\n"
        "__attribute__((warn_unused_result)) cobol_serde_error_t has_attr(void);\n"
        "int wrong_ret(void);\n"
        "int cdd_cobol_str_to_pic_x(void);\n"
        "int test_skip(void);\n",
        encoding="utf-8",
    )
    c_bad.write_text(
        '#include "bad.h"\n'
        "int wrong_ret(void) { (void)has_attr(); (void)0; return 0; }\n"
        "cobol_serde_error_t missing_nodiscard(void) { return COBOL_SERDE_OK; }\n"
        "int main(void) { return 0; }\n",
        encoding="utf-8",
    )
    c_good.write_text(
        "typedef enum cobol_serde_error { COBOL_SERDE_OK = 0 } cobol_serde_error_t;\n"
        "static cobol_serde_error_t ok_fn(void) { return COBOL_SERDE_OK; }\n",
        encoding="utf-8",
    )
    gathered = check_enum_returns_clang.gather_files(
        [str(c_dir), str(c_good), str(tmp_path / "missing")], [], True
    )
    assert str(c_good) in gathered

    # build_parse_args with fake CompilationDatabase (.c and .h fallback + darwin sdk error + non-darwin)
    class _FakeCmd:
        """CompilationDatabase command stub."""

        def __init__(self, filename: str, arguments: list[str]) -> None:
            """Initialize command stub.

            Args:
                filename: Source filename.
                arguments: Compiler invocation vector.
            """
            self.filename = filename
            self.arguments = arguments

    class _FakeCompDb:
        """CompilationDatabase double returning synthetic compile commands."""

        def getCompileCommands(self, path: str) -> list[_FakeCmd]:
            """Return compile commands for ``path``.

            Args:
                path: Absolute target file path.

            Returns:
                List of synthetic compile commands (empty for headers).
            """
            if path.endswith(".h"):
                return []
            return [
                _FakeCmd(
                    path,
                    [
                        "cc",
                        "-c",
                        "-o",
                        "out.o",
                        "-I",
                        "/tmp",
                        "-DTEST=1",
                        "-std=c90",
                        "-Wall",
                        path,
                    ],
                )
            ]

    old_cwd = os.getcwd()
    os.chdir(REPO_ROOT)
    try:
        args_c = check_enum_returns_clang.build_parse_args(
            str(c_bad), ["-x", "c"], _FakeCompDb()
        )
        assert "-std=c90" in args_c
        args_h = check_enum_returns_clang.build_parse_args(
            str(h_bad), ["-x", "c"], _FakeCompDb()
        )
        assert "-x" in args_h and "-I" in args_h

        # Also cover missing probe file and empty compile commands
        class _EmptyCompDb:
            """CompilationDatabase double returning no commands."""

            def getCompileCommands(self, _path: str) -> list[_FakeCmd]:
                """Return empty command list.

                Args:
                    _path: Ignored file path.

                Returns:
                    Empty list.
                """
                return []

        os.chdir(tmp_path)
        check_enum_returns_clang.build_parse_args(
            str(h_bad), ["-x", "c"], _EmptyCompDb()
        )
        os.chdir(REPO_ROOT)

        # Simulate xcrun success and failure on darwin
        monkeypatch.setattr(sys, "platform", "darwin")
        monkeypatch.setattr(subprocess, "check_output", lambda *a, **kw: str(tmp_path))
        args_mac = check_enum_returns_clang.build_parse_args(
            str(c_good), ["-x", "c"], None
        )
        assert "-isysroot" in args_mac
        monkeypatch.setattr(
            subprocess,
            "check_output",
            lambda *a, **kw: (_ for _ in ()).throw(OSError("no xcrun")),
        )
        check_enum_returns_clang.build_parse_args(str(c_good), ["-x", "c"], None)
        monkeypatch.setattr(sys, "platform", "linux")
        check_enum_returns_clang.build_parse_args(str(c_good), ["-x", "c"], None)
        monkeypatch.undo()

        # check_file & main for check_enum_returns_clang (bad build-dir, fail, pass, __main__)
        monkeypatch.setattr(
            sys,
            "argv",
            ["check_enum_returns_clang.py", "-p", str(tmp_path / "no_db"), str(c_good)],
        )
        assert check_enum_returns_clang.main() == 1

        monkeypatch.setattr(
            sys,
            "argv",
            ["check_enum_returns_clang.py", str(h_bad), str(c_bad)],
        )
        assert check_enum_returns_clang.main() == 1

        monkeypatch.setattr(
            sys,
            "argv",
            [
                "check_enum_returns_clang.py",
                "-p",
                str(REPO_ROOT / "build"),
                str(c_good),
            ],
        )
        with pytest.raises(SystemExit) as exc1:
            runpy.run_path(
                str(SCRIPTS_DIR / "check_enum_returns_clang.py"), run_name="__main__"
            )
        assert exc1.value.code == 0

        # check_no_discard_void_clang (bad build-dir, fail on (void)has_attr(), pass, __main__)
        monkeypatch.setattr(
            sys,
            "argv",
            [
                "check_no_discard_void_clang.py",
                "-p",
                str(tmp_path / "no_db"),
                str(c_good),
            ],
        )
        assert check_no_discard_void_clang.main() == 1

        monkeypatch.setattr(
            sys,
            "argv",
            ["check_no_discard_void_clang.py", str(c_bad)],
        )
        assert check_no_discard_void_clang.main() == 1

        monkeypatch.setattr(
            sys,
            "argv",
            [
                "check_no_discard_void_clang.py",
                "-p",
                str(REPO_ROOT / "build"),
                str(c_good),
            ],
        )
        with pytest.raises(SystemExit) as exc2:
            runpy.run_path(
                str(SCRIPTS_DIR / "check_no_discard_void_clang.py"), run_name="__main__"
            )
        assert exc2.value.code == 0
    finally:
        os.chdir(old_cwd)

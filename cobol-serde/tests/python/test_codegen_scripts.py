"""
@file test_codegen_scripts.py
@module cobol_serde_py_tests
@brief Exhaustive branch-coverage unit test suite for ``free_to_fixed80.py``,
``doc_cobol_shim.py``, and ``header_to_cdd_ir.py``.
"""

from __future__ import annotations

import json
import os
import runpy
import sys
from pathlib import Path

import pytest

REPO_ROOT = Path(__file__).resolve().parent.parent.parent
SCRIPTS_DIR = REPO_ROOT / "scripts"
if str(SCRIPTS_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPTS_DIR))

import doc_cobol_shim
import free_to_fixed80
import header_to_cdd_ir


class _FakeDecl:
    """Minimal libclang declaration double for ``map_clang_type`` tests."""

    def __init__(self, spelling: str) -> None:
        """Initialize declaration spelling.

        Args:
            spelling: C declaration identifier name.
        """
        self.spelling = spelling


class _FakeType:
    """Minimal libclang Type double for exercising all ``map_clang_type`` branches."""

    def __init__(
        self,
        kind: object,
        *,
        element_count: int = 0,
        element_type: _FakeType | None = None,
        pointee: _FakeType | None = None,
        const: bool = False,
        canon: _FakeType | None = None,
        decl_name: str = "",
        size: int = 4,
    ) -> None:
        """Initialize fake libclang type attributes.

        Args:
            kind: ``clang.cindex.TypeKind`` member.
            element_count: Constant array element count.
            element_type: Array element type.
            pointee: Pointee type for pointer kinds.
            const: Const-qualification flag.
            canon: Canonical type override.
            decl_name: Underlying declaration spelling.
            size: Byte width returned by ``get_size()``.
        """
        self.kind = kind
        self.element_count = element_count
        self.element_type = element_type
        self._pointee = pointee
        self._const = const
        self._canon = canon
        self._decl = _FakeDecl(decl_name)
        self._size = size

    def get_pointee(self) -> _FakeType:
        """Return pointee type.

        Returns:
            Wrapped pointee ``_FakeType``.
        """
        assert self._pointee is not None
        return self._pointee

    def is_const_qualified(self) -> bool:
        """Return const qualification flag.

        Returns:
            ``True`` when const-qualified.
        """
        return self._const

    def get_canonical(self) -> _FakeType:
        """Return canonical type.

        Returns:
            Canonical ``_FakeType``.
        """
        return self._canon if self._canon is not None else self

    def get_declaration(self) -> _FakeDecl:
        """Return associated declaration stub.

        Returns:
            ``_FakeDecl`` carrying ``spelling``.
        """
        return self._decl

    def get_size(self) -> int:
        """Return byte size of this scalar type.

        Returns:
            Integer byte width.
        """
        return self._size


def test_free_to_fixed80_all_branches(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise wrapping, conversion, verification, CLI args, and ``__main__`` in ``free_to_fixed80.py``.

    Args:
        tmp_path: Temporary pytest directory fixture.
        monkeypatch: Pytest monkeypatch fixture.
    """
    assert free_to_fixed80.wrap_comment("   ") == ["      *"]
    wrapped = free_to_fixed80.wrap_comment("word " * 25)
    assert len(wrapped) >= 2 and all(len(line) <= 72 for line in wrapped)

    # wrap_code_line short and long with quoted strings and multi-token wrapping
    assert free_to_fixed80.wrap_code_line(7, "GOBACK.") == ["       GOBACK."]
    long_stmt = 'CALL "LONG-SUBPROGRAM" USING "hello world" ARG-ONE ARG-TWO ARG-THREE ARG-FOUR ARG-FIVE.'
    wrapped_code = free_to_fixed80.wrap_code_line(11, long_stmt)
    assert len(wrapped_code) >= 2 and all(len(line) <= 72 for line in wrapped_code)
    # Token starting right past max_col so `if line.strip():` is both False and True
    huge_tok = "A" * 70
    assert free_to_fixed80.wrap_code_line(11, huge_tok) == [" " * 15 + huge_tok]
    # Empty text edge case so trailing `if line.strip():` is False
    assert free_to_fixed80.wrap_code_line(11, " " * 70) == []

    # convert_lines covering blank, >>SOURCE FORMAT, *>, inline *> outside/inside quotes,
    # pure-comment after stripping, Area A, paragraph label, COPY, Area B
    src_lines = [
        ">>SOURCE FORMAT IS FREE\n",
        "\n",
        "*> top comment\n",
        "IDENTIFICATION DIVISION. *> inline after code\n",
        'DISPLAY "*> not comment" *> trailing doc\n',
        'COPY "a.cpy".\n',
        "MAIN-PARA.\n",
        "    GOBACK.\n",
        "   *> indented comment\n",
    ]
    fixed = free_to_fixed80.convert_lines(src_lines)
    assert any("MAIN-PARA." in ln for ln in fixed)
    # Also cover `if not code_part: continue` (code line that begins with inline *> inside loop)
    assert free_to_fixed80.convert_lines(['"a" *> c']) != []
    # Trigger `code_part == ""` via leading space-stripped line not starting with *> isn't possible;
    # instead cover `"x"` ending in quote with no *> and verify_fixed_file violations:
    bad_file = tmp_path / "bad.cbl"
    bad_file.write_text(
        "       " + "A" * 70 + "\n"
        "      *> free comment\n"
        "      ! bad indicator\n"
        "\n"
        "       GOBACK.\n",
        encoding="utf-8",
    )
    errs = free_to_fixed80.verify_fixed_file(str(bad_file))
    assert len(errs) == 3

    good_dir = tmp_path / "good_dir"
    good_dir.mkdir()
    good_file = good_dir / "ok.cbl"
    good_file.write_text("       GOBACK.\n", encoding="utf-8")
    (good_dir / "ignore.txt").write_text("ignored\n", encoding="utf-8")

    # CLI --verify on dir (pass) and file (fail)
    monkeypatch.setattr(sys, "argv", ["free_to_fixed80.py", "--verify", str(good_dir)])
    assert free_to_fixed80.main() == 0
    monkeypatch.setattr(sys, "argv", ["free_to_fixed80.py", "--verify", str(bad_file)])
    assert free_to_fixed80.main() == 1

    # CLI missing args -> argparse error (SystemExit 2)
    monkeypatch.setattr(sys, "argv", ["free_to_fixed80.py"])
    with pytest.raises(SystemExit) as exc_arg:
        free_to_fixed80.main()
    assert exc_arg.value.code == 2

    # CLI convert -i -o pass and post-verify fail
    in_free = tmp_path / "in.cbl"
    in_free.write_text(
        ">>SOURCE FORMAT IS FREE\nPROGRAM-ID. A.\nMAIN-P.\n    GOBACK.\n",
        encoding="utf-8",
    )
    out_fixed = tmp_path / "out" / "fixed.cbl"
    monkeypatch.setattr(
        sys, "argv", ["free_to_fixed80.py", "-i", str(in_free), "-o", str(out_fixed)]
    )
    assert free_to_fixed80.main() == 0

    in_overflow = tmp_path / "overflow.cbl"
    in_overflow.write_text("    " + "X" * 70 + "\n", encoding="utf-8")
    out_bad = tmp_path / "out" / "bad_fixed.cbl"
    monkeypatch.setattr(
        sys, "argv", ["free_to_fixed80.py", "-i", str(in_overflow), "-o", str(out_bad)]
    )
    assert free_to_fixed80.main() == 1

    # __main__ entrypoint
    monkeypatch.setattr(sys, "argv", ["free_to_fixed80.py", "--verify", str(good_file)])
    with pytest.raises(SystemExit) as exc_main:
        runpy.run_path(str(SCRIPTS_DIR / "free_to_fixed80.py"), run_name="__main__")
    assert exc_main.value.code == 0


def test_doc_cobol_shim_all_branches(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise 100% of branches in ``doc_cobol_shim.py``.

    Args:
        tmp_path: Temporary pytest directory fixture.
        monkeypatch: Pytest monkeypatch fixture.
    """
    ir_path = tmp_path / "ir.json"
    ir_path.write_text(
        json.dumps(
            {
                "nodes": [
                    {"name": ""},
                    {
                        "name": "empty_doc",
                        "doc": "",
                        "fields": [{"name": "a", "doc": ""}],
                    },
                    {
                        "name": "my_struct",
                        "doc": "@brief My struct doc.",
                        "fields": [{"name": "f1", "doc": "Field one doc."}],
                    },
                ]
            }
        ),
        encoding="utf-8",
    )
    sdocs, fdocs = doc_cobol_shim.load_ir_docs(ir_path)
    assert sdocs == {"my_struct": "@brief My struct doc."}
    assert fdocs == {"my_struct": {"f1": "Field one doc."}}

    assert (
        doc_cobol_shim.format_doxygen_brief("@brief Already")
        == "/** @brief Already */\n"
    )
    assert (
        doc_cobol_shim.format_doxygen_brief("Plain text", "  ")
        == "  /** @brief Plain text */\n"
    )
    assert doc_cobol_shim.prev_is_doc([]) is False
    assert doc_cobol_shim.prev_is_doc(["/** doc */\n", "\n"]) is True
    assert doc_cobol_shim.prev_is_doc(["int x;\n"]) is False

    # Exercise both undocumented (inject doc) and already-documented (skip inject) for every pattern
    hdr = (
        "/**\n"
        " * @file shim.h\n"
        " * @defgroup grp Group Title\n"
        " */\n"
        "#ifndef CDD_COBOL_SHIM_A\n"
        "#define CDD_COBOL_SHIM_A\n"
        "/** already */\n"
        "#define CDD_COBOL_SHIM_B\n"
        "typedef long long cdd_cob_i64;\n"
        "/** already */\n"
        "typedef long cdd_cob_i64;\n"
        "typedef unsigned long long cdd_cob_u64;\n"
        "/** already */\n"
        "typedef unsigned long cdd_cob_u64;\n"
        "int cdd_cobol_str_to_pic_x(const char *a, char *b, int c);\n"
        "/** already */\n"
        "int cdd_cobol_str_to_pic_x(const char *a, char *b, int c);\n"
        "struct my_struct {\n"
        "  int f1;\n"
        "  /** already */\n"
        "  int f2;\n"
        "};\n"
        "/** already */\n"
        "struct other_struct {\n"
        "  int x; /**< inline */\n"
        "};\n"
    )
    annotated = doc_cobol_shim.annotate_shim_header(hdr, sdocs, fdocs)
    assert "/** @brief My struct doc. */" in annotated
    assert "/** @brief Field one doc. */" in annotated
    assert "Header guard for generated shim (CDD_COBOL_SHIM_A)" in annotated

    hdr_path = tmp_path / "shim.h"
    hdr_path.write_text(hdr, encoding="utf-8")
    monkeypatch.setattr(
        sys,
        "argv",
        ["doc_cobol_shim.py", "--ir", str(ir_path), "--header", str(hdr_path)],
    )
    with pytest.raises(SystemExit) as exc:
        runpy.run_path(str(SCRIPTS_DIR / "doc_cobol_shim.py"), run_name="__main__")
    assert exc.value.code == 0


def test_header_to_cdd_ir_all_branches(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise 100% of branches in ``header_to_cdd_ir.py`` including real libclang extraction.

    Args:
        tmp_path: Temporary pytest directory fixture.
        monkeypatch: Pytest monkeypatch fixture.
    """
    from clang.cindex import TypeKind

    # configure_libclang branches: LIBCLANG_PATH file, LIBCLANG_PATH dir, and default miss loop
    fake_file = tmp_path / "libclang.dylib"
    fake_file.write_bytes(b"")
    called: list[tuple[str, str]] = []
    monkeypatch.setattr(
        header_to_cdd_ir.Config,
        "set_library_file",
        lambda p: called.append(("file", p)),
    )
    monkeypatch.setattr(
        header_to_cdd_ir.Config, "set_library_path", lambda p: called.append(("dir", p))
    )

    monkeypatch.setenv("LIBCLANG_PATH", str(fake_file))
    header_to_cdd_ir.configure_libclang()
    assert called[-1] == ("file", str(fake_file))

    monkeypatch.setenv("LIBCLANG_PATH", str(tmp_path))
    header_to_cdd_ir.configure_libclang()
    assert called[-1] == ("dir", str(tmp_path))

    monkeypatch.delenv("LIBCLANG_PATH", raising=False)
    monkeypatch.setattr(os.path, "isfile", lambda _p: False)
    monkeypatch.setattr(os.path, "isdir", lambda _p: False)
    header_to_cdd_ir.configure_libclang()
    monkeypatch.undo()

    # clean_doc branches
    assert header_to_cdd_ir.clean_doc(None) is None
    assert header_to_cdd_ir.clean_doc("/** */") is None
    assert header_to_cdd_ir.clean_doc("/**< field */\n/* line2 */") == "field\nline2"
    assert header_to_cdd_ir.clean_doc("/** brief\n * more\n */") == "brief\nmore"

    # extract_param_intents branches
    assert header_to_cdd_ir.extract_param_intents(None) == {}
    intents = header_to_cdd_ir.extract_param_intents(
        "@param[in] a @param[out] b @param[in,out] c"
    )
    assert intents == {"a": 1, "b": 2, "c": 3}

    # map_clang_type branches: constant array, pointer, const, enum (known/unknown),
    # record (known/opaque), long/ulong 4 vs 8 bytes, unknown kind
    arr_t = _FakeType(
        TypeKind.CONSTANTARRAY,
        element_count=8,
        element_type=_FakeType(TypeKind.INT, const=True),
    )
    assert header_to_cdd_ir.map_clang_type(arr_t, set(), set())["array_size"] == 8

    ptr_t = _FakeType(
        TypeKind.POINTER,
        pointee=_FakeType(TypeKind.ENUM, decl_name="my_e"),
    )
    assert (
        header_to_cdd_ir.map_clang_type(ptr_t, set(), {"my_e"})["kind"]
        == header_to_cdd_ir.KIND_ENUM_REF
    )
    assert (
        header_to_cdd_ir.map_clang_type(ptr_t, set(), set())["kind"]
        == header_to_cdd_ir.KIND_INT32
    )

    rec_known = _FakeType(TypeKind.RECORD, decl_name="my_s")
    assert (
        header_to_cdd_ir.map_clang_type(rec_known, {"my_s"}, set())["kind"]
        == header_to_cdd_ir.KIND_STRUCT_REF
    )
    assert (
        header_to_cdd_ir.map_clang_type(rec_known, set(), set())["kind"]
        == header_to_cdd_ir.KIND_OPAQUE_PTR
    )

    long8 = _FakeType(TypeKind.LONG, size=8)
    long4 = _FakeType(TypeKind.LONG, size=4)
    assert (
        header_to_cdd_ir.map_clang_type(long8, set(), set())["kind"]
        == header_to_cdd_ir.KIND_INT64
    )
    assert (
        header_to_cdd_ir.map_clang_type(long4, set(), set())["kind"]
        == header_to_cdd_ir.KIND_INT32
    )

    # Real libclang extraction on synthetic header covering duplicate/anonymous/external/opaque/fn cases
    ext_dir = tmp_path / "ext"
    ext_dir.mkdir()
    (ext_dir / "ext.h").write_text("struct ext_s { int e; };\n", encoding="utf-8")
    inc_dir = tmp_path / "inc"
    inc_dir.mkdir()
    hdr_file = inc_dir / "mini.h"
    hdr_file.write_text(
        '#include "../ext/ext.h"\n'
        "enum { ANON_E = 0 };\n"
        "enum __attribute__((packed)) my_e { E_ONE = 1 };\n"
        "struct opaque_s;\n"
        "struct opaque_s;\n"
        "struct anon_wrap { struct inner_s { int z; } in_f; int x; };\n"
        "typedef struct { int y; } anon_s;\n"
        "int other_fn(int a);\n"
        "/** @param[in] buf Data. */\n"
        "int cobol_serde_sample(const char *buf, int);\n"
        "int cobol_serde_sample(const char *buf, int);\n",
        encoding="utf-8",
    )
    # Also test duplicate enum & non-constant child directly via fake Index
    out_mini = tmp_path / "out" / "mini.json"
    monkeypatch.setattr(
        sys,
        "argv",
        [
            "header_to_cdd_ir.py",
            "-i",
            str(hdr_file),
            "-I",
            str(inc_dir),
            "-o",
            str(out_mini),
        ],
    )
    with pytest.raises(SystemExit) as exc_m:
        runpy.run_path(str(SCRIPTS_DIR / "header_to_cdd_ir.py"), run_name="__main__")
    assert exc_m.value.code == 0
    mini_ir = json.loads(out_mini.read_text(encoding="utf-8"))
    assert any(n["name"] == "cobol_serde_sample" for n in mini_ir["nodes"])

    # Exercise duplicate ENUM_DECL skip cleanly via synthetic translation unit
    from clang.cindex import CursorKind

    class _FakeLocFile:
        """Minimal libclang SourceLocation file stub."""

        def __init__(self, name: str) -> None:
            """Store filename.

            Args:
                name: Absolute path string.
            """
            self.name = name

    class _FakeLoc:
        """Minimal libclang SourceLocation stub."""

        def __init__(self, name: str | None) -> None:
            """Store optional file stub.

            Args:
                name: Optional path string.
            """
            self.file = _FakeLocFile(name) if name is not None else None

    class _FakeCur:
        """Minimal libclang Cursor stub."""

        def __init__(
            self,
            kind: object,
            spelling: str,
            loc_name: str | None,
            children: list[_FakeCur] | None = None,
            enum_value: int = 0,
        ) -> None:
            """Initialize cursor stub.

            Args:
                kind: CursorKind value.
                spelling: Cursor identifier name.
                loc_name: Optional source file path.
                children: Child cursor list.
                enum_value: Integer value for enum constants.
            """
            self.kind = kind
            self.spelling = spelling
            self.location = _FakeLoc(loc_name)
            self._children = children or []
            self.raw_comment = None
            self.enum_value = enum_value

        def is_definition(self) -> bool:
            """Report cursor as a definition.

            Returns:
                Always ``True``.
            """
            return True

        def get_children(self) -> list[_FakeCur]:
            """Return child cursors.

            Returns:
                List of child ``_FakeCur`` instances.
            """
            return self._children

    class _FakeTU:
        """Minimal TranslationUnit stub."""

        def __init__(self, cursor: _FakeCur) -> None:
            """Store root cursor.

            Args:
                cursor: Root TU cursor.
            """
            self.cursor = cursor

    class _FakeIndex:
        """Minimal libclang Index stub."""

        def __init__(self, tu: _FakeTU) -> None:
            """Store synthetic translation unit.

            Args:
                tu: Translation unit to return from ``parse``.
            """
            self._tu = tu

        def parse(self, _path: str, args: list[str] | None = None) -> _FakeTU:
            """Return synthetic translation unit.

            Args:
                _path: Ignored header path.
                args: Ignored compiler arguments.

            Returns:
                Stored ``_FakeTU``.
            """
            _ = args
            return self._tu

    f_hdr = str(hdr_file.resolve())
    e_const = _FakeCur(CursorKind.ENUM_CONSTANT_DECL, "A", f_hdr, enum_value=1)
    e_attr = _FakeCur(CursorKind.UNEXPOSED_ATTR, "", f_hdr)
    e1 = _FakeCur(CursorKind.ENUM_DECL, "dup_e", f_hdr, children=[e_const, e_attr])
    e2 = _FakeCur(CursorKind.ENUM_DECL, "dup_e", f_hdr, children=[])
    no_file = _FakeCur(CursorKind.TYPEDEF_DECL, "builtin", None)
    root_cur = _FakeCur(
        CursorKind.TRANSLATION_UNIT, "", f_hdr, children=[no_file, e1, e2]
    )
    monkeypatch.setattr(header_to_cdd_ir, "configure_libclang", lambda: None)
    monkeypatch.setattr(
        header_to_cdd_ir.Index,
        "create",
        staticmethod(lambda: _FakeIndex(_FakeTU(root_cur))),
    )
    synth_ir = header_to_cdd_ir.extract_ir(f_hdr, str(inc_dir))
    assert sum(1 for n in synth_ir["nodes"] if n["name"] == "dup_e") == 1

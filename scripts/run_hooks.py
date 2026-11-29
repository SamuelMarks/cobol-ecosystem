#!/usr/bin/env python3
"""Monorepo pre-commit quality-gate orchestrator for ``cobol-ecosystem``.

@file run_hooks.py
@module cobol_ecosystem_hooks
@brief Cross-platform monorepo pre-commit dispatcher enforcing repository
policy, Markdown/Python documentation coverage, multi-language formatting,
strict builds, static analysis/linting, full test execution, and 100% coverage
across ``cdd-cobol``, ``cobol-serde``, ``cobol-abstract-http``, and
``cobol-orm``.
"""

from __future__ import annotations

import argparse
import ast
import enum
import os
import pathlib
import py_compile
import re
import shutil
import subprocess
import sys
import tempfile
from collections.abc import Sequence


class MonorepoHookError(enum.IntEnum):
    """Single unified error enum for all monorepo pre-commit hook stages."""

    OK = 0
    POLICY_FAILED = 1
    MARKDOWN_DOCS_FAILED = 2
    PYTHON_DOCS_FAILED = 3
    FORMAT_FAILED = 4
    BUILD_FAILED = 5
    LINT_FAILED = 6
    TEST_FAILED = 7
    COVERAGE_FAILED = 8


VALID_STAGES: tuple[str, ...] = (
    "policy-and-docs",
    "format-check",
    "build",
    "lint",
    "test",
    "coverage",
)

ROOT_MARKDOWN_FILES: tuple[str, ...] = (
    "README.md",
    "ARCHITECTURE.md",
    "USAGE.md",
)

ROOT_CI_BADGE: str = (
    "[![CI & Release]"
    "(https://github.com/SamuelMarks/cobol-ecosystem/actions/workflows/ci.yml/badge.svg)]"
    "(https://github.com/SamuelMarks/cobol-ecosystem/actions/workflows/ci.yml)"
)

COBOL_SERDE_FIXED_TARGETS: tuple[str, ...] = (
    "generated/fixed",
    "copybooks/fixed",
    "cobol/fixed",
    "copybooks/era/cobol_serde_display_ca.cpy",
    "copybooks/era/cobol60",
    "copybooks/era/cobol61",
    "copybooks/era/cobol61x",
    "copybooks/era/cobol65",
    "copybooks/era/cobol68",
    "copybooks/era/cobol74",
    "copybooks/era/cobol85",
    "copybooks/era/cobol2002",
    "tests/cobol/test_e2e_fixed.cbl",
    "examples/fixed",
)

COBOL_ORM_FIXED_TARGETS: tuple[str, ...] = (
    "generated/fixed",
    "copybooks/fixed",
    "cobol/fixed",
    "copybooks/era",
    "cobol/era/cobol60",
    "cobol/era/cobol61",
    "cobol/era/cobol61x",
    "cobol/era/cobol65",
    "cobol/era/cobol68",
    "cobol/era/cobol74",
    "cobol/era/cobol85",
    "cobol/era/cobol2002",
    "tests/cobol/test_e2e_fixed.cbl",
    "examples/fixed",
)

PROHIBITED_PUSH_TOKEN: str = "git" + " push"


def default_repo_root() -> pathlib.Path:
    """Return the resolved root directory of the ``cobol-ecosystem`` monorepo.

    Returns:
        Resolved ``pathlib.Path`` pointing to the monorepo root.

    """
    return pathlib.Path(__file__).resolve().parent.parent


def sanitized_env(extra: dict[str, str] | None = None) -> dict[str, str]:
    """Return a clean subprocess environment without hook-injected git overrides.

    Args:
        extra: Optional mapping of additional environment variables to merge.

    Returns:
        Sanitized environment dictionary safe for nested ``git`` and ``cmake`` calls.

    """
    env = dict(os.environ)
    for key in ("GIT_DIR", "GIT_INDEX_FILE", "GIT_WORK_TREE", "GIT_OBJECT_DIRECTORY"):
        env.pop(key, None)
    if extra:
        env.update(extra)
    return env


def exec_step(
    cmd: Sequence[str],
    cwd: pathlib.Path,
    env: dict[str, str] | None = None,
) -> int:
    """Execute a subprocess command and return its integer exit code.

    Args:
        cmd: Command argv sequence to execute.
        cwd: Working directory for the child process.
        env: Optional explicit environment dictionary override.

    Returns:
        Subprocess exit status code (``0`` on success).

    """
    proc = subprocess.run(
        list(cmd),
        cwd=str(cwd),
        env=sanitized_env() if env is None else env,
        check=False,
    )
    return proc.returncode


def resolve_upstream_dir(
    root: pathlib.Path,
    env_var: str,
    repo_name: str,
    marker: str = "CMakeLists.txt",
) -> pathlib.Path | None:
    """Locate an upstream C89 sibling repository checkout if present locally.

    Searches in priority order: ``env_var``, ``<root>/<repo_name>``, and
    ``<root>/../<repo_name>``.

    Args:
        root: Monorepo root directory.
        env_var: Environment variable name carrying an explicit path override.
        repo_name: Upstream directory name (e.g. ``c-abstract-http``).
        marker: Relative file or directory expected inside a valid checkout.

    Returns:
        Resolved ``pathlib.Path`` when found, otherwise ``None``.

    """
    candidates: list[pathlib.Path] = []
    env_val = os.environ.get(env_var, "").strip()
    if env_val:
        candidates.append(pathlib.Path(env_val))
    candidates.append(root / repo_name)
    candidates.append(root.parent / repo_name)
    for cand in candidates:
        if (cand / marker).exists():
            return cand.resolve()
    return None


def resolve_cdd_c_bin(root: pathlib.Path) -> pathlib.Path | None:
    """Locate a compiled ``cdd-c`` executable binary if available.

    Args:
        root: Monorepo root directory.

    Returns:
        Resolved path to an executable ``cdd-c`` binary, or ``None`` if unavailable.

    """
    suffix = ".exe" if os.name == "nt" else ""
    candidates: list[pathlib.Path] = []
    for var in ("CDD_C_BIN", "COBOL_SERDE_CDD_C_BIN", "COBOL_ORM_CDD_C_BIN"):
        val = os.environ.get(var, "").strip()
        if val:
            candidates.append(pathlib.Path(val))
    candidates.append(root / "cdd-c" / "bin" / f"cdd-c{suffix}")
    candidates.append(root.parent / "cdd-c" / "bin" / f"cdd-c{suffix}")
    which_bin = shutil.which("cdd-c")
    if which_bin:
        candidates.append(pathlib.Path(which_bin))
    for cand in candidates:
        if cand.is_file() and os.access(cand, os.X_OK):
            return cand.resolve()
    return None


def upstream_env(root: pathlib.Path) -> dict[str, str]:
    """Build a sanitized environment populated with resolved upstream paths.

    Args:
        root: Monorepo root directory.

    Returns:
        Environment dictionary ready for subproject CMake and script invocations.

    """
    extra: dict[str, str] = {}
    cah_dir = resolve_upstream_dir(
        root, "C_ABSTRACT_HTTP_SOURCE_DIR", "c-abstract-http"
    )
    if cah_dir is not None:
        extra["C_ABSTRACT_HTTP_SOURCE_DIR"] = str(cah_dir)
    corm_dir = resolve_upstream_dir(root, "COBOL_ORM_C_ORM_DIR", "c-orm")
    if corm_dir is not None:
        extra["COBOL_ORM_C_ORM_DIR"] = str(corm_dir)
    cdd_dir = resolve_upstream_dir(root, "COBOL_SERDE_CDD_C_DIR", "cdd-c")
    if cdd_dir is not None:
        extra["COBOL_SERDE_CDD_C_DIR"] = str(cdd_dir)
        extra["CDD_C_SOURCE_DIR"] = str(cdd_dir)
    cdd_bin = resolve_cdd_c_bin(root)
    if cdd_bin is not None:
        extra["CDD_C_BIN"] = str(cdd_bin)
        extra["COBOL_SERDE_CDD_C_BIN"] = str(cdd_bin)
        extra["COBOL_ORM_CDD_C_BIN"] = str(cdd_bin)
    return sanitized_env(extra)


def gh_slug(text: str) -> str:
    """Compute a GitHub-compatible Markdown heading anchor slug.

    Args:
        text: Raw Markdown heading text without leading ``#`` markers.

    Returns:
        Lowercase hyphenated GitHub heading slug.

    """
    cleaned = re.sub(r"`", "", text.strip())
    cleaned = re.sub(r"\[([^\]]+)\]\([^\)]+\)", r"\1", cleaned).lower()
    cleaned = re.sub(r"[^\w\s-]", "", cleaned)
    return re.sub(r" ", "-", cleaned)


def check_root_markdown(root: pathlib.Path) -> MonorepoHookError:
    """Verify root Markdown links, anchors, fences, and the CI & Release badge.

    Args:
        root: Monorepo root directory.

    Returns:
        ``MonorepoHookError.OK`` on pass, else ``MARKDOWN_DOCS_FAILED``.

    """
    errors: list[str] = []
    for fname in ROOT_MARKDOWN_FILES:
        fpath = root / fname
        if not fpath.is_file():
            errors.append(f"{fname}: missing root documentation file")
            continue
        content = fpath.read_text(encoding="utf-8")
        if fname == "README.md" and ROOT_CI_BADGE not in content:
            errors.append(f"{fname}: missing CI & Release workflow badge")
        lines = content.splitlines()
        slugs: set[str] = set()
        in_code = False
        for line in lines:
            if line.strip().startswith("```"):
                in_code = not in_code
                continue
            if not in_code:
                heading = re.match(r"^#{1,6}\s+(.+)$", line)
                if heading:
                    slugs.add(gh_slug(heading.group(1)))
        if in_code:
            errors.append(f"{fname}: unclosed fenced code block")
        in_code = False
        for idx, line in enumerate(lines, 1):
            if line.strip().startswith("```"):
                in_code = not in_code
                continue
            if in_code:
                continue
            for match in re.finditer(r"!?\[([^\]]*)\]\(([^)]+)\)", line):
                target = match.group(2).strip()
                if target.startswith(("http://", "https://", "mailto:")):
                    continue
                if target.startswith("#"):
                    if target[1:] not in slugs:
                        errors.append(f"{fname}:{idx}: broken anchor {target}")
                else:
                    path_part = target.partition("#")[0]
                    if not (root / path_part).exists():
                        errors.append(f"{fname}:{idx}: missing path {target}")
    if errors:
        for err in errors:
            print(f"[MD-DOC] ERROR: {err}", file=sys.stderr)
        return MonorepoHookError.MARKDOWN_DOCS_FAILED
    print("[MD-DOC] OK: Root Markdown documentation links and anchors verified.")
    return MonorepoHookError.OK


def check_git_policy(root: pathlib.Path) -> MonorepoHookError:
    """Enforce zero prohibited remote push invocations across root automation.

    Args:
        root: Monorepo root directory.

    Returns:
        ``MonorepoHookError.OK`` when compliant, else ``POLICY_FAILED``.

    """
    scan_targets: list[pathlib.Path] = []
    for rel in (".pre-commit-config.yaml", ".github/workflows", "scripts"):
        cand = root / rel
        if cand.is_file():
            scan_targets.append(cand)
        elif cand.is_dir():
            for child in sorted(cand.rglob("*")):
                if child.is_file() and "__pycache__" not in child.parts:
                    scan_targets.append(child)
    violations: list[str] = []
    for path in scan_targets:
        text = path.read_text(encoding="utf-8", errors="ignore")
        for lineno, line in enumerate(text.splitlines(), 1):
            if PROHIBITED_PUSH_TOKEN in line and "prohibit" not in line.lower():
                rel_p = path.relative_to(root).as_posix()
                violations.append(f"{rel_p}:{lineno}: prohibited push command")
    if violations:
        for item in violations:
            print(f"[POLICY] ERROR: {item}", file=sys.stderr)
        return MonorepoHookError.POLICY_FAILED
    print("[POLICY] OK: Git remote push policy verified.")
    return MonorepoHookError.OK


def _extract_param_names(node: ast.FunctionDef | ast.AsyncFunctionDef) -> list[str]:
    """Return formal parameter names excluding ``self`` and ``cls``.

    Args:
        node: Parsed Python AST function definition node.

    Returns:
        Ordered list of parameter identifiers requiring docstring entries.

    """
    raw_args: list[ast.arg] = (
        list(node.args.posonlyargs) + list(node.args.args) + list(node.args.kwonlyargs)
    )
    if node.args.vararg is not None:
        raw_args.append(node.args.vararg)
    if node.args.kwarg is not None:
        raw_args.append(node.args.kwarg)
    return [arg.arg for arg in raw_args if arg.arg not in ("self", "cls")]


def _param_documented(docstring: str, param: str) -> bool:
    """Check whether ``param`` is explicitly documented inside ``docstring``.

    Args:
        docstring: Function or method docstring body.
        param: Parameter identifier to search for.

    Returns:
        ``True`` if ``param`` appears in an ``Args:`` entry or Sphinx/Doxygen tag.

    """
    escaped = re.escape(param)
    patterns = (
        rf"(?m)^[ \t]*\*{{0,2}}{escaped}[ \t]*(?:\([^)]*\))?[ \t]*:",
        rf":param[ \t]+{escaped}\b",
        rf"@param(?:\[[a-z,]+\])?[ \t]+{escaped}\b",
    )
    return any(re.search(pat, docstring) is not None for pat in patterns)


def check_root_python_docs(root: pathlib.Path) -> MonorepoHookError:
    """Audit 100.00% docstring coverage and syntax on root Python scripts and tests.

    Args:
        root: Monorepo root directory.

    Returns:
        ``MonorepoHookError.OK`` when 100% documented and compilable, else
        ``PYTHON_DOCS_FAILED``.

    """
    py_files: list[pathlib.Path] = []
    for sub in ("scripts", "tests/python"):
        base = root / sub
        if base.is_dir():
            py_files.extend(
                p for p in sorted(base.rglob("*.py")) if "__pycache__" not in p.parts
            )
    errors: list[str] = []
    for py_path in py_files:
        rel = py_path.relative_to(root).as_posix()
        try:
            py_compile.compile(str(py_path), doraise=True)
            tree = ast.parse(py_path.read_text(encoding="utf-8"), filename=rel)
        except (py_compile.PyCompileError, SyntaxError, OSError) as exc:
            errors.append(f"{rel}:1: compile/parse error ({exc})")
            continue
        mod_doc = ast.get_docstring(tree) or ""
        if not mod_doc.strip():
            errors.append(f"{rel}:1: missing module docstring")
        for node in ast.walk(tree):
            if isinstance(node, ast.ClassDef):
                if not (ast.get_docstring(node) or "").strip():
                    errors.append(
                        f"{rel}:{node.lineno}: undocumented class '{node.name}'"
                    )
            elif isinstance(node, (ast.FunctionDef, ast.AsyncFunctionDef)):
                fdoc = ast.get_docstring(node) or ""
                if not fdoc.strip():
                    errors.append(
                        f"{rel}:{node.lineno}: undocumented function '{node.name}'"
                    )
                for pname in _extract_param_names(node):
                    if not (fdoc and _param_documented(fdoc, pname)):
                        errors.append(
                            f"{rel}:{node.lineno}: undocumented arg '{pname}' in '{node.name}'"
                        )
    if errors:
        for err in errors:
            print(f"[ROOT-PY-DOC] ERROR: {err}", file=sys.stderr)
        return MonorepoHookError.PYTHON_DOCS_FAILED
    print(
        f"[ROOT-PY-DOC] PASS: 100.00% Python doc coverage across {len(py_files)} file(s)."
    )
    return MonorepoHookError.OK


def stage_policy_and_docs(root: pathlib.Path) -> MonorepoHookError:
    """Run root git policy, Markdown link/anchor, Python doc, and mypy checks.

    Args:
        root: Monorepo root directory.

    Returns:
        ``MonorepoHookError.OK`` on pass, or the specific failing error code.

    """
    policy_rc = check_git_policy(root)
    if policy_rc != MonorepoHookError.OK:
        return policy_rc
    md_rc = check_root_markdown(root)
    if md_rc != MonorepoHookError.OK:
        return md_rc
    py_rc = check_root_python_docs(root)
    if py_rc != MonorepoHookError.OK:
        return py_rc
    mypy_bin = shutil.which("mypy")
    if mypy_bin and (root / "scripts").is_dir():
        targets = ["scripts"]
        if (root / "tests" / "python").is_dir():
            targets.append("tests/python")
        if (
            exec_step(
                [mypy_bin, "--strict", "--ignore-missing-imports", *targets], root
            )
            != 0
        ):
            return MonorepoHookError.LINT_FAILED
    return MonorepoHookError.OK


def stage_format_check(root: pathlib.Path) -> MonorepoHookError:
    """Verify multi-language and fixed-80 COBOL formatting across all subprojects.

    Args:
        root: Monorepo root directory.

    Returns:
        ``MonorepoHookError.OK`` when all subprojects pass, else ``FORMAT_FAILED``.

    """
    env = upstream_env(root)
    steps: list[tuple[pathlib.Path, list[str]]] = [
        (root / "cdd-cobol", [sys.executable, "scripts/format-code.py", "--check"]),
        (root / "cobol-serde", [sys.executable, "scripts/format_code.py", "--check"]),
        (
            root / "cobol-serde",
            [
                sys.executable,
                "scripts/free_to_fixed80.py",
                "--verify",
                *COBOL_SERDE_FIXED_TARGETS,
            ],
        ),
        (
            root / "cobol-abstract-http",
            [sys.executable, "scripts/format-code.py", "--check"],
        ),
        (
            root / "cobol-orm",
            [
                sys.executable,
                "scripts/free_to_fixed80.py",
                "--verify",
                *COBOL_ORM_FIXED_TARGETS,
            ],
        ),
    ]
    for sub_cwd, cmd in steps:
        if exec_step(cmd, sub_cwd, env=env) != 0:
            return MonorepoHookError.FORMAT_FAILED
    return MonorepoHookError.OK


def _configure_and_build_cmake(
    sub_dir: pathlib.Path,
    extra_cmake_args: Sequence[str],
    jobs: int,
    env: dict[str, str],
) -> bool:
    """Configure (if unconfigured) and build a CMake subproject.

    Args:
        sub_dir: Subproject root directory containing ``CMakeLists.txt``.
        extra_cmake_args: Additional ``-D...`` flags passed to CMake configure.
        jobs: Parallel build worker count.
        env: Environment dictionary for CMake invocations.

    Returns:
        ``True`` if configure and build succeed, otherwise ``False``.

    """
    cmake = shutil.which("cmake")
    if not cmake:
        print("ERROR: cmake executable not found on PATH", file=sys.stderr)
        return False
    build_dir = sub_dir / "build"
    if (
        not (build_dir / "CMakeCache.txt").is_file()
        or not (build_dir / "compile_commands.json").is_file()
    ):
        cfg_cmd = [
            cmake,
            "-S",
            ".",
            "-B",
            "build",
            "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON",
            *extra_cmake_args,
        ]
        if exec_step(cfg_cmd, sub_dir, env=env) != 0:
            return False
    return (
        exec_step([cmake, "--build", "build", "--parallel", str(jobs)], sub_dir, env)
        == 0
    )


def stage_build(root: pathlib.Path, jobs: int = 4) -> MonorepoHookError:
    """Build all four monorepo subprojects under strict warning-as-error flags.

    Args:
        root: Monorepo root directory.
        jobs: Parallel build concurrency level.

    Returns:
        ``MonorepoHookError.OK`` when all builds succeed, else ``BUILD_FAILED``.

    """
    env = upstream_env(root)
    if exec_step(["make", "all"], root / "cdd-cobol", env=env) != 0:
        return MonorepoHookError.BUILD_FAILED

    serde_args: list[str] = []
    if "COBOL_SERDE_CDD_C_DIR" in env:
        serde_args.append(f"-DCOBOL_SERDE_CDD_C_DIR={env['COBOL_SERDE_CDD_C_DIR']}")
    if not _configure_and_build_cmake(root / "cobol-serde", serde_args, jobs, env):
        return MonorepoHookError.BUILD_FAILED

    cah_args = [
        "-DCOBOL_ABSTRACT_HTTP_BUILD_TESTING=ON",
        "-DCOBOL_ABSTRACT_HTTP_BUILD_CLI_TOOLS=ON",
        "-DCOBOL_ABSTRACT_HTTP_STRICT_LINT=ON",
    ]
    if "C_ABSTRACT_HTTP_SOURCE_DIR" in env:
        cah_args.append(
            f"-DC_ABSTRACT_HTTP_SOURCE_DIR={env['C_ABSTRACT_HTTP_SOURCE_DIR']}"
        )
    if not _configure_and_build_cmake(
        root / "cobol-abstract-http", cah_args, jobs, env
    ):
        return MonorepoHookError.BUILD_FAILED

    orm_args: list[str] = []
    if "COBOL_ORM_C_ORM_DIR" in env:
        orm_args.append(f"-DCOBOL_ORM_C_ORM_DIR={env['COBOL_ORM_C_ORM_DIR']}")
    if not _configure_and_build_cmake(root / "cobol-orm", orm_args, jobs, env):
        return MonorepoHookError.BUILD_FAILED

    return MonorepoHookError.OK


def _ensure_built(root: pathlib.Path, jobs: int) -> bool:
    """Ensure every subproject has compiled build artifacts and compile commands.

    Args:
        root: Monorepo root directory.
        jobs: Parallel build concurrency level if a build must be triggered.

    Returns:
        ``True`` when all build artifacts are present or built cleanly.

    """
    required = (
        root / "cdd-cobol" / "bin" / "cdd-doc-check",
        root / "cobol-serde" / "build" / "compile_commands.json",
        root / "cobol-abstract-http" / "build" / "compile_commands.json",
        root / "cobol-orm" / "build" / "compile_commands.json",
    )
    if all(p.is_file() for p in required):
        return True
    return stage_build(root, jobs=jobs) == MonorepoHookError.OK


def stage_lint(root: pathlib.Path, jobs: int = 4) -> MonorepoHookError:
    """Run static analysis, FFI drift, strong-typing, and 100% doc lints across all subprojects.

    Args:
        root: Monorepo root directory.
        jobs: Parallel build concurrency level if build artifacts must be initialized.

    Returns:
        ``MonorepoHookError.OK`` when all lint gates pass, else ``LINT_FAILED``.

    """
    if not _ensure_built(root, jobs):
        return MonorepoHookError.LINT_FAILED
    env = upstream_env(root)
    has_cppcheck = shutil.which("cppcheck") is not None
    has_cdd_bin = "CDD_C_BIN" in env
    has_cobc = shutil.which("cobc") is not None

    # 1. cdd-cobol full lint pipeline
    if exec_step(["bash", "scripts/run-lint.sh"], root / "cdd-cobol", env=env) != 0:
        return MonorepoHookError.LINT_FAILED

    # 2. cobol-serde static analysis, FFI drift, docs, typing & zero-panic lint
    serde_dir = root / "cobol-serde"
    serde_steps: list[list[str]] = []
    if has_cdd_bin:
        serde_steps.append(["./scripts/generate_bindings.sh", "--check"])
    if has_cppcheck:
        serde_steps.append(
            [
                "cppcheck",
                "--error-exitcode=1",
                "--enable=warning,performance,portability",
                "--std=c89",
                "--suppressions-list=.cppcheck",
                "-I",
                "include",
                "-I",
                "src",
                "-I",
                "src/generated",
                "include",
                "src",
            ]
        )
    serde_steps.extend(
        [
            [
                sys.executable,
                "scripts/check_enum_returns_clang.py",
                "-p",
                "build",
                "include",
                "src",
            ],
            [
                sys.executable,
                "scripts/check_no_discard_void_clang.py",
                "--no-default-exceptions",
                "-p",
                "build",
                "include",
                "src",
                "tests",
            ],
            [sys.executable, "scripts/check_c_docs.py"],
            [sys.executable, "scripts/check_py_docs.py"],
            ["build/bin/csrd-doc-check"],
            [
                sys.executable,
                "scripts/check_cobol_docs.py",
                "copybooks",
                "cobol",
                "generated",
                "tools",
                "tests/cobol",
                "examples",
            ],
            ["build/bin/csrd-type-check"],
            ["build/bin/csrd-lint"],
        ]
    )
    if shutil.which("mypy"):
        serde_steps.append(
            ["mypy", "--ignore-missing-imports", "scripts", "tests/python"]
        )
    for cmd in serde_steps:
        if exec_step(cmd, serde_dir, env=env) != 0:
            return MonorepoHookError.LINT_FAILED

    # 3. cobol-abstract-http syntax, FFI drift, lint & cppcheck
    cah_dir = root / "cobol-abstract-http"
    cah_steps: list[list[str]] = [
        [sys.executable, "scripts/run-hooks.py", "cobc-syntax"],
        [sys.executable, "scripts/run-hooks.py", "regen-ffi-check"],
        [sys.executable, "scripts/run-hooks.py", "lint"],
    ]
    if has_cppcheck:
        cpp_cmd = [
            "cppcheck",
            "--enable=warning,portability",
            "--std=c89",
            "--error-exitcode=1",
            "--inline-suppr",
            "--suppress=missingIncludeSystem",
            "--suppress=unusedFunction",
            "-UC_ABSTRACT_HTTP_IMPLEMENTATION",
            "-I",
            "include",
            "-I",
            "generated",
        ]
        if "C_ABSTRACT_HTTP_SOURCE_DIR" in env:
            cpp_cmd.extend(["-I", f"{env['C_ABSTRACT_HTTP_SOURCE_DIR']}/include"])
        cpp_cmd.extend(["src/ffi", "tools/cah_tool_io.c"])
        cah_steps.append(cpp_cmd)
    for cmd in cah_steps:
        if exec_step(cmd, cah_dir, env=env) != 0:
            return MonorepoHookError.LINT_FAILED
    if has_cdd_bin and (root / ".git").exists():
        if (
            exec_step(
                ["git", "diff", "--exit-code", "cobol-abstract-http/generated/"],
                root,
                env=env,
            )
            != 0
        ):
            return MonorepoHookError.LINT_FAILED

    # 4. cobol-orm FFI drift, cppcheck, libclang, docs & strict cobc syntax
    orm_dir = root / "cobol-orm"
    orm_steps: list[list[str]] = []
    if has_cdd_bin:
        orm_steps.append(["./scripts/generate_bindings.sh", "--check"])
    if has_cppcheck:
        orm_cpp = [
            "cppcheck",
            "--enable=warning,style,performance,portability",
            "--std=c89",
            "--error-exitcode=1",
            "--inline-suppr",
            "--suppress=missingIncludeSystem",
            "--suppress=unusedFunction",
            "-I",
            "include",
            "-I",
            "src",
        ]
        if "COBOL_ORM_C_ORM_DIR" in env:
            orm_cpp.extend(["-I", f"{env['COBOL_ORM_C_ORM_DIR']}/include"])
        orm_cpp.append("include")
        orm_cpp.extend(
            sorted(
                p.relative_to(orm_dir).as_posix()
                for p in orm_dir.glob("src/cobol_orm_*.c")
            )
        )
        orm_steps.append(orm_cpp)
    orm_steps.extend(
        [
            [
                sys.executable,
                "scripts/check_enum_returns_clang.py",
                "include",
                "src",
                "-p",
                "build",
            ],
            [
                sys.executable,
                "scripts/check_no_discard_void_clang.py",
                "include",
                "src",
                "-p",
                "build",
            ],
            [sys.executable, "scripts/generate_undercovered.py", "--doc"],
        ]
    )
    if has_cobc:
        free_examples = sorted(
            p.relative_to(orm_dir).as_posix()
            for p in orm_dir.glob("examples/free/*.cbl")
        )
        orm_steps.extend(
            [
                [
                    "cobc",
                    "-fsyntax-only",
                    "-free",
                    "-Wall",
                    "-Wextra",
                    "-Werror",
                    "-I",
                    "copybooks/free",
                    "-I",
                    "generated/free",
                    "cobol/free/cobol_orm_lib.cbl",
                    "tests/cobol/test_e2e_free.cbl",
                    *free_examples,
                ],
                [
                    "cobc",
                    "-fsyntax-only",
                    "-fixed",
                    "-std=ibm-strict",
                    "-Wall",
                    "-Wextra",
                    "-Werror",
                    "-I",
                    "copybooks/fixed",
                    "cobol/fixed/cobol_orm_lib.cbl",
                    "tests/cobol/test_e2e_fixed.cbl",
                    "examples/fixed/migrations_and_pool.cbl",
                    "examples/fixed/prepared_statements.cbl",
                    "examples/fixed/abstract_result_set.cbl",
                    "examples/fixed/copybook_batch_validation.cbl",
                    "examples/fixed/mainframe_codecs_and_commarea.cbl",
                ],
                [
                    "cobc",
                    "-fsyntax-only",
                    "-fixed",
                    "-std=mf-strict",
                    "-Wall",
                    "-Wextra",
                    "-Werror",
                    "-I",
                    "copybooks/fixed",
                    "cobol/fixed/cobol_orm_lib.cbl",
                    "tests/cobol/test_e2e_fixed.cbl",
                    "examples/fixed/quickstart_crud.cbl",
                    "examples/fixed/banking_ledger.cbl",
                    "examples/fixed/query_builder_demo.cbl",
                ],
            ]
        )
    for cmd in orm_steps:
        if exec_step(cmd, orm_dir, env=env) != 0:
            return MonorepoHookError.LINT_FAILED

    return MonorepoHookError.OK


def _run_root_python_tests(root: pathlib.Path, env: dict[str, str]) -> bool:
    """Execute root Python unit tests enforcing 100.00% line and branch coverage.

    Args:
        root: Monorepo root directory.
        env: Environment dictionary for subprocess execution.

    Returns:
        ``True`` if tests pass with 100.00% coverage, otherwise ``False``.

    """
    if env.get("COBOL_ECOSYSTEM_SKIP_NESTED_PYCOV") == "1":
        return True
    tests_dir = root / "tests" / "python"
    if not tests_dir.is_dir():
        return True
    with tempfile.TemporaryDirectory() as tmp_dir:
        cov_file = str(pathlib.Path(tmp_dir) / ".coverage")
        py_env = dict(env)
        py_env["COVERAGE_FILE"] = cov_file
        py_env["COBOL_ECOSYSTEM_SKIP_NESTED_PYCOV"] = "1"
        run_cmd = [
            sys.executable,
            "-m",
            "coverage",
            "run",
            "--branch",
            "--source=scripts",
            "-m",
            "pytest",
            "-q",
            "tests/python",
        ]
        if exec_step(run_cmd, root, env=py_env) != 0:
            return False
        rep_cmd = [
            sys.executable,
            "-m",
            "coverage",
            "report",
            "--fail-under=100",
            "--show-missing",
        ]
        return exec_step(rep_cmd, root, env=py_env) == 0


def stage_test(root: pathlib.Path, jobs: int = 4) -> MonorepoHookError:
    """Execute all root and subproject test suites across C89, COBOL, and Python.

    Args:
        root: Monorepo root directory.
        jobs: Parallel build/test concurrency level.

    Returns:
        ``MonorepoHookError.OK`` when all test suites pass, else ``TEST_FAILED``.

    """
    if not _ensure_built(root, jobs):
        return MonorepoHookError.TEST_FAILED
    env = upstream_env(root)

    if not _run_root_python_tests(root, env):
        return MonorepoHookError.TEST_FAILED

    steps: list[tuple[pathlib.Path, list[str]]] = [
        (root / "cdd-cobol", ["make", "test"]),
        (
            root / "cobol-serde",
            ["ctest", "--test-dir", "build", "--output-on-failure"],
        ),
        (root / "cobol-serde", [sys.executable, "-m", "pytest", "-q", "tests/python"]),
        (
            root / "cobol-abstract-http",
            [sys.executable, "scripts/run-hooks.py", "test"],
        ),
        (
            root / "cobol-orm",
            ["ctest", "--test-dir", "build", "--output-on-failure"],
        ),
    ]
    for sub_cwd, cmd in steps:
        if exec_step(cmd, sub_cwd, env=env) != 0:
            return MonorepoHookError.TEST_FAILED
    return MonorepoHookError.OK


def stage_coverage(root: pathlib.Path, jobs: int = 4) -> MonorepoHookError:
    """Enforce 100.00% function, line, and branch test coverage across the ecosystem.

    Args:
        root: Monorepo root directory.
        jobs: Parallel build concurrency level.

    Returns:
        ``MonorepoHookError.OK`` when all 100% coverage gates pass, else
        ``COVERAGE_FAILED``.

    """
    env = upstream_env(root)
    if not _run_root_python_tests(root, env):
        return MonorepoHookError.COVERAGE_FAILED

    if exec_step(["make", "coverage"], root / "cdd-cobol", env=env) != 0:
        return MonorepoHookError.COVERAGE_FAILED
    if exec_step(["./scripts/run_coverage.sh"], root / "cobol-serde", env=env) != 0:
        return MonorepoHookError.COVERAGE_FAILED
    if (
        exec_step(
            [sys.executable, "scripts/run-hooks.py", "coverage"],
            root / "cobol-abstract-http",
            env=env,
        )
        != 0
    ):
        return MonorepoHookError.COVERAGE_FAILED

    orm_dir = root / "cobol-orm"
    orm_cfg = [
        "cmake",
        "-S",
        ".",
        "-B",
        "build-cov",
        "-DCOBOL_ORM_ENABLE_COVERAGE=ON",
    ]
    if "COBOL_ORM_C_ORM_DIR" in env:
        orm_cfg.append(f"-DCOBOL_ORM_C_ORM_DIR={env['COBOL_ORM_C_ORM_DIR']}")
    gcov_exec = (
        "xcrun llvm-cov gcov"
        if sys.platform == "darwin" and shutil.which("xcrun")
        else "gcov"
    )
    orm_cov_steps: list[list[str]] = [
        orm_cfg,
        [
            "cmake",
            "--build",
            "build-cov",
            "--parallel",
            str(jobs),
            "--target",
            "test_cobol_orm_c",
        ],
        [
            "ctest",
            "--test-dir",
            "build-cov",
            "-R",
            "c89_unit_and_oom_suite",
            "--output-on-failure",
        ],
        [
            "gcovr",
            "--gcov-executable",
            gcov_exec,
            "-r",
            ".",
            "--filter",
            r"src/.*\.c",
            "--txt-metric",
            "branch",
            "--print-summary",
            "--fail-under-line",
            "100",
            "--fail-under-branch",
            "100",
            "--fail-under-function",
            "100",
            "build-cov",
        ],
        [sys.executable, "scripts/check_cobol_coverage.py", "--build-dir", "build"],
    ]
    for cmd in orm_cov_steps:
        if exec_step(cmd, orm_dir, env=env) != 0:
            return MonorepoHookError.COVERAGE_FAILED

    return MonorepoHookError.OK


def dispatch_stage(stage: str, root: pathlib.Path, jobs: int) -> MonorepoHookError:
    """Dispatch a validated CLI stage name to its corresponding runner function.

    Args:
        stage: Hook stage identifier from ``VALID_STAGES``.
        root: Monorepo root directory.
        jobs: Parallel build/test concurrency level.

    Returns:
        Resulting ``MonorepoHookError`` status code.

    """
    if stage == "policy-and-docs":
        return stage_policy_and_docs(root)
    if stage == "format-check":
        return stage_format_check(root)
    if stage == "build":
        return stage_build(root, jobs=jobs)
    if stage == "lint":
        return stage_lint(root, jobs=jobs)
    if stage == "test":
        return stage_test(root, jobs=jobs)
    return stage_coverage(root, jobs=jobs)


def parse_args(argv: Sequence[str]) -> argparse.Namespace:
    """Parse CLI arguments for the monorepo hook runner.

    Args:
        argv: Command-line arguments excluding ``sys.argv[0]``.

    Returns:
        Parsed ``argparse.Namespace`` containing ``stage`` and ``jobs``.

    """
    parser = argparse.ArgumentParser(
        description="Monorepo pre-commit quality-gate runner for cobol-ecosystem."
    )
    parser.add_argument("stage", choices=VALID_STAGES, help="Hook stage to execute.")
    parser.add_argument(
        "-j",
        "--jobs",
        type=int,
        default=4,
        help="Parallel build/test job count (default: 4).",
    )
    return parser.parse_args(list(argv))


def main(argv: Sequence[str] | None = None) -> int:
    """CLI entry point returning ``0`` on success or non-zero ``MonorepoHookError``.

    Args:
        argv: Optional CLI argument sequence override.

    Returns:
        Integer process exit code.

    """
    args = parse_args(sys.argv[1:] if argv is None else argv)
    return int(dispatch_stage(args.stage, default_repo_root(), args.jobs))


if __name__ == "__main__":  # pragma: no cover
    sys.exit(main())

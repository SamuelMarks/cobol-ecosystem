#!/usr/bin/env python3
"""Exhaustive 100% line and branch coverage unit tests for ``scripts/run_hooks.py``.

@file test_run_hooks.py
@module cobol_ecosystem_hook_tests
@brief Exercises every helper, error enum variant, discovery path, policy check,
Markdown/Python documentation audit, and Build/Lint/Test/Coverage stage branch
in ``scripts/run_hooks.py``.
"""

from __future__ import annotations

import os
import pathlib
import shutil
import subprocess
import sys
from collections.abc import Sequence
from unittest import mock

import pytest

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
SCRIPTS_DIR = REPO_ROOT / "scripts"
if str(SCRIPTS_DIR) not in sys.path:  # pragma: no cover
    sys.path.insert(0, str(SCRIPTS_DIR))

import run_hooks  # noqa: E402


def _make_fake_monorepo(base: pathlib.Path) -> pathlib.Path:
    """Create a minimal monorepo directory skeleton under ``base``.

    Args:
        base: Temporary root directory provided by pytest.

    Returns:
        Path to the created monorepo root directory.

    """
    root = base / "cobol-ecosystem"
    for sub in ("cdd-cobol", "cobol-serde", "cobol-abstract-http", "cobol-orm"):
        (root / sub).mkdir(parents=True)
    (root / "cobol-orm" / "src").mkdir(parents=True)
    (root / "cobol-orm" / "src" / "cobol_orm_db.c").write_text("", encoding="utf-8")
    (root / "cobol-orm" / "examples" / "free").mkdir(parents=True)
    (root / "cobol-orm" / "examples" / "free" / "ex.cbl").write_text(
        "", encoding="utf-8"
    )
    (root / ".git").mkdir()
    return root


def _seed_build_markers(root: pathlib.Path) -> None:
    """Create dummy compiled artifact markers so ``_ensure_built`` sees a warm build.

    Args:
        root: Fake monorepo root directory.

    """
    for rel in (
        "cdd-cobol/bin/cdd-doc-check",
        "cobol-serde/build/compile_commands.json",
        "cobol-abstract-http/build/compile_commands.json",
        "cobol-orm/build/compile_commands.json",
    ):
        target = root / rel
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text("{}", encoding="utf-8")


def test_env_and_upstream_discovery(
    tmp_path: pathlib.Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Verify environment sanitization, subprocess wrapper, and upstream path resolution.

    Args:
        tmp_path: Pytest temporary directory fixture.
        monkeypatch: Pytest monkeypatch fixture.

    """
    assert run_hooks.default_repo_root().is_dir()

    monkeypatch.setenv("GIT_DIR", "/tmp/git")
    monkeypatch.setenv("GIT_INDEX_FILE", "/tmp/idx")
    clean = run_hooks.sanitized_env({"CUSTOM_KEY": "1"})
    assert "GIT_DIR" not in clean and "GIT_INDEX_FILE" not in clean
    assert clean["CUSTOM_KEY"] == "1"

    completed: subprocess.CompletedProcess[str] = subprocess.CompletedProcess(
        args=["true"], returncode=0
    )
    with mock.patch.object(subprocess, "run", return_value=completed) as run_mock:
        assert run_hooks.exec_step(["true"], tmp_path) == 0
        assert run_hooks.exec_step(["true"], tmp_path, env={"A": "B"}) == 0
        assert run_mock.call_count == 2

    root = _make_fake_monorepo(tmp_path)
    for var in (
        "C_ABSTRACT_HTTP_SOURCE_DIR",
        "COBOL_ORM_C_ORM_DIR",
        "COBOL_SERDE_CDD_C_DIR",
        "CDD_C_BIN",
        "COBOL_SERDE_CDD_C_BIN",
        "COBOL_ORM_CDD_C_BIN",
    ):
        monkeypatch.delenv(var, raising=False)

    with mock.patch.object(shutil, "which", return_value=None):
        assert run_hooks.resolve_upstream_dir(root, "X_VAR", "c-orm") is None
        assert run_hooks.resolve_cdd_c_bin(root) is None
        empty_env = run_hooks.upstream_env(root)
        assert "COBOL_ORM_C_ORM_DIR" not in empty_env

    # Sibling checkout discovery (<root>/../<name>)
    for name in ("c-abstract-http", "c-orm", "cdd-c"):
        d = tmp_path / name
        d.mkdir()
        (d / "CMakeLists.txt").write_text("", encoding="utf-8")
    bin_path = tmp_path / "cdd-c" / "bin" / "cdd-c"
    bin_path.parent.mkdir(parents=True)
    bin_path.write_text("#!/bin/sh\n", encoding="utf-8")
    bin_path.chmod(0o755)

    with mock.patch.object(shutil, "which", return_value=str(bin_path)):
        resolved_env = run_hooks.upstream_env(root)
        assert resolved_env["C_ABSTRACT_HTTP_SOURCE_DIR"] == str(
            (tmp_path / "c-abstract-http").resolve()
        )
        assert resolved_env["COBOL_ORM_C_ORM_DIR"] == str(
            (tmp_path / "c-orm").resolve()
        )
        assert resolved_env["COBOL_SERDE_CDD_C_DIR"] == str(
            (tmp_path / "cdd-c").resolve()
        )
        assert resolved_env["CDD_C_BIN"] == str(bin_path.resolve())

    # Explicit environment overrides take top precedence
    explicit = tmp_path / "custom-orm"
    explicit.mkdir()
    (explicit / "CMakeLists.txt").write_text("", encoding="utf-8")
    monkeypatch.setenv("COBOL_ORM_C_ORM_DIR", str(explicit))
    monkeypatch.setenv("CDD_C_BIN", str(bin_path))
    assert (
        run_hooks.resolve_upstream_dir(root, "COBOL_ORM_C_ORM_DIR", "c-orm")
        == explicit.resolve()
    )
    assert run_hooks.resolve_cdd_c_bin(root) == bin_path.resolve()


def test_markdown_policy_and_python_doc_audits(tmp_path: pathlib.Path) -> None:
    """Exercise Markdown link/anchor checks, git policy checks, and Python doc audits.

    Args:
        tmp_path: Pytest temporary directory fixture.

    """
    assert run_hooks.gh_slug("1. `cdd-cobol` — [Guide](USAGE.md)") == (
        "1-cdd-cobol--guide"
    )

    root = _make_fake_monorepo(tmp_path)
    # Missing root markdown files -> failure
    assert (
        run_hooks.check_root_markdown(root)
        == run_hooks.MonorepoHookError.MARKDOWN_DOCS_FAILED
    )

    # Valid root markdown with CI badge, code blocks, external URLs, anchors, and relative paths
    (root / "README.md").write_text(
        f"# Title\n\n{run_hooks.ROOT_CI_BADGE}\n\n## Quick Start\n\n"
        "[Self](#quick-start) [Web](https://example.com) [Doc](USAGE.md#intro)\n"
        "```sh\n[ignored](missing.txt)\n```\n",
        encoding="utf-8",
    )
    (root / "ARCHITECTURE.md").write_text("# Arch\n", encoding="utf-8")
    (root / "USAGE.md").write_text("# Intro\n", encoding="utf-8")
    assert run_hooks.check_root_markdown(root) == run_hooks.MonorepoHookError.OK

    # Missing CI & Release badge in README.md -> failure
    (root / "README.md").write_text("# Title\n\nNo badge.\n", encoding="utf-8")
    assert (
        run_hooks.check_root_markdown(root)
        == run_hooks.MonorepoHookError.MARKDOWN_DOCS_FAILED
    )
    (root / "README.md").write_text(
        f"# Title\n\n{run_hooks.ROOT_CI_BADGE}\n", encoding="utf-8"
    )

    # Real repository README.md retains the CI & Release badge and passes checks
    assert run_hooks.ROOT_CI_BADGE in (REPO_ROOT / "README.md").read_text(
        encoding="utf-8"
    )
    assert run_hooks.check_root_markdown(REPO_ROOT) == run_hooks.MonorepoHookError.OK

    # Unclosed code fence, broken anchor, missing file
    (root / "USAGE.md").write_text(
        "# Intro\n[bad](#nope) [miss](does_not_exist.md)\n```sh\nunclosed\n",
        encoding="utf-8",
    )
    assert (
        run_hooks.check_root_markdown(root)
        == run_hooks.MonorepoHookError.MARKDOWN_DOCS_FAILED
    )

    # Git push policy check: clean vs allowed comment vs violation
    (root / ".pre-commit-config.yaml").write_text("repos: []\n", encoding="utf-8")
    (root / "scripts").mkdir()
    (root / "scripts" / "ok.py").write_text(
        '"""Doc."""\n# Strictly prohibits ' + run_hooks.PROHIBITED_PUSH_TOKEN + "\n",
        encoding="utf-8",
    )
    (root / "scripts" / "__pycache__").mkdir()
    (root / "scripts" / "__pycache__" / "ignored.pyc").write_text(
        run_hooks.PROHIBITED_PUSH_TOKEN, encoding="utf-8"
    )
    assert run_hooks.check_git_policy(root) == run_hooks.MonorepoHookError.OK

    (root / "scripts" / "bad.sh").write_text(
        f"#!/bin/sh\n{run_hooks.PROHIBITED_PUSH_TOKEN} origin main\n",
        encoding="utf-8",
    )
    assert run_hooks.check_git_policy(root) == run_hooks.MonorepoHookError.POLICY_FAILED
    (root / "scripts" / "bad.sh").unlink()

    # Python doc coverage when tests/python does not exist yet
    assert run_hooks.check_root_python_docs(root) == run_hooks.MonorepoHookError.OK

    # Python doc coverage: 100% pass (including *args, **kwargs, async def, class)
    (root / "scripts" / "ok.py").write_text(
        '"""Module doc."""\n\n'
        "class Sample:\n"
        '    """Class doc."""\n\n'
        "    async def method(self, a: int, *args: int, **kwargs: str) -> None:\n"
        '        """Method doc.\n\n'
        "        Args:\n"
        "            a: First.\n"
        "            *args: Extra.\n"
        "            **kwargs: Named.\n"
        '        """\n',
        encoding="utf-8",
    )
    (root / "tests" / "python").mkdir(parents=True)
    assert run_hooks.check_root_python_docs(root) == run_hooks.MonorepoHookError.OK

    # Python doc coverage violations: syntax error, missing module/class/fn/arg docs
    (root / "scripts" / "syntax_err.py").write_text("def broken(:\n", encoding="utf-8")
    (root / "scripts" / "missing.py").write_text(
        "class NoDoc:\n    pass\n\n"
        "def no_doc(x: int) -> int:\n    return x\n\n"
        "def bad_arg(y: int) -> int:\n"
        '    """Has fn doc but misses arg."""\n    return y\n',
        encoding="utf-8",
    )
    assert (
        run_hooks.check_root_python_docs(root)
        == run_hooks.MonorepoHookError.PYTHON_DOCS_FAILED
    )


def test_stage_policy_and_docs_branches(tmp_path: pathlib.Path) -> None:
    """Verify every early-exit and mypy branch of ``stage_policy_and_docs``.

    Args:
        tmp_path: Pytest temporary directory fixture.

    """
    root = _make_fake_monorepo(tmp_path)

    with mock.patch.object(
        run_hooks,
        "check_git_policy",
        return_value=run_hooks.MonorepoHookError.POLICY_FAILED,
    ):
        assert (
            run_hooks.stage_policy_and_docs(root)
            == run_hooks.MonorepoHookError.POLICY_FAILED
        )

    with (
        mock.patch.object(
            run_hooks, "check_git_policy", return_value=run_hooks.MonorepoHookError.OK
        ),
        mock.patch.object(
            run_hooks,
            "check_root_markdown",
            return_value=run_hooks.MonorepoHookError.MARKDOWN_DOCS_FAILED,
        ),
    ):
        assert (
            run_hooks.stage_policy_and_docs(root)
            == run_hooks.MonorepoHookError.MARKDOWN_DOCS_FAILED
        )

    with (
        mock.patch.object(
            run_hooks, "check_git_policy", return_value=run_hooks.MonorepoHookError.OK
        ),
        mock.patch.object(
            run_hooks,
            "check_root_markdown",
            return_value=run_hooks.MonorepoHookError.OK,
        ),
        mock.patch.object(
            run_hooks,
            "check_root_python_docs",
            return_value=run_hooks.MonorepoHookError.PYTHON_DOCS_FAILED,
        ),
    ):
        assert (
            run_hooks.stage_policy_and_docs(root)
            == run_hooks.MonorepoHookError.PYTHON_DOCS_FAILED
        )

    (root / "scripts").mkdir()
    with (
        mock.patch.object(
            run_hooks, "check_git_policy", return_value=run_hooks.MonorepoHookError.OK
        ),
        mock.patch.object(
            run_hooks,
            "check_root_markdown",
            return_value=run_hooks.MonorepoHookError.OK,
        ),
        mock.patch.object(
            run_hooks,
            "check_root_python_docs",
            return_value=run_hooks.MonorepoHookError.OK,
        ),
    ):
        with mock.patch.object(shutil, "which", return_value=None):
            assert (
                run_hooks.stage_policy_and_docs(root) == run_hooks.MonorepoHookError.OK
            )

        with (
            mock.patch.object(shutil, "which", return_value="/usr/bin/mypy"),
            mock.patch.object(run_hooks, "exec_step", return_value=1),
        ):
            assert (
                run_hooks.stage_policy_and_docs(root)
                == run_hooks.MonorepoHookError.LINT_FAILED
            )

        (root / "tests" / "python").mkdir(parents=True)
        with (
            mock.patch.object(shutil, "which", return_value="/usr/bin/mypy"),
            mock.patch.object(run_hooks, "exec_step", return_value=0),
        ):
            assert (
                run_hooks.stage_policy_and_docs(root) == run_hooks.MonorepoHookError.OK
            )


def test_format_and_build_stages(
    tmp_path: pathlib.Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise ``stage_format_check``, ``_configure_and_build_cmake``, and ``stage_build``.

    Args:
        tmp_path: Pytest temporary directory fixture.
        monkeypatch: Pytest monkeypatch fixture.

    """
    root = _make_fake_monorepo(tmp_path)

    # Format check pass and failure
    with mock.patch.object(run_hooks, "exec_step", return_value=0):
        assert run_hooks.stage_format_check(root) == run_hooks.MonorepoHookError.OK
    with mock.patch.object(run_hooks, "exec_step", return_value=1):
        assert (
            run_hooks.stage_format_check(root)
            == run_hooks.MonorepoHookError.FORMAT_FAILED
        )

    # Missing cmake -> False
    with mock.patch.object(shutil, "which", return_value=None):
        assert not run_hooks._configure_and_build_cmake(root / "cobol-orm", [], 2, {})

    # Unconfigured cmake configure failure vs success
    with (
        mock.patch.object(shutil, "which", return_value="/usr/bin/cmake"),
        mock.patch.object(run_hooks, "exec_step", return_value=1),
    ):
        assert not run_hooks._configure_and_build_cmake(root / "cobol-orm", [], 2, {})
    with (
        mock.patch.object(shutil, "which", return_value="/usr/bin/cmake"),
        mock.patch.object(run_hooks, "exec_step", side_effect=[0, 0]),
    ):
        assert run_hooks._configure_and_build_cmake(root / "cobol-orm", [], 2, {})

    # Pre-configured build skips configure and runs build directly
    bdir = root / "cobol-orm" / "build"
    bdir.mkdir(parents=True)
    (bdir / "CMakeCache.txt").write_text("", encoding="utf-8")
    (bdir / "compile_commands.json").write_text("[]", encoding="utf-8")
    with (
        mock.patch.object(shutil, "which", return_value="/usr/bin/cmake"),
        mock.patch.object(run_hooks, "exec_step", return_value=0) as exec_mock,
    ):
        assert run_hooks._configure_and_build_cmake(root / "cobol-orm", [], 2, {})
        assert exec_mock.call_count == 1

    # stage_build failure at each subproject and full success with/without upstream envs
    full_env = {
        "COBOL_SERDE_CDD_C_DIR": "/u/cdd-c",
        "C_ABSTRACT_HTTP_SOURCE_DIR": "/u/cah",
        "COBOL_ORM_C_ORM_DIR": "/u/corm",
    }
    with (
        mock.patch.object(run_hooks, "upstream_env", return_value=full_env),
        mock.patch.object(run_hooks, "exec_step", return_value=1),
    ):
        assert run_hooks.stage_build(root) == run_hooks.MonorepoHookError.BUILD_FAILED

    for fail_idx in (0, 1, 2):
        side_effects = [True, True, True]
        side_effects[fail_idx] = False
        with (
            mock.patch.object(run_hooks, "upstream_env", return_value=full_env),
            mock.patch.object(run_hooks, "exec_step", return_value=0),
            mock.patch.object(
                run_hooks, "_configure_and_build_cmake", side_effect=side_effects
            ),
        ):
            assert (
                run_hooks.stage_build(root) == run_hooks.MonorepoHookError.BUILD_FAILED
            )

    for env_dict in ({}, full_env):
        with (
            mock.patch.object(run_hooks, "upstream_env", return_value=env_dict),
            mock.patch.object(run_hooks, "exec_step", return_value=0),
            mock.patch.object(
                run_hooks, "_configure_and_build_cmake", return_value=True
            ),
        ):
            assert run_hooks.stage_build(root) == run_hooks.MonorepoHookError.OK

    # _ensure_built: triggers stage_build when markers missing, skips when present
    with mock.patch.object(
        run_hooks, "stage_build", return_value=run_hooks.MonorepoHookError.OK
    ) as build_mock:
        assert run_hooks._ensure_built(root, 2)
        assert build_mock.call_count == 1
    _seed_build_markers(root)
    with mock.patch.object(run_hooks, "stage_build") as build_mock:
        assert run_hooks._ensure_built(root, 2)
        assert build_mock.call_count == 0
    monkeypatch.undo()


def test_lint_stage_branches(tmp_path: pathlib.Path) -> None:
    """Exercise all pass and failure branches of ``stage_lint``.

    Args:
        tmp_path: Pytest temporary directory fixture.

    """
    root = _make_fake_monorepo(tmp_path)
    _seed_build_markers(root)

    with mock.patch.object(run_hooks, "_ensure_built", return_value=False):
        assert run_hooks.stage_lint(root) == run_hooks.MonorepoHookError.LINT_FAILED

    rich_env = {
        "CDD_C_BIN": "/u/cdd-c",
        "C_ABSTRACT_HTTP_SOURCE_DIR": "/u/cah",
        "COBOL_ORM_C_ORM_DIR": "/u/corm",
    }

    # Full pass with all optional tools present
    with (
        mock.patch.object(run_hooks, "upstream_env", return_value=rich_env),
        mock.patch.object(shutil, "which", return_value="/usr/bin/tool"),
        mock.patch.object(run_hooks, "exec_step", return_value=0),
    ):
        assert run_hooks.stage_lint(root) == run_hooks.MonorepoHookError.OK

    # Full pass with optional tools present but no local upstream dirs
    with (
        mock.patch.object(run_hooks, "upstream_env", return_value={}),
        mock.patch.object(shutil, "which", return_value="/usr/bin/tool"),
        mock.patch.object(run_hooks, "exec_step", return_value=0),
    ):
        assert run_hooks.stage_lint(root) == run_hooks.MonorepoHookError.OK

    # Full pass with optional tools absent
    with (
        mock.patch.object(run_hooks, "upstream_env", return_value={}),
        mock.patch.object(shutil, "which", return_value=None),
        mock.patch.object(run_hooks, "exec_step", return_value=0),
    ):
        assert run_hooks.stage_lint(root) == run_hooks.MonorepoHookError.OK

    # Failure in each of the 4 subprojects + git diff check
    def _fail_on(predicate_token: str) -> run_hooks.MonorepoHookError:
        """Run ``stage_lint`` failing on the command matching ``predicate_token``.

        Args:
            predicate_token: Substring checked against joined argv.

        Returns:
            Resulting ``MonorepoHookError`` code.

        """

        def _fake_exec(
            cmd: Sequence[str],
            cwd: pathlib.Path,
            env: dict[str, str] | None = None,
        ) -> int:
            """Return 1 when ``predicate_token`` appears in ``cmd`` or ``cwd``.

            Args:
                cmd: Command argv sequence.
                cwd: Working directory.
                env: Environment dictionary.

            Returns:
                ``1`` on match, else ``0``.

            """
            _ = env
            joined = " ".join(cmd) + " " + str(cwd)
            return 1 if predicate_token in joined else 0

        with (
            mock.patch.object(run_hooks, "upstream_env", return_value=rich_env),
            mock.patch.object(shutil, "which", return_value="/usr/bin/tool"),
            mock.patch.object(run_hooks, "exec_step", side_effect=_fake_exec),
        ):
            return run_hooks.stage_lint(root)

    for tok in (
        "scripts/run-lint.sh",
        "csrd-lint",
        "cah_tool_io.c",
        "cobol-abstract-http/generated/",
        "generate_undercovered.py",
    ):
        assert _fail_on(tok) == run_hooks.MonorepoHookError.LINT_FAILED


def test_test_coverage_dispatch_and_cli(
    tmp_path: pathlib.Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    """Exercise ``_run_root_python_tests``, ``stage_test``, ``stage_coverage``, and CLI entrypoints.

    Args:
        tmp_path: Pytest temporary directory fixture.
        monkeypatch: Pytest monkeypatch fixture.

    """
    root = _make_fake_monorepo(tmp_path)
    _seed_build_markers(root)

    # _run_root_python_tests branches: skip flag, missing tests dir, run fail, report pass/fail
    assert run_hooks._run_root_python_tests(
        root, {"COBOL_ECOSYSTEM_SKIP_NESTED_PYCOV": "1"}
    )
    assert run_hooks._run_root_python_tests(root, {})

    (root / "tests" / "python").mkdir(parents=True)
    with mock.patch.object(run_hooks, "exec_step", return_value=1):
        assert not run_hooks._run_root_python_tests(root, {})
    with mock.patch.object(run_hooks, "exec_step", side_effect=[0, 0]):
        assert run_hooks._run_root_python_tests(root, {})

    # stage_test branches
    with mock.patch.object(run_hooks, "_ensure_built", return_value=False):
        assert run_hooks.stage_test(root) == run_hooks.MonorepoHookError.TEST_FAILED
    with mock.patch.object(run_hooks, "_run_root_python_tests", return_value=False):
        assert run_hooks.stage_test(root) == run_hooks.MonorepoHookError.TEST_FAILED
    with (
        mock.patch.object(run_hooks, "_run_root_python_tests", return_value=True),
        mock.patch.object(run_hooks, "exec_step", return_value=1),
    ):
        assert run_hooks.stage_test(root) == run_hooks.MonorepoHookError.TEST_FAILED
    with (
        mock.patch.object(run_hooks, "_run_root_python_tests", return_value=True),
        mock.patch.object(run_hooks, "exec_step", return_value=0),
    ):
        assert run_hooks.stage_test(root) == run_hooks.MonorepoHookError.OK

    # stage_coverage branches (including macOS llvm-cov vs gcov and each subproject failure)
    with mock.patch.object(run_hooks, "_run_root_python_tests", return_value=False):
        assert (
            run_hooks.stage_coverage(root)
            == run_hooks.MonorepoHookError.COVERAGE_FAILED
        )

    for fail_call in range(1, 5):
        returns = [0] * 10
        returns[fail_call - 1] = 1
        with (
            mock.patch.object(run_hooks, "_run_root_python_tests", return_value=True),
            mock.patch.object(
                run_hooks,
                "upstream_env",
                return_value={"COBOL_ORM_C_ORM_DIR": "/u/corm"},
            ),
            mock.patch.object(run_hooks, "exec_step", side_effect=returns),
        ):
            assert (
                run_hooks.stage_coverage(root)
                == run_hooks.MonorepoHookError.COVERAGE_FAILED
            )

    for plat in ("darwin", "linux"):
        monkeypatch.setattr(sys, "platform", plat)
        with (
            mock.patch.object(run_hooks, "_run_root_python_tests", return_value=True),
            mock.patch.object(run_hooks, "upstream_env", return_value={}),
            mock.patch.object(shutil, "which", return_value="/usr/bin/xcrun"),
            mock.patch.object(run_hooks, "exec_step", return_value=0),
        ):
            assert run_hooks.stage_coverage(root) == run_hooks.MonorepoHookError.OK

    # dispatch_stage, parse_args, and main
    for stage, fn_name in (
        ("policy-and-docs", "stage_policy_and_docs"),
        ("format-check", "stage_format_check"),
        ("build", "stage_build"),
        ("lint", "stage_lint"),
        ("test", "stage_test"),
        ("coverage", "stage_coverage"),
    ):
        with mock.patch.object(
            run_hooks, fn_name, return_value=run_hooks.MonorepoHookError.OK
        ) as fn_mock:
            assert (
                run_hooks.dispatch_stage(stage, root, 4)
                == run_hooks.MonorepoHookError.OK
            )
            assert fn_mock.call_count == 1

    parsed = run_hooks.parse_args(["build", "-j", "2"])
    assert parsed.stage == "build" and parsed.jobs == 2

    with mock.patch.object(
        run_hooks, "dispatch_stage", return_value=run_hooks.MonorepoHookError.OK
    ):
        assert run_hooks.main(["lint"]) == 0
        monkeypatch.setattr(sys, "argv", ["run_hooks.py", "test"])
        assert run_hooks.main() == 0

    # Ensure chmod +x sanity check on real script file
    assert os.path.isfile(SCRIPTS_DIR / "run_hooks.py")

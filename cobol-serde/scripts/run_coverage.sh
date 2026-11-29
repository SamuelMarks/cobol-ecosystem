#!/usr/bin/env bash
# @file run_coverage.sh
# @brief Unified C89 + 10-standard COBOL 100.00% function, line, and branch
#        test coverage instrumentation, ASan+UBSan memory safety verification,
#        and UNDERCOVERED.md generation gate.
set -euo pipefail

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$REPO_ROOT"

COV_BUILD_DIR="${COV_BUILD_DIR:-build-cov}"
ASAN_BUILD_DIR="${ASAN_BUILD_DIR:-build-asan}"
STD_BUILD_DIR="${STD_BUILD_DIR:-build}"
COBC="${COBC:-cobc}"
JOBS="${JOBS:-4}"
RUN_ASAN="${RUN_ASAN:-1}"

CMAKE_EXTRA_ARGS=()
if [ -n "${COBOL_SERDE_CDD_C_DIR:-}" ]; then
  CMAKE_EXTRA_ARGS+=("-DCOBOL_SERDE_CDD_C_DIR=${COBOL_SERDE_CDD_C_DIR}")
fi

if [ ! -x "$STD_BUILD_DIR/bin/csrd-doc-check" ]; then
  echo "[COV 0/6] Building standard tools in $STD_BUILD_DIR..."
  cmake -S . -B "$STD_BUILD_DIR" \
    -DCOBOL_SERDE_BUILD_TESTS=ON \
    -DCOBOL_SERDE_STRICT_LINT=ON \
    ${CMAKE_EXTRA_ARGS[@]+"${CMAKE_EXTRA_ARGS[@]}"}
  cmake --build "$STD_BUILD_DIR" -j"$JOBS"
fi

echo "[COV 1/6] Configuring & building coverage targets in $COV_BUILD_DIR..."
cmake -S . -B "$COV_BUILD_DIR" \
  -DCOBOL_SERDE_BUILD_TESTS=ON \
  -DCOBOL_SERDE_BUILD_FREE=ON \
  -DCOBOL_SERDE_BUILD_FIXED=ON \
  -DCOBOL_SERDE_ENABLE_COVERAGE=ON \
  -DCOBOL_SERDE_STRICT_LINT=ON \
  ${CMAKE_EXTRA_ARGS[@]+"${CMAKE_EXTRA_ARGS[@]}"}
cmake --build "$COV_BUILD_DIR" -j"$JOBS"

echo "[COV 2/6] Executing CTest suite for C89 gcov/llvm-cov coverage..."
find "$COV_BUILD_DIR" -name '*.gcda' -delete
ctest --test-dir "$COV_BUILD_DIR" --output-on-failure -j1

echo "[COV 3/6] Verifying 100.00% C89 function, line, and branch coverage..."
if command -v gcovr >/dev/null 2>&1; then
  GCOV_EXEC="gcov"
  if command -v xcrun >/dev/null 2>&1 && xcrun -f llvm-cov >/dev/null 2>&1; then
    WRAP_GCOV="$COV_BUILD_DIR/llvm-gcov.sh"
    printf '#!/usr/bin/env bash\nexec xcrun llvm-cov gcov "$@"\n' > "$WRAP_GCOV"
    chmod +x "$WRAP_GCOV"
    GCOV_EXEC="$WRAP_GCOV"
  fi
  gcovr -r . "$COV_BUILD_DIR/src/CMakeFiles/cobol_serde_c.dir" \
    --gcov-executable "$GCOV_EXEC" \
    --txt-metric branch \
    --print-summary \
    --fail-under-function 100 \
    --fail-under-line 100 \
    --fail-under-branch 100 \
    --json-summary "$COV_BUILD_DIR/c89-coverage.json"
else
  echo "[COV] ERROR: gcovr is required to verify 100.00% C89 coverage." >&2
  exit 1
fi

echo "[COV 4/6] Instrumenting & verifying 100.00% COBOL function/line/branch coverage..."
INST_SRC_DIR="$COV_BUILD_DIR/cobol-inst"
INST_OBJ_DIR="$COV_BUILD_DIR/inst-objs"
INST_BIN_DIR="$COV_BUILD_DIR/inst-bin"
rm -rf "$INST_SRC_DIR" "$INST_OBJ_DIR" "$INST_BIN_DIR" \
  "$COV_BUILD_DIR/cov-probes.tsv" "$COV_BUILD_DIR/cov-hits.bin"
mkdir -p "$INST_SRC_DIR" "$INST_OBJ_DIR" "$INST_BIN_DIR"

export CSRD_COV_PROBES_FILE="$REPO_ROOT/$COV_BUILD_DIR/cov-probes.tsv"
export CSRD_COV_DATA_FILE="$REPO_ROOT/$COV_BUILD_DIR/cov-hits.bin"

"$COV_BUILD_DIR/bin/csrd-inst" "$INST_SRC_DIR"

find_shlib() {
  local base_name="$1"
  local cand
  for cand in \
    "$REPO_ROOT/$COV_BUILD_DIR/src/lib${base_name}.dylib" \
    "$REPO_ROOT/$COV_BUILD_DIR/src/lib${base_name}.so" \
    "$REPO_ROOT/$COV_BUILD_DIR/src/${base_name}.dll" \
    "$REPO_ROOT/$COV_BUILD_DIR/lib${base_name}.dylib" \
    "$REPO_ROOT/$COV_BUILD_DIR/lib${base_name}.so"; do
    if [ -f "$cand" ]; then
      printf '%s\n' "$cand"
      return 0
    fi
  done
  return 1
}

FFI_SHLIB="$(find_shlib cobol_serde_ffi)"
SHLIB_DIR="$(dirname "$FFI_SHLIB")"

"$COBC" -c -static -free \
  -I copybooks/free -I generated/free \
  -o "$INST_OBJ_DIR/cobol_free_cobol_serde_lib.o" \
  "$INST_SRC_DIR/cobol_free_cobol_serde_lib.cbl"

"$COBC" -c -static -fixed \
  -I copybooks/fixed -I generated/fixed \
  -o "$INST_OBJ_DIR/cobol_fixed_cobol_serde_lib.o" \
  "$INST_SRC_DIR/cobol_fixed_cobol_serde_lib.cbl"

TOOL_INST_OBJS=()
for tname in CSRDDOCC CSRDTYPC CSRDLINT CSRDINST CSRDCOVR CSRDCOVC; do
  "$COBC" -c -static -free \
    -I copybooks/free \
    -o "$INST_OBJ_DIR/tools_${tname}.o" \
    "$INST_SRC_DIR/tools_${tname}.cbl"
  TOOL_INST_OBJS+=("$INST_OBJ_DIR/tools_${tname}.o")
done

LINK_BOTH_LIBS=()
if [ "$(uname -s)" = "Linux" ]; then
  LINK_BOTH_LIBS=(
    -Q "-Wl,--no-as-needed"
    -Q "$FFI_SHLIB"
    -Q "-Wl,--as-needed"
    -Q "-Wl,-rpath,$SHLIB_DIR"
    -Q "-Wl,--export-dynamic"
  )
else
  LINK_BOTH_LIBS=(
    "$FFI_SHLIB"
    -Q "-Wl,-rpath,$SHLIB_DIR"
  )
fi

"$COBC" -x -static -free \
  -I copybooks/free -I copybooks/era \
  -o "$INST_BIN_DIR/inst_e2e_free" \
  tests/cobol/test_e2e_free.cbl \
  "$INST_OBJ_DIR/cobol_free_cobol_serde_lib.o" \
  "$INST_OBJ_DIR/tools_CSRDCOVR.o" \
  "${LINK_BOTH_LIBS[@]}"
"$INST_BIN_DIR/inst_e2e_free"

"$COBC" -x -static -fixed \
  -I copybooks/fixed -I copybooks/era \
  -o "$INST_BIN_DIR/inst_e2e_fixed" \
  tests/cobol/test_e2e_fixed.cbl \
  "$INST_OBJ_DIR/cobol_fixed_cobol_serde_lib.o" \
  "$INST_OBJ_DIR/tools_CSRDCOVR.o" \
  "${LINK_BOTH_LIBS[@]}"
"$INST_BIN_DIR/inst_e2e_fixed"

"$COBC" -x -static -free \
  -I copybooks/free \
  -o "$INST_BIN_DIR/inst_TTOOLS" \
  tests/cobol/TTOOLS.cbl \
  "${TOOL_INST_OBJS[@]}" \
  "${LINK_BOTH_LIBS[@]}"
"$INST_BIN_DIR/inst_TTOOLS"
mkdir -p "$COV_BUILD_DIR/tmp-inst-arg"
"$INST_BIN_DIR/inst_TTOOLS" "$COV_BUILD_DIR/tmp-inst-arg"
rm -rf "$COV_BUILD_DIR/tmp-inst-arg" tools/csrd_tiny_fixture.cbl

"$COV_BUILD_DIR/bin/csrd-cov-check" | tee "$COV_BUILD_DIR/cobol-coverage.txt"
python3 scripts/check_cobol_coverage.py --build-dir "$COV_BUILD_DIR"

echo "[COV 5/6] Verifying 100.00% Python function, line, and branch coverage..."
PY_COV_DATA="$REPO_ROOT/$COV_BUILD_DIR/.py-coverage"
rm -f "$PY_COV_DATA" "$COV_BUILD_DIR/py-coverage.json"
python3 -m coverage run --branch --data-file "$PY_COV_DATA" \
  --source=scripts -m pytest -q tests/python
python3 -m coverage report --data-file "$PY_COV_DATA" \
  --show-missing --fail-under=100
python3 -m coverage json --data-file "$PY_COV_DATA" \
  -o "$COV_BUILD_DIR/py-coverage.json"

python3 scripts/generate_undercovered.py --cov-dir "$COV_BUILD_DIR"

if [ "$RUN_ASAN" = "1" ] && [[ "$(uname -s)" != MINGW* ]]; then
  echo "[COV 6/6] Verifying C89 memory safety under ASan+UBSan in $ASAN_BUILD_DIR..."
  cmake -S . -B "$ASAN_BUILD_DIR" \
    -DCOBOL_SERDE_BUILD_TESTS=ON \
    -DCOBOL_SERDE_BUILD_FREE=OFF \
    -DCOBOL_SERDE_BUILD_FIXED=OFF \
    -DCOBOL_SERDE_ENABLE_ASAN=ON \
    -DCOBOL_SERDE_STRICT_LINT=ON \
    ${CMAKE_EXTRA_ARGS[@]+"${CMAKE_EXTRA_ARGS[@]}"}
  cmake --build "$ASAN_BUILD_DIR" -j"$JOBS"
  ctest --test-dir "$ASAN_BUILD_DIR" -R "^test_" --output-on-failure
fi

echo "[COV] PASS: 100.00% C89, COBOL (10-Era + SDK/Tools), and Python coverage verified."

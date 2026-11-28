# Top-level convenience Makefile for cobol-serde
BUILD_DIR ?= build
JOBS      ?= 4

.PHONY: all regen-ffi regen-ffi-check build build-tools fmt fmt-check lint \
        doc-check type-check dialect-check test coverage shields check-all clean

all: build

regen-ffi:
	./scripts/generate_bindings.sh

regen-ffi-check:
	./scripts/generate_bindings.sh --check

build:
	cmake -S . -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR) -j$(JOBS)

build-tools: build

fmt:
	python3 scripts/format_code.py

fmt-check:
	python3 scripts/format_code.py --check

lint: build
	cppcheck --error-exitcode=1 --enable=warning,performance,portability --std=c89 \
		--suppressions-list=.cppcheck -I include -I src -I src/generated include src
	python3 scripts/check_enum_returns_clang.py -p $(BUILD_DIR) include src
	python3 scripts/check_no_discard_void_clang.py --no-default-exceptions -p $(BUILD_DIR) include src tests
	ruff check scripts tests/python
	mypy --ignore-missing-imports scripts tests/python
	$(BUILD_DIR)/bin/csrd-lint

doc-check: build
	python3 scripts/check_c_docs.py
	python3 scripts/check_py_docs.py
	$(BUILD_DIR)/bin/csrd-doc-check
	python3 scripts/check_cobol_docs.py copybooks cobol generated tools tests/cobol examples

type-check: build
	$(BUILD_DIR)/bin/csrd-type-check

dialect-check: build
	ctest --test-dir $(BUILD_DIR) --output-on-failure -R "cobol_era_|cobol_ibm_strict_syntax|cobol_mf_strict_syntax|cobol_ansi85_strict_syntax|cobol_iso2002_strict_syntax|cobol_iso2014_strict_syntax"

test: build
	ctest --test-dir $(BUILD_DIR) --output-on-failure
	python3 -m pytest -q tests/python

coverage:
	./scripts/run_coverage.sh

shields:
	python3 scripts/update_shields.py

check-all: regen-ffi-check fmt-check lint doc-check type-check test coverage shields

clean:
	rm -rf build build-cov build-asan build-shared docs/xml docs/html

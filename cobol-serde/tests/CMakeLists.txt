# C89 unit, ABI parity, multi-format serde, interop, shim & OOM fault-injection suites
macro(csrd_add_c_test TEST_TARGET SRC_REL)
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${SRC_REL}")
    add_executable(${TEST_TARGET} "${SRC_REL}")
    target_link_libraries(${TEST_TARGET} PRIVATE cobol_serde_c c_cdd)
    target_include_directories(${TEST_TARGET} PRIVATE
      "${PROJECT_SOURCE_DIR}/include"
      "${PROJECT_SOURCE_DIR}/src"
      "${PROJECT_SOURCE_DIR}/src/generated"
    )
    target_compile_options(${TEST_TARGET} PRIVATE ${COBOL_SERDE_STRICT_OPTIONS} ${COBOL_SERDE_INSTR_COMPILE_FLAGS})
    if(COBOL_SERDE_INSTR_LINK_FLAGS)
      target_link_options(${TEST_TARGET} PRIVATE ${COBOL_SERDE_INSTR_LINK_FLAGS})
    endif()
    add_test(NAME ${TEST_TARGET} COMMAND ${TEST_TARGET} WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
  endif()
endmacro()

csrd_add_c_test(test_abi_layout "c/test_abi_layout.c")
csrd_add_c_test(test_str_decimal_encoding "c/test_str_decimal_encoding.c")
csrd_add_c_test(test_json_dom_query_patch_schema "c/test_json_dom_query_patch_schema.c")
csrd_add_c_test(test_enum_serde "c/test_enum_serde.c")
csrd_add_c_test(test_record_json_form_serde "c/test_record_json_form_serde.c")
csrd_add_c_test(test_sql_serde "c/test_sql_serde.c")
csrd_add_c_test(test_interop_and_legacy "c/test_interop_and_legacy.c")
csrd_add_c_test(test_generated_shim "c/test_generated_shim.c")
csrd_add_c_test(test_tool_io "c/test_tool_io.c")
csrd_add_c_test(test_oom_fault_injection "c/test_oom_fault_injection.c")

if(GnuCOBOL_FOUND)
  set(_csrd_cobol_test_dir "${PROJECT_BINARY_DIR}/cobol_tests")
  file(MAKE_DIRECTORY "${_csrd_cobol_test_dir}")

  macro(csrd_add_cobol_test TEST_NAME SRC_FILE STD_FLAG FMT_FLAG WARN_FLAGS INC_DIR EXTRA_OBJ PASS_REGEX)
    if(EXISTS "${SRC_FILE}")
      set(_out_bin "${_csrd_cobol_test_dir}/${TEST_NAME}${CMAKE_EXECUTABLE_SUFFIX}")
      set(_cobc_args -x -static ${FMT_FLAG} ${WARN_FLAGS})
      if(NOT "${STD_FLAG}" STREQUAL "")
        list(APPEND _cobc_args ${STD_FLAG})
      endif()
      list(APPEND _cobc_args
        -I "${INC_DIR}"
        -I "${PROJECT_SOURCE_DIR}/copybooks/era"
        -o "${_out_bin}"
        "${SRC_FILE}"
      )
      set(_deps "${SRC_FILE}" cobol_serde_ffi)
      if(NOT "${EXTRA_OBJ}" STREQUAL "")
        list(APPEND _cobc_args "${EXTRA_OBJ}")
        list(APPEND _deps "${EXTRA_OBJ}")
      endif()
      if(APPLE)
        list(APPEND _cobc_args
          "$<TARGET_FILE:cobol_serde_ffi>"
          "-Q" "-Wl,-rpath,$<TARGET_FILE_DIR:cobol_serde_ffi>"
        )
      elseif(WIN32)
        list(APPEND _cobc_args
          "$<TARGET_LINKER_FILE:cobol_serde_ffi>"
        )
      else()
        list(APPEND _cobc_args
          "-Q" "-Wl,--no-as-needed"
          "-Q" "$<TARGET_FILE:cobol_serde_ffi>"
          "-Q" "-Wl,--as-needed"
          "-Q" "-Wl,-rpath,$<TARGET_FILE_DIR:cobol_serde_ffi>"
          "-Q" "-Wl,--export-dynamic"
        )
      endif()
      add_custom_command(
        OUTPUT "${_out_bin}"
        COMMAND "${GNUCOBOL_COBC_EXECUTABLE}" ${_cobc_args}
        DEPENDS ${_deps}
        COMMENT "Building COBOL test ${TEST_NAME}"
      )
      add_custom_target("build_${TEST_NAME}" ALL DEPENDS "${_out_bin}")
      add_test(NAME "${TEST_NAME}" COMMAND "${_out_bin}" WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
      if(NOT "${PASS_REGEX}" STREQUAL "")
        set_tests_properties("${TEST_NAME}" PROPERTIES PASS_REGULAR_EXPRESSION "${PASS_REGEX}")
      endif()
    endif()
  endmacro()

  set(_cobc_warn_strict -Wall -Wextra -Werror)
  set(_cobc_warn_pre85 -Wall -Werror)

  # Generated ABI layout verification suites
  if(COBOL_SERDE_BUILD_FREE)
    csrd_add_cobol_test(cobol_abi_layout_free
      "${PROJECT_SOURCE_DIR}/generated/free/cobol_serde_test.cbl"
      "" "-free" "${_cobc_warn_strict}" "${PROJECT_SOURCE_DIR}/generated/free" "" "")
  endif()
  if(COBOL_SERDE_BUILD_FIXED)
    csrd_add_cobol_test(cobol_abi_layout_fixed
      "${PROJECT_SOURCE_DIR}/generated/fixed/cobol_serde_test.cbl"
      "" "-fixed" "${_cobc_warn_strict}" "${PROJECT_SOURCE_DIR}/generated/fixed" "" "")
  endif()

  # Full E2E Free & Fixed-80 suites
  if(COBOL_SERDE_BUILD_FREE)
    csrd_add_cobol_test(cobol_e2e_free
      "${CMAKE_CURRENT_SOURCE_DIR}/cobol/test_e2e_free.cbl"
      "" "-free" "${_cobc_warn_strict}" "${PROJECT_SOURCE_DIR}/copybooks/free"
      "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_free.o" "PASS: E2E-FREE")
  endif()
  if(COBOL_SERDE_BUILD_FIXED)
    csrd_add_cobol_test(cobol_e2e_fixed
      "${CMAKE_CURRENT_SOURCE_DIR}/cobol/test_e2e_fixed.cbl"
      "" "-fixed" "${_cobc_warn_strict}" "${PROJECT_SOURCE_DIR}/copybooks/fixed"
      "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_fixed.o" "PASS: E2E-FIXED")
  endif()

  # All 10 COBOL Standard Era Conformance Suites (COBOL-60 .. COBOL-2023)
  if(COBOL_SERDE_BUILD_FIXED)
    csrd_add_cobol_test(cobol_era_60
      "${PROJECT_SOURCE_DIR}/cobol/era/cobol60/csrd_era60.cbl"
      "-conf=${PROJECT_SOURCE_DIR}/config/dialects/cobol60.conf" "-fixed" "${_cobc_warn_pre85}" "${PROJECT_SOURCE_DIR}/copybooks/era" "" "PASS: COBOL-60")
    csrd_add_cobol_test(cobol_era_61
      "${PROJECT_SOURCE_DIR}/cobol/era/cobol61/csrd_era61.cbl"
      "-conf=${PROJECT_SOURCE_DIR}/config/dialects/cobol61.conf" "-fixed" "${_cobc_warn_pre85}" "${PROJECT_SOURCE_DIR}/copybooks/era" "" "PASS: COBOL-61")
    csrd_add_cobol_test(cobol_era_61x
      "${PROJECT_SOURCE_DIR}/cobol/era/cobol61x/csrd_era61x.cbl"
      "-conf=${PROJECT_SOURCE_DIR}/config/dialects/cobol61ext.conf" "-fixed" "${_cobc_warn_pre85}" "${PROJECT_SOURCE_DIR}/copybooks/era" "" "PASS: COBOL-61X")
    csrd_add_cobol_test(cobol_era_65
      "${PROJECT_SOURCE_DIR}/cobol/era/cobol65/csrd_era65.cbl"
      "-conf=${PROJECT_SOURCE_DIR}/config/dialects/cobol65.conf" "-fixed" "${_cobc_warn_pre85}" "${PROJECT_SOURCE_DIR}/copybooks/era" "" "PASS: COBOL-65")
    csrd_add_cobol_test(cobol_era_68
      "${PROJECT_SOURCE_DIR}/cobol/era/cobol68/csrd_era68.cbl"
      "-conf=${PROJECT_SOURCE_DIR}/config/dialects/cobol68.conf" "-fixed" "${_cobc_warn_pre85}" "${PROJECT_SOURCE_DIR}/copybooks/era" "" "PASS: COBOL-68")
    csrd_add_cobol_test(cobol_era_74
      "${PROJECT_SOURCE_DIR}/cobol/era/cobol74/csrd_era74.cbl"
      "-conf=${PROJECT_SOURCE_DIR}/config/dialects/cobol74.conf" "-fixed" "${_cobc_warn_pre85}" "${PROJECT_SOURCE_DIR}/copybooks/era" "" "PASS: COBOL-74")
    csrd_add_cobol_test(cobol_era_85
      "${PROJECT_SOURCE_DIR}/cobol/era/cobol85/csrd_era85.cbl"
      "-conf=${PROJECT_SOURCE_DIR}/config/dialects/cobol85.conf" "-fixed" "${_cobc_warn_strict}" "${PROJECT_SOURCE_DIR}/copybooks/era" "" "PASS: COBOL-85")
    csrd_add_cobol_test(cobol_era_2002
      "${PROJECT_SOURCE_DIR}/cobol/era/cobol2002/csrd_era2002.cbl"
      "-conf=${PROJECT_SOURCE_DIR}/config/dialects/cobol2002.conf" "-fixed" "${_cobc_warn_strict}" "${PROJECT_SOURCE_DIR}/copybooks/era" "" "PASS: COBOL-2002")
  endif()
  if(COBOL_SERDE_BUILD_FREE)
    set(_csrd_pic_u_probe "${CMAKE_CURRENT_BINARY_DIR}/csrd_pic_u_probe.cbl")
    file(WRITE "${_csrd_pic_u_probe}"
      ">>SOURCE FORMAT IS FREE\n"
      "IDENTIFICATION DIVISION.\n"
      "PROGRAM-ID. PICUPROBE.\n"
      "DATA DIVISION.\n"
      "WORKING-STORAGE SECTION.\n"
      "01 U-ITEM PIC U(4) VALUE \"TEST\".\n"
      "PROCEDURE DIVISION.\n"
      "    GOBACK.\n"
    )
    execute_process(
      COMMAND "${GNUCOBOL_COBC_EXECUTABLE}" -fsyntax-only -free -Wall -Wextra -Werror "${_csrd_pic_u_probe}"
      RESULT_VARIABLE _csrd_pic_u_rc
      OUTPUT_QUIET ERROR_QUIET
    )
    set(_csrd_era2023_flags "-conf=${PROJECT_SOURCE_DIR}/config/dialects/cobol2023.conf")
    if(_csrd_pic_u_rc EQUAL 0)
      list(APPEND _csrd_era2023_flags "-DCSRD-NATIVE-PIC-U")
    endif()
    execute_process(
      COMMAND "${GNUCOBOL_COBC_EXECUTABLE}" --info
      RESULT_VARIABLE _csrd_cobc_info_rc
      OUTPUT_VARIABLE _csrd_cobc_info_out
      ERROR_QUIET
    )
    if(_csrd_cobc_info_rc EQUAL 0 AND
       _csrd_cobc_info_out MATCHES "JSON library[ \t]*:[ \t]*([^\r\n]+)")
      string(STRIP "${CMAKE_MATCH_1}" _csrd_json_lib)
      string(TOLOWER "${_csrd_json_lib}" _csrd_json_lib_lc)
      if(NOT _csrd_json_lib_lc STREQUAL "" AND
         NOT _csrd_json_lib_lc MATCHES "^(not found|disabled|none|no)$")
        list(APPEND _csrd_era2023_flags "-DCSRD-NATIVE-JSON-GEN")
      endif()
    endif()
    csrd_add_cobol_test(cobol_era_2014
      "${PROJECT_SOURCE_DIR}/cobol/era/cobol2014/csrd_era2014.cbl"
      "-conf=${PROJECT_SOURCE_DIR}/config/dialects/cobol2014.conf" "-free" "${_cobc_warn_strict}" "${PROJECT_SOURCE_DIR}/copybooks/free"
      "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_free.o" "PASS: COBOL-2014")
    csrd_add_cobol_test(cobol_era_2023
      "${PROJECT_SOURCE_DIR}/cobol/era/cobol2023/csrd_era2023.cbl"
      "${_csrd_era2023_flags}" "-free" "${_cobc_warn_strict}" "${PROJECT_SOURCE_DIR}/copybooks/free"
      "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_free.o" "PASS: COBOL-2023")
  endif()

  # Self-hosted tool unit tests (TTOOLS.cbl)
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cobol/TTOOLS.cbl" AND TARGET cobol_serde_ffi)
    set(_ttools_bin "${_csrd_cobol_test_dir}/test_cobol_tools${CMAKE_EXECUTABLE_SUFFIX}")
    set(_ttools_args -x -static -free -Wall -Wextra -Werror -Wcall-params
      -I "${PROJECT_SOURCE_DIR}/copybooks/free"
      -o "${_ttools_bin}"
      "${CMAKE_CURRENT_SOURCE_DIR}/cobol/TTOOLS.cbl"
      "${PROJECT_SOURCE_DIR}/tools/CSRDDOCC.cbl"
      "${PROJECT_SOURCE_DIR}/tools/CSRDTYPC.cbl"
      "${PROJECT_SOURCE_DIR}/tools/CSRDLINT.cbl"
      "${PROJECT_SOURCE_DIR}/tools/CSRDINST.cbl"
      "${PROJECT_SOURCE_DIR}/tools/CSRDCOVR.cbl"
      "${PROJECT_SOURCE_DIR}/tools/CSRDCOVC.cbl"
    )
    if(APPLE)
      list(APPEND _ttools_args
        "$<TARGET_FILE:cobol_serde_ffi>"
        "-Q" "-Wl,-rpath,$<TARGET_FILE_DIR:cobol_serde_ffi>"
      )
    elseif(WIN32)
      list(APPEND _ttools_args
        "$<TARGET_LINKER_FILE:cobol_serde_ffi>"
      )
    else()
      list(APPEND _ttools_args
        "-Q" "-Wl,--no-as-needed"
        "-Q" "$<TARGET_FILE:cobol_serde_ffi>"
        "-Q" "-Wl,--as-needed"
        "-Q" "-Wl,-rpath,$<TARGET_FILE_DIR:cobol_serde_ffi>"
        "-Q" "-Wl,--export-dynamic"
      )
    endif()
    add_custom_command(
      OUTPUT "${_ttools_bin}"
      COMMAND "${GNUCOBOL_COBC_EXECUTABLE}" ${_ttools_args}
      DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/cobol/TTOOLS.cbl"
        "${PROJECT_SOURCE_DIR}/tools/CSRDDOCC.cbl"
        "${PROJECT_SOURCE_DIR}/tools/CSRDTYPC.cbl"
        "${PROJECT_SOURCE_DIR}/tools/CSRDLINT.cbl"
        "${PROJECT_SOURCE_DIR}/tools/CSRDINST.cbl"
        "${PROJECT_SOURCE_DIR}/tools/CSRDCOVR.cbl"
        "${PROJECT_SOURCE_DIR}/tools/CSRDCOVC.cbl"
        cobol_serde_ffi
      COMMENT "Building self-hosted COBOL tools test suite"
    )
    add_custom_target(build_test_cobol_tools ALL DEPENDS "${_ttools_bin}")
    add_test(NAME cobol_tools_suite COMMAND "${_ttools_bin}" WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(cobol_tools_suite PROPERTIES PASS_REGULAR_EXPRESSION "PASS: TTOOLS")
  endif()

  # Enterprise IBM & Micro Focus strict fixed-80 syntax verification gates
  if(COBOL_SERDE_BUILD_FIXED AND EXISTS "${PROJECT_SOURCE_DIR}/cobol/fixed/cobol_serde_lib.cbl")
    set(_ibm_mf_files "${PROJECT_SOURCE_DIR}/cobol/fixed/cobol_serde_lib.cbl")
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cobol/test_e2e_fixed.cbl")
      list(APPEND _ibm_mf_files "${CMAKE_CURRENT_SOURCE_DIR}/cobol/test_e2e_fixed.cbl")
    endif()
    add_test(NAME cobol_ibm_strict_syntax
      COMMAND "${GNUCOBOL_COBC_EXECUTABLE}" -fsyntax-only -fixed -std=ibm-strict -Wall -Wextra -Werror
        -I "${PROJECT_SOURCE_DIR}/copybooks/fixed"
        ${_ibm_mf_files}
    )
    add_test(NAME cobol_mf_strict_syntax
      COMMAND "${GNUCOBOL_COBC_EXECUTABLE}" -fsyntax-only -fixed -std=mf-strict -Wall -Wextra -Werror
        -I "${PROJECT_SOURCE_DIR}/copybooks/fixed"
        ${_ibm_mf_files}
    )
    add_test(NAME cobol_ansi85_strict_syntax
      COMMAND "${GNUCOBOL_COBC_EXECUTABLE}" -fsyntax-only -fixed -std=cobol85 -Wall -Wextra -Werror
        -I "${PROJECT_SOURCE_DIR}/copybooks/era"
        "${PROJECT_SOURCE_DIR}/cobol/era/cobol85/csrd_era85.cbl"
    )
    add_test(NAME cobol_iso2002_strict_syntax
      COMMAND "${GNUCOBOL_COBC_EXECUTABLE}" -fsyntax-only -fixed -std=cobol2002 -Wall -Wextra -Werror
        -I "${PROJECT_SOURCE_DIR}/copybooks/era"
        "${PROJECT_SOURCE_DIR}/cobol/era/cobol2002/csrd_era2002.cbl"
    )
  endif()
  if(COBOL_SERDE_BUILD_FREE AND EXISTS "${PROJECT_SOURCE_DIR}/cobol/era/cobol2014/csrd_era2014.cbl")
    add_test(NAME cobol_iso2014_strict_syntax
      COMMAND "${GNUCOBOL_COBC_EXECUTABLE}" -fsyntax-only -free -std=cobol2014 -Wall -Wextra -Werror
        -I "${PROJECT_SOURCE_DIR}/copybooks/free"
        -I "${PROJECT_SOURCE_DIR}/copybooks/era"
        "${PROJECT_SOURCE_DIR}/cobol/era/cobol2014/csrd_era2014.cbl"
    )
  endif()
endif()

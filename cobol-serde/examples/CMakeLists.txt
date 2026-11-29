if(GnuCOBOL_FOUND)
  set(_csrd_ex_dir "${PROJECT_BINARY_DIR}/examples")
  file(MAKE_DIRECTORY "${_csrd_ex_dir}")

  macro(csrd_add_example EX_NAME SRC_REL FMT_FLAG INC_DIR LIB_OBJ PASS_REGEX)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${SRC_REL}")
      set(_ex_bin "${_csrd_ex_dir}/${EX_NAME}${CMAKE_EXECUTABLE_SUFFIX}")
      set(_ex_args -x -static ${FMT_FLAG} -Wall -Wextra -Werror -Wcall-params
        -I "${INC_DIR}"
        -o "${_ex_bin}"
        "${CMAKE_CURRENT_SOURCE_DIR}/${SRC_REL}"
        "${LIB_OBJ}"
      )
      if(APPLE)
        list(APPEND _ex_args
          "$<TARGET_FILE:cobol_serde_ffi>"
          "-Q" "-Wl,-rpath,$<TARGET_FILE_DIR:cobol_serde_ffi>"
        )
      elseif(WIN32)
        list(APPEND _ex_args
          "$<TARGET_LINKER_FILE:cobol_serde_ffi>"
        )
      else()
        list(APPEND _ex_args
          "-Q" "-Wl,--no-as-needed"
          "-Q" "$<TARGET_FILE:cobol_serde_ffi>"
          "-Q" "-Wl,--as-needed"
          "-Q" "-Wl,-rpath,$<TARGET_FILE_DIR:cobol_serde_ffi>"
          "-Q" "-Wl,--export-dynamic"
        )
      endif()
      add_custom_command(
        OUTPUT "${_ex_bin}"
        COMMAND "${GNUCOBOL_COBC_EXECUTABLE}" ${_ex_args}
        DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${SRC_REL}" "${LIB_OBJ}" cobol_serde_ffi
        COMMENT "Building COBOL example ${EX_NAME}"
      )
      add_custom_target("build_${EX_NAME}" ALL DEPENDS "${_ex_bin}")
      if(COBOL_SERDE_BUILD_TESTS)
        add_test(NAME "${EX_NAME}" COMMAND "${_ex_bin}" WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
        set_tests_properties("${EX_NAME}" PROPERTIES PASS_REGULAR_EXPRESSION "${PASS_REGEX}")
      endif()
    endif()
  endmacro()

  if(COBOL_SERDE_BUILD_FREE AND EXISTS "${PROJECT_SOURCE_DIR}/cobol/free/cobol_serde_lib.cbl")
    csrd_add_example(example_free_quickstart "free/quickstart_json_and_enum.cbl" "-free"
      "${PROJECT_SOURCE_DIR}/copybooks/free" "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_free.o" "EX-QUICKSTART OK")
    csrd_add_example(example_free_record_form "free/record_and_array_json_form.cbl" "-free"
      "${PROJECT_SOURCE_DIR}/copybooks/free" "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_free.o" "EX-REC-FORM OK")
    csrd_add_example(example_free_sql_serde "free/sql_serde_all_shapes.cbl" "-free"
      "${PROJECT_SOURCE_DIR}/copybooks/free" "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_free.o" "EX-SQL-SERDE OK")
    csrd_add_example(example_free_stream_jcs "free/streaming_push_and_jcs.cbl" "-free"
      "${PROJECT_SOURCE_DIR}/copybooks/free" "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_free.o" "EX-STREAM-JCS OK")
  endif()

  if(COBOL_SERDE_BUILD_FIXED AND EXISTS "${PROJECT_SOURCE_DIR}/cobol/fixed/cobol_serde_lib.cbl")
    csrd_add_example(example_fixed_quickstart "fixed/quickstart_json_and_enum.cbl" "-fixed"
      "${PROJECT_SOURCE_DIR}/copybooks/fixed" "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_fixed.o" "EX-QUICKSTART OK")
    csrd_add_example(example_fixed_record_form "fixed/record_and_array_json_form.cbl" "-fixed"
      "${PROJECT_SOURCE_DIR}/copybooks/fixed" "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_fixed.o" "EX-REC-FORM OK")
    csrd_add_example(example_fixed_sql_serde "fixed/sql_serde_all_shapes.cbl" "-fixed"
      "${PROJECT_SOURCE_DIR}/copybooks/fixed" "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_fixed.o" "EX-SQL-SERDE OK")
    csrd_add_example(example_fixed_stream_jcs "fixed/streaming_push_and_jcs.cbl" "-fixed"
      "${PROJECT_SOURCE_DIR}/copybooks/fixed" "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_fixed.o" "EX-STREAM-JCS OK")
  endif()
endif()

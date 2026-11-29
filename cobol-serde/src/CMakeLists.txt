set(COBOL_SERDE_C_SOURCES
  cobol_serde_error.c
  cobol_serde_alloc.c
  cobol_serde_str.c
  cobol_serde_decimal.c
  cobol_serde_parse.c
  cobol_serde_value.c
  cobol_serde_object.c
  cobol_serde_array.c
  cobol_serde_json_ser.c
  cobol_serde_query_patch.c
  cobol_serde_schema.c
  cobol_serde_stream.c
  cobol_serde_enum.c
  cobol_serde_record.c
  cobol_serde_sql.c
  cobol_serde_interop.c
  cobol_serde_legacy.c
  cobol_serde_tool_io.c
  generated/cobol_serde_cobol_shim.c
)

# Primary library target (respects BUILD_SHARED_LIBS)
add_library(cobol_serde_c ${COBOL_SERDE_C_SOURCES})
set_target_properties(cobol_serde_c PROPERTIES
  OUTPUT_NAME "cobol_serde"
  WINDOWS_EXPORT_ALL_SYMBOLS ON
  POSITION_INDEPENDENT_CODE ON
)
target_include_directories(cobol_serde_c
  PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/generated>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(cobol_serde_c PRIVATE $<BUILD_INTERFACE:c_cdd>)
target_compile_definitions(cobol_serde_c PUBLIC $<$<BOOL:${BUILD_SHARED_LIBS}>:COBOL_SERDE_SHARED>)
target_compile_options(cobol_serde_c PRIVATE ${COBOL_SERDE_STRICT_OPTIONS} ${COBOL_SERDE_INSTR_COMPILE_FLAGS})
if(COBOL_SERDE_INSTR_LINK_FLAGS)
  target_link_options(cobol_serde_c PUBLIC ${COBOL_SERDE_INSTR_LINK_FLAGS})
endif()

# Self-contained shared FFI library for direct GnuCOBOL cobc linking & COB_PRE_LOAD
add_library(cobol_serde_ffi SHARED ${COBOL_SERDE_C_SOURCES})
set_target_properties(cobol_serde_ffi PROPERTIES
  OUTPUT_NAME "cobol_serde_ffi"
  WINDOWS_EXPORT_ALL_SYMBOLS ON
  INSTALL_RPATH "@loader_path;$ORIGIN"
)
target_include_directories(cobol_serde_ffi
  PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/generated>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(cobol_serde_ffi PRIVATE $<BUILD_INTERFACE:c_cdd>)
target_compile_definitions(cobol_serde_ffi PUBLIC COBOL_SERDE_SHARED)
target_compile_options(cobol_serde_ffi PRIVATE ${COBOL_SERDE_STRICT_OPTIONS})

# Compile Free & Fixed-80 COBOL SDK wrapper objects and self-hosted quality tools
if(GnuCOBOL_FOUND)
  set(COBOL_SERDE_MOD_DIR "${PROJECT_BINARY_DIR}/cobol_modules" CACHE INTERNAL "COBOL object dir")
  set(COBOL_SERDE_TOOL_BIN_DIR "${PROJECT_BINARY_DIR}/bin" CACHE INTERNAL "COBOL tool bin dir")
  file(MAKE_DIRECTORY "${COBOL_SERDE_MOD_DIR}" "${COBOL_SERDE_TOOL_BIN_DIR}")

  if(COBOL_SERDE_BUILD_FREE AND EXISTS "${PROJECT_SOURCE_DIR}/cobol/free/cobol_serde_lib.cbl")
    add_custom_command(
      OUTPUT "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_free.o"
      COMMAND "${GNUCOBOL_COBC_EXECUTABLE}" -c -static -free -Wall -Wextra -Werror -Wcall-params
        -I "${PROJECT_SOURCE_DIR}/copybooks/free"
        -I "${PROJECT_SOURCE_DIR}/generated/free"
        -o "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_free.o"
        "${PROJECT_SOURCE_DIR}/cobol/free/cobol_serde_lib.cbl"
      DEPENDS "${PROJECT_SOURCE_DIR}/cobol/free/cobol_serde_lib.cbl"
              "${PROJECT_SOURCE_DIR}/copybooks/free/cobol_serde.cpy"
              "${PROJECT_SOURCE_DIR}/copybooks/free/cobol_serde_types.cpy"
              "${PROJECT_SOURCE_DIR}/copybooks/free/cobol_serde_errors.cpy"
      COMMENT "Compiling free-format COBOL wrapper library object"
    )
    add_custom_target(cobol_serde_lib_free ALL DEPENDS "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_free.o")
  endif()

  if(COBOL_SERDE_BUILD_FIXED AND EXISTS "${PROJECT_SOURCE_DIR}/cobol/fixed/cobol_serde_lib.cbl")
    add_custom_command(
      OUTPUT "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_fixed.o"
      COMMAND "${GNUCOBOL_COBC_EXECUTABLE}" -c -static -fixed -Wall -Wextra -Werror -Wcolumn-overflow -Wcall-params
        -I "${PROJECT_SOURCE_DIR}/copybooks/fixed"
        -I "${PROJECT_SOURCE_DIR}/generated/fixed"
        -o "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_fixed.o"
        "${PROJECT_SOURCE_DIR}/cobol/fixed/cobol_serde_lib.cbl"
      DEPENDS "${PROJECT_SOURCE_DIR}/cobol/fixed/cobol_serde_lib.cbl"
              "${PROJECT_SOURCE_DIR}/copybooks/fixed/cobol_serde.cpy"
              "${PROJECT_SOURCE_DIR}/copybooks/fixed/cobol_serde_types.cpy"
              "${PROJECT_SOURCE_DIR}/copybooks/fixed/cobol_serde_errors.cpy"
      COMMENT "Compiling fixed-80 COBOL wrapper library object"
    )
    add_custom_target(cobol_serde_lib_fixed ALL DEPENDS "${COBOL_SERDE_MOD_DIR}/cobol_serde_lib_fixed.o")
  endif()

  # Self-hosted COBOL quality-gate executables (tools/*.cbl + cobol_serde_ffi)
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cobol_serde_tool_io.c")
    macro(csrd_add_tool_exe BIN_NAME CBL_SRC EXTRA_CBL)
      if(EXISTS "${PROJECT_SOURCE_DIR}/tools/${CBL_SRC}")
        set(_tool_out "${COBOL_SERDE_TOOL_BIN_DIR}/${BIN_NAME}${CMAKE_EXECUTABLE_SUFFIX}")
        set(_tool_args -x -static -free -Wall -Wextra -Werror -Wcall-params
          -I "${PROJECT_SOURCE_DIR}/copybooks/free"
          -o "${_tool_out}"
          "${PROJECT_SOURCE_DIR}/tools/${CBL_SRC}"
        )
        set(_tool_deps "${PROJECT_SOURCE_DIR}/tools/${CBL_SRC}" cobol_serde_ffi)
        if(NOT "${EXTRA_CBL}" STREQUAL "" AND EXISTS "${PROJECT_SOURCE_DIR}/tools/${EXTRA_CBL}")
          list(APPEND _tool_args "${PROJECT_SOURCE_DIR}/tools/${EXTRA_CBL}")
          list(APPEND _tool_deps "${PROJECT_SOURCE_DIR}/tools/${EXTRA_CBL}")
        endif()
        if(APPLE)
          list(APPEND _tool_args
            "$<TARGET_FILE:cobol_serde_ffi>"
            "-Q" "-Wl,-rpath,$<TARGET_FILE_DIR:cobol_serde_ffi>"
          )
        elseif(WIN32)
          list(APPEND _tool_args
            "$<TARGET_LINKER_FILE:cobol_serde_ffi>"
          )
        else()
          list(APPEND _tool_args
            "-Q" "-Wl,--no-as-needed"
            "-Q" "$<TARGET_FILE:cobol_serde_ffi>"
            "-Q" "-Wl,--as-needed"
            "-Q" "-Wl,-rpath,$<TARGET_FILE_DIR:cobol_serde_ffi>"
            "-Q" "-Wl,--export-dynamic"
          )
        endif()
        add_custom_command(
          OUTPUT "${_tool_out}"
          COMMAND "${GNUCOBOL_COBC_EXECUTABLE}" ${_tool_args}
          DEPENDS ${_tool_deps}
          COMMENT "Building self-hosted COBOL quality tool ${BIN_NAME}"
        )
        add_custom_target("tool_${BIN_NAME}" ALL DEPENDS "${_tool_out}")
      endif()
    endmacro()

    csrd_add_tool_exe("csrd-doc-check" "CSRDDOCC.cbl" "")
    csrd_add_tool_exe("csrd-type-check" "CSRDTYPC.cbl" "")
    csrd_add_tool_exe("csrd-lint" "CSRDLINT.cbl" "")
    csrd_add_tool_exe("csrd-inst" "CSRDINST.cbl" "")
    csrd_add_tool_exe("csrd-cov-check" "CSRDCOVC.cbl" "CSRDCOVR.cbl")
  endif()
endif()

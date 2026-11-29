cmake_minimum_required(VERSION 3.15...3.31)

foreach(_pol CMP0077 CMP0091 CMP0135)
  if(POLICY ${_pol})
    cmake_policy(SET ${_pol} NEW)
  endif()
endforeach()
set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)

project(cobol-serde VERSION 0.1.0 LANGUAGES C)

if(DEFINED PROJECT_IS_TOP_LEVEL)
  set(COBOL_SERDE_IS_TOP_LEVEL "${PROJECT_IS_TOP_LEVEL}")
elseif(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
  set(COBOL_SERDE_IS_TOP_LEVEL TRUE)
else()
  set(COBOL_SERDE_IS_TOP_LEVEL FALSE)
endif()

# Ensure static c_cdd objects are compiled with -fPIC so they link cleanly into
# shared FFI targets (cobol_serde_ffi and BUILD_SHARED_LIBS=ON) on ELF/Mach-O/PE.
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

list(PREPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake")
include(GNUInstallDirs)
include(FetchContent)

option(COBOL_SERDE_BUILD_TESTS "Build C89 and GnuCOBOL test suites" ${COBOL_SERDE_IS_TOP_LEVEL})
option(COBOL_SERDE_BUILD_EXAMPLES "Build COBOL example programs" ${COBOL_SERDE_IS_TOP_LEVEL})
option(COBOL_SERDE_BUILD_FREE "Build free-format COBOL modules and tests" ON)
option(COBOL_SERDE_BUILD_FIXED "Build fixed 80-column COBOL modules and tests" ON)
option(COBOL_SERDE_ENABLE_COVERAGE "Enable GCC/Clang coverage instrumentation on cobol-serde targets" OFF)
option(COBOL_SERDE_ENABLE_ASAN "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(COBOL_SERDE_STRICT_LINT "Enable strongest C89 and GnuCOBOL compiler warnings as errors" ON)

# Save coverage/sanitizer/shared flags before adding c_cdd so upstream stays isolated
set(_csrd_saved_c_flags "${CMAKE_C_FLAGS}")
set(_csrd_saved_exe_flags "${CMAKE_EXE_LINKER_FLAGS}")
set(_csrd_saved_shared_flags "${CMAKE_SHARED_LINKER_FLAGS}")
set(_csrd_old_build_testing "${BUILD_TESTING}")
set(_csrd_old_shared_libs "${BUILD_SHARED_LIBS}")

foreach(_flag_var CMAKE_C_FLAGS CMAKE_EXE_LINKER_FLAGS CMAKE_SHARED_LINKER_FLAGS)
  if(DEFINED ${_flag_var})
    string(REPLACE "--coverage" "" ${_flag_var} "${${_flag_var}}")
    string(REGEX REPLACE "-fsanitize=[A-Za-z0-9_,+-]+" "" ${_flag_var} "${${_flag_var}}")
  endif()
endforeach()

set(BUILD_TESTING OFF)
set(BUILD_SHARED_LIBS OFF)
set(C_CDD_BUILD_TESTS OFF CACHE BOOL "Disable cdd-c test suite" FORCE)
set(BUILD_TESTING_c_cdd OFF CACHE BOOL "Disable cdd-c test suite" FORCE)
set(C_CDD_INSTALL OFF CACHE BOOL "Disable cdd-c install rules" FORCE)
set(CDD_SQLITE "OFF" CACHE STRING "Disable SQLite in cdd-c (connectionless)" FORCE)
set(CDD_MYSQL "OFF" CACHE STRING "Disable MySQL in cdd-c (connectionless)" FORCE)

set(COBOL_SERDE_CDD_C_DIR "" CACHE PATH "Optional local path to cdd-c repository")
if(NOT COBOL_SERDE_CDD_C_DIR AND DEFINED ENV{COBOL_SERDE_CDD_C_DIR} AND EXISTS "$ENV{COBOL_SERDE_CDD_C_DIR}/CMakeLists.txt")
  set(COBOL_SERDE_CDD_C_DIR "$ENV{COBOL_SERDE_CDD_C_DIR}")
elseif(NOT COBOL_SERDE_CDD_C_DIR AND EXISTS "${CMAKE_CURRENT_LIST_DIR}/../cdd-c/CMakeLists.txt")
  get_filename_component(_csrd_cdd_real "${CMAKE_CURRENT_LIST_DIR}/../cdd-c" REALPATH)
  set(COBOL_SERDE_CDD_C_DIR "${_csrd_cdd_real}")
elseif(NOT COBOL_SERDE_CDD_C_DIR AND EXISTS "${CMAKE_CURRENT_LIST_DIR}/../../cdd-c/CMakeLists.txt")
  get_filename_component(_csrd_cdd_real "${CMAKE_CURRENT_LIST_DIR}/../../cdd-c" REALPATH)
  set(COBOL_SERDE_CDD_C_DIR "${_csrd_cdd_real}")
endif()

if(NOT TARGET c_cdd)
  if(COBOL_SERDE_CDD_C_DIR AND EXISTS "${COBOL_SERDE_CDD_C_DIR}/CMakeLists.txt")
    add_subdirectory(
      "${COBOL_SERDE_CDD_C_DIR}"
      "${CMAKE_BINARY_DIR}/cdd-c"
      EXCLUDE_FROM_ALL
    )
  else()
    FetchContent_Declare(
      c_cdd
      GIT_REPOSITORY https://github.com/SamuelMarks/cdd-c.git
      GIT_TAG master
    )
    FetchContent_MakeAvailable(c_cdd)
  endif()
endif()

set(BUILD_TESTING "${_csrd_old_build_testing}")
set(BUILD_SHARED_LIBS "${_csrd_old_shared_libs}")
set(CMAKE_C_FLAGS "${_csrd_saved_c_flags}")
set(CMAKE_EXE_LINKER_FLAGS "${_csrd_saved_exe_flags}")
set(CMAKE_SHARED_LINKER_FLAGS "${_csrd_saved_shared_flags}")

# Strict ISO C89 warning flags (zero -Wno-* suppressions)
set(COBOL_SERDE_STRICT_OPTIONS)
if(COBOL_SERDE_STRICT_LINT)
  if(MSVC)
    set(COBOL_SERDE_STRICT_OPTIONS /W4 /WX)
    if(NOT MSVC_VERSION LESS 1700)
      list(APPEND COBOL_SERDE_STRICT_OPTIONS /sdl)
    endif()
  else()
    set(COBOL_SERDE_STRICT_OPTIONS
      -std=c90
      -pedantic
      -Wall
      -Wextra
      -Werror
      -Wdeclaration-after-statement
      -Wmissing-prototypes
      -Wstrict-prototypes
      -Wold-style-definition
      -Wwrite-strings
      -Wcast-qual
      -Wshadow
      -Wconversion
    )
  endif()
endif()

if(APPLE)
  add_compile_definitions(_POSIX_C_SOURCE=200809L)
elseif(MSVC)
  add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()

set(COBOL_SERDE_INSTR_COMPILE_FLAGS)
set(COBOL_SERDE_INSTR_LINK_FLAGS)
if(COBOL_SERDE_ENABLE_COVERAGE AND NOT MSVC)
  list(APPEND COBOL_SERDE_INSTR_COMPILE_FLAGS --coverage -O0 -g)
  list(APPEND COBOL_SERDE_INSTR_LINK_FLAGS --coverage)
endif()
if(COBOL_SERDE_ENABLE_ASAN AND NOT MSVC)
  list(APPEND COBOL_SERDE_INSTR_COMPILE_FLAGS -fsanitize=address,undefined -fno-omit-frame-pointer -g)
  list(APPEND COBOL_SERDE_INSTR_LINK_FLAGS -fsanitize=address,undefined)
endif()

# Toolchain discovery & capability audit
find_package(GnuCOBOL QUIET)
if(GnuCOBOL_FOUND)
  message(STATUS "Found GnuCOBOL ${GNUCOBOL_VERSION}: ${GNUCOBOL_COBC_EXECUTABLE}")
  set(_csrd_probe_cbl "${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles/csrd_cobc_probe.cbl")
  file(WRITE "${_csrd_probe_cbl}"
    "       IDENTIFICATION DIVISION.\n"
    "       PROGRAM-ID. CSRDPRB.\n"
    "       PROCEDURE DIVISION.\n"
    "           GOBACK.\n"
  )
  foreach(_probe_set
    "-fsyntax-only;-free;-Wall;-Wextra;-Werror;-Wstrict-typing;-Wtruncate;-Wcall-params;-Wlinkage"
    "-fsyntax-only;-fixed;-Wall;-Wextra;-Werror;-Wcolumn-overflow;-Wcall-params"
    "-fsyntax-only;-fixed;-std=cobol85"
    "-fsyntax-only;-fixed;-std=cobol2002"
    "-fsyntax-only;-free;-std=cobol2014"
    "-fsyntax-only;-fixed;-std=ibm-strict"
    "-fsyntax-only;-fixed;-std=mf-strict")
    execute_process(
      COMMAND "${GNUCOBOL_COBC_EXECUTABLE}" ${_probe_set} "${_csrd_probe_cbl}"
      RESULT_VARIABLE _probe_rc
      OUTPUT_QUIET
      ERROR_VARIABLE _probe_err
    )
    if(NOT _probe_rc EQUAL 0)
      message(WARNING "GnuCOBOL flag probe failed (${_probe_set}): ${_probe_err}")
    endif()
  endforeach()
endif()

add_custom_target(cobol_serde_regen
  COMMAND "${CMAKE_CURRENT_SOURCE_DIR}/scripts/generate_bindings.sh"
  WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
  COMMENT "Regenerating COBOL FFI bindings via cdd-c"
)

add_subdirectory(src)

if(COBOL_SERDE_BUILD_TESTS)
  include(CTest)
  enable_testing()
  add_subdirectory(tests)
endif()

if(COBOL_SERDE_BUILD_EXAMPLES AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/examples/CMakeLists.txt")
  add_subdirectory(examples)
endif()

# Install, CMake package config & pkg-config
include(CMakePackageConfigHelpers)
configure_package_config_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/cmake/cobol-serde-config.cmake.in"
  "${CMAKE_CURRENT_BINARY_DIR}/cobol-serde-config.cmake"
  INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/cobol-serde"
)
write_basic_package_version_file(
  "${CMAKE_CURRENT_BINARY_DIR}/cobol-serde-config-version.cmake"
  VERSION "${PROJECT_VERSION}"
  COMPATIBILITY SameMajorVersion
)
install(TARGETS cobol_serde_c cobol_serde_ffi
  EXPORT cobol-serde-targets
  ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
  LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
  RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
)
install(EXPORT cobol-serde-targets
  FILE cobol-serde-targets.cmake
  NAMESPACE cobol_serde::
  DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/cobol-serde"
)
install(FILES
  "${CMAKE_CURRENT_BINARY_DIR}/cobol-serde-config.cmake"
  "${CMAKE_CURRENT_BINARY_DIR}/cobol-serde-config-version.cmake"
  DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/cobol-serde"
)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/include")
  install(DIRECTORY include/ DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/copybooks")
  install(DIRECTORY copybooks/ DESTINATION "${CMAKE_INSTALL_DATADIR}/cobol-serde/copybooks")
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cobol")
  install(DIRECTORY cobol/ DESTINATION "${CMAKE_INSTALL_DATADIR}/cobol-serde/cobol")
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/config/dialects")
  install(DIRECTORY config/dialects/ DESTINATION "${CMAKE_INSTALL_DATADIR}/cobol-serde/dialects" FILES_MATCHING PATTERN "*.conf")
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/generated/free")
  install(DIRECTORY generated/free/ DESTINATION "${CMAKE_INSTALL_DATADIR}/cobol-serde/generated/free" FILES_MATCHING PATTERN "*.cpy" PATTERN "*.cbl")
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/generated/fixed")
  install(DIRECTORY generated/fixed/ DESTINATION "${CMAKE_INSTALL_DATADIR}/cobol-serde/generated/fixed" FILES_MATCHING PATTERN "*.cpy" PATTERN "*.cbl")
endif()

set(COBOL_SERDE_PC_FILE "${CMAKE_CURRENT_BINARY_DIR}/cobol-serde.pc")
file(WRITE "${COBOL_SERDE_PC_FILE}"
  "prefix=${CMAKE_INSTALL_PREFIX}\n"
  "exec_prefix=\${prefix}\n"
  "libdir=\${exec_prefix}/${CMAKE_INSTALL_LIBDIR}\n"
  "includedir=\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}\n\n"
  "Name: cobol-serde\n"
  "Description: Connectionless Multi-Standard COBOL Serialization & Deserialization FFI & SDK over cdd-c (COBOL-60..COBOL-2023)\n"
  "Version: ${PROJECT_VERSION}\n"
  "Libs: -L\${libdir} -lcobol_serde\n"
  "Cflags: -I\${includedir}\n"
)
install(FILES "${COBOL_SERDE_PC_FILE}" DESTINATION "${CMAKE_INSTALL_LIBDIR}/pkgconfig")

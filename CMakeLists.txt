####################################################################################################
# CMake & project setup ############################################################################

# Qt recommends minimum version of 3.21
cmake_minimum_required(VERSION 3.24...4.5)

project(FileMan
        VERSION 3.0.0
        DESCRIPTION "A file manager library for Qt6 apps written in C++"
        HOMEPAGE_URL "https://lotconn.org/"
        LANGUAGES CXX)

# CheckIPOSupported for opportunistically enabling IPO/LTO 
include(CheckIPOSupported)
include(CMakeDependentOption)
# CMakePrintHelpers for printing variables easily
include(CMakePrintHelpers)
include(CMakePackageConfigHelpers)

####################################################################################################
# Global variables #################################################################################

set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # Some IDEs need this for linter servers
set(CMAKE_PROJECT_SPDX_LICENSE "MIT")
set(QT_QML_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/qml/)
set(fm_ns Lotconn)

option(FM_BUILD_EXAMPLES "Build examples in the project" OFF)
option(FM_BUILD_TESTS "Build tests in the project" OFF)
set(FM_BUILD_AS "SHARED" CACHE STRING "Build the library as static or shared")
set_property(CACHE FM_BUILD_AS PROPERTY STRINGS "SHARED" "STATIC")

####################################################################################################
## Conditional variables ###########################################################################

if(PROJECT_IS_TOP_LEVEL)
  set(BUILD_TESTING ${FM_BUILD_TESTS} CACHE BOOL "CTest master var" FORCE)
  include(CTest)
endif()

find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
  set(CMAKE_CXX_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
endif()

set(default_build_type "Release")
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  message(STATUS "Setting build type to '${default_build_type}' as none was specified.")
  set(CMAKE_BUILD_TYPE "${default_build_type}" CACHE STRING "Choose the type of build." FORCE)
  set_property(
    CACHE CMAKE_BUILD_TYPE
    PROPERTY STRINGS "Debug" "MinSizeRel" "Release" "RelWithDebInfo")
endif()

check_ipo_supported(RESULT ipo_supported OUTPUT ipo_check_output)

set(cf_protection_flag -fcf-protection=none)
set(cf_protection_flag_msvc "")
if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|amd64")
  message(STATUS "Enabling Intel CET for x86_64/amd64")
  set(cf_protection_flag -fcf-protection)
  set(cf_protection_flag_msvc /guard:cf)
endif()

set(compile_flags "")
set(linker_flags "")
if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL MSVC OR CMAKE_CXX_COMPILER_ID STREQUAL MSVC)
  set(compile_flags /EHsc /GS /Oy- /W3 "${cf_protection_flag_msvc}")
  # MSVC / clang-cl linker hardening
  set(linker_flags "${cf_protection_flag_msvc}")

elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang)$")
  set(compile_flags
      -Wall
      -Wextra
      -Wp,-D_FORTIFY_SOURCE=3
      -Wp,-D_GLIBCXX_ASSERTIONS
      -fexceptions
      -fstack-protector-strong
      -fasynchronous-unwind-tables
      -fstack-clash-protection
      "${cf_protection_flag}"
      -mno-omit-leaf-frame-pointer
      -pipe)

  # necessary because ld fails to link on clang+llvm
  if(CMAKE_CXX_COMPILER_ID STREQUAL Clang)
    set(linker_flags -fuse-ld=lld)
  endif()

  if(CMAKE_BUILD_TYPE MATCHES "^(Debug|RelWithDebInfo)$")
    list(APPEND compile_flags -grecord-gcc-switches)

    if(CMAKE_BUILD_TYPE STREQUAL Debug)
      list(APPEND compile_flags -O)
    endif()
  else()
    # ELF-specific linker hardening
    list(APPEND linker_flags LINKER:-z,relro,-z,now LINKER:--as-needed
         LINKER:-Map=$<TARGET_PROPERTY:NAME>.map)
  endif()
endif()

set(CPACK_GENERATOR "TGZ")
set(CPACK_PACKAGE_VENDOR "Lotconn")

####################################################################################################
# Package/library setup ############################################################################

find_package(Qt6 REQUIRED COMPONENTS Core Qml)

# Strictly standardize on Qt 6.12
#
# These CMake policies are in effect:
# QTP0001:  ':/qt/qml/' is the default resource prefix for QML modules (Qt 6.5)
# QTP0002: Target properties that specify Android-specific paths may contain generator expressions.
#          (Qt 6.6)
# QTP0003: Consider the BUILD_SHARED_LIBS value when creating Qt libraries (Qt 6.7)
# QTP0004: Extra directories with QML files in a QML module need extra qmldir files. (Qt 6.8)
# QTP0005: qt_add_qml_module dependency keywords accept CMake targets (Qt 6.8)
# QTP0006: (unused) Enables PRIVATE_CODE as the default for Wayland protocol source generation
#          (Qt 6.12)
# QTP0007: Quotes and escapes forwarded argument values in generated deploy scripts (Qt 6.12)
# QTP0008: Forwards deploy script arguments without re-evaluating them. (Qt 6.12)
qt_standard_project_setup(REQUIRES 6.12)
add_subdirectory(src/corelib/)

####################################################################################################
## External project includes #######################################################################

if(FM_BUILD_EXAMPLES)
  add_subdirectory(examples/fileman-cli-qt)
  add_subdirectory(examples/fileman-qml-legacy)
  add_subdirectory(examples/fileman-qml)
endif()

####################################################################################################
## Testing #########################################################################################

if(PROJECT_IS_TOP_LEVEL AND FM_BUILD_TESTS)
  message(STATUS "Adding tests/ for building")
  add_subdirectory(tests/)
endif()

####################################################################################################
## Installing ######################################################################################

# Auto create the *ConfigVersion.cmake file requires including CMakePackageConfigHelpers
write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/cmake/${PROJECT_NAME}ConfigVersion.cmake"
                                 VERSION ${PROJECT_VERSION}
                                 COMPATIBILITY SameMajorVersion)

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/cmake/${PROJECT_NAME}ConfigVersion.cmake"
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
        COMPONENT devel)

# Install the docs and licenses only if building as a root project
if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
  install(FILES CHANGELOG.md CONTRIBUTING.md MIGRATING.md README.md TYPE DOC COMPONENT runtime)
  install(FILES LICENSE
          DESTINATION "${CMAKE_INSTALL_DATADIR}/licenses/${fm_ns}/${PROJECT_NAME}"
          COMPONENT runtime)
endif()

####################################################################################################
## Packaging #######################################################################################

include(CPack)

####################################################################################################
# CMake & project setup ############################################################################

# Qt recommends minimum version of 3.16
cmake_minimum_required(VERSION 3.24...4.5)

project(FileMan
        VERSION 3.0.0
        DESCRIPTION "A file manager library for Qt6 apps written in C++"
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
# Local variables #################################################################################

set(fm_extra_headers fileman_configmacros.hpp fileman_versiontagging.hpp)
set(fm_version_tagging_files fileman_versiontagging.hpp fileman_versiontagging.cpp)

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
  else()
    # ELF-specific linker hardening
    list(APPEND linker_flags LINKER:-z,relro,-z,now LINKER:--as-needed
         LINKER:-Map=$<TARGET_PROPERTY:NAME>.map)
  endif()
endif()

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/cmake-templates/fileman_config.hpp.in
               ${CMAKE_CURRENT_BINARY_DIR}/fileman_config.hpp
               @ONLY)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/cmake-templates/ExtraCPackConfig.cmake.in
               ${CMAKE_CURRENT_BINARY_DIR}/ExtraCPackConfig.cmake
               @ONLY)
set(CPACK_PROJECT_CONFIG_FILE ${CMAKE_CURRENT_BINARY_DIR}/ExtraCPackConfig.cmake)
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

qt_add_library(${PROJECT_NAME}Private INTERFACE)
qt_add_qml_module(${PROJECT_NAME}
                  URI Lotconn.FileMan
                  VERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR} ${FM_BUILD_AS}
                  SOURCES
                    FileMan
                    fileman.hpp
                    fileman.cpp
                    private/fileman_p.hpp
                    private/fileman_p.cpp
                    ${CMAKE_CURRENT_BINARY_DIR}/fileman_config.hpp
                    ${fm_version_tagging_files}
                    add_file_t.cpp
                    addFile.cpp
                    categoryDir.cpp
                    fileName.cpp
                    fromStringToCategory.cpp
                    fromStringToError.cpp
                    refreshStore.cpp
                    rm_file_t.cpp
                    rmFile.cpp
                    storeDir.cpp
                    toString.cpp
                    #
                    # qt_add_qml_module() creates some object targets that need to be included with 
                    # the qml module in order for it to work. This is especially necessary on static
                    # builds. OUTPUT_TARGETS enlists all those required objects in the variable
                  OUTPUT_TARGETS fm_qml_mod_output_targets)

# Some variables worth noting down
qt_query_qml_module(${PROJECT_NAME} QMLDIR fm_qml_mod_qmldir TYPEINFO fm_qml_mod_typeinfo)

# Namespaces are always a good idea
add_library(${fm_ns}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})
add_library(${fm_ns}::${PROJECT_NAME}plugin ALIAS ${PROJECT_NAME}plugin)
add_library(${fm_ns}::${PROJECT_NAME}Private ALIAS ${PROJECT_NAME}Private)
# fmt: off
set_target_properties(${PROJECT_NAME} ${PROJECT_NAME}plugin
                      PROPERTIES
                        CXX_EXTENSIONS OFF
                        CXX_STANDARD 20
                        CXX_STANDARD_REQUIRED ON
                        CXX_VISIBILITY_PRESET hidden
                        VISIBILITY_INLINES_HIDDEN ON)

set_target_properties(${PROJECT_NAME}
                      PROPERTIES
                        VERSION ${PROJECT_VERSION}
                        SOVERSION ${PROJECT_VERSION_MAJOR})
# fmt: on

if(ipo_supported)
  set_target_properties(${PROJECT_NAME} ${PROJECT_NAME}plugin
                        PROPERTIES INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
else()
  message(STATUS "Not enabling IPO: ${ipo_check_output}")
endif()

# Use appropriate rpath for Qml modules than the "$ORIGIN:$ORIGIN/../${CMAKE_INSTALL_LIBDIR}",
file(RELATIVE_PATH
     plugin_rpath "${CMAKE_INSTALL_PREFIX}/${QT6_INSTALL_QML}/${fm_ns}/${PROJECT_NAME}"
     "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBDIR}")
set_target_properties(${PROJECT_NAME}plugin
                      PROPERTIES INSTALL_RPATH "$ORIGIN:$ORIGIN/${plugin_rpath}")

####################################################################################################
## Target compiling & linking ######################################################################

# Disable policies older than Qt 6.12. The format is 0xMMmmrr
# MM = Major (06); mm = minor (09); rr = revision (00)
#
# Refer to https://doc.qt.io/qt-6/qtglobal.html#QT_ENABLE_STRICT_MODE_UP_TO for a complete list of
# disabled APIs
target_compile_definitions(${PROJECT_NAME}
                           PRIVATE
                             QT_ENABLE_STRICT_MODE_UP_TO=0x061200
                             $<$<STREQUAL:${FM_BUILD_AS},SHARED>:FM_BUILD_LIB>
                           PUBLIC $<$<STREQUAL:${FM_BUILD_AS},STATIC>:FM_STATIC>)

target_compile_definitions(${PROJECT_NAME}plugin PRIVATE QT_ENABLE_STRICT_MODE_UP_TO=0x061200)
target_compile_options(${PROJECT_NAME} PRIVATE "${compile_flags}")
target_compile_options(${PROJECT_NAME}plugin PRIVATE "${compile_flags}")
target_include_directories(${PROJECT_NAME}
                           PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/private
                           PUBLIC
                             #
                             # Since the project layout is flat, CMake needs to know where to look
                             # for headers/source files during building and how to handle installing
                             # such a flat structure
                             #
                             $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
                             $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
                             $<INSTALL_INTERFACE:include>)

target_include_directories(${PROJECT_NAME}Private
                           INTERFACE
                             $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/private>
                             $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/${fm_ns}/${PROJECT_NAME}/${PROJECT_VERSION}/private>
)

target_include_directories(${PROJECT_NAME}plugin
                           PUBLIC
                             $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
                             $<INSTALL_INTERFACE:include>)

#
# Versionless invokes are preferred
# Return types depends on Qt::Core & Qt::Qml, needs to be PUBLIC
target_link_libraries(${PROJECT_NAME} PUBLIC Qt::Core Qt::Qml)
target_link_libraries(${PROJECT_NAME}Private INTERFACE ${PROJECT_NAME})

# Symbol versioning for shared ELFs
if(FM_BUILD_AS STREQUAL "SHARED" AND CMAKE_EXECUTABLE_FORMAT STREQUAL "ELF")
  set(tag_symbol "fileman_version_tag")
  set(current "FileMan_${PROJECT_VERSION_MAJOR}")
  set(minor_chain "")
  set(tag_symbols_versioned "")

  foreach(minor_version RANGE ${PROJECT_VERSION_MINOR})
    set(previous "${current}")
    set(current "FileMan_${PROJECT_VERSION_MAJOR}.${minor_version}")
    set(current2 "${PROJECT_VERSION_MAJOR}_${minor_version}")
    string(APPEND tag_symbols_versioned "    ${tag_symbol}_${current2};\n")

    if(minor_version EQUAL ${PROJECT_VERSION_MINOR})
      string(APPEND minor_chain "${current} { ${tag_symbol}; } ${previous};\n")
    else()
      string(APPEND minor_chain "${current} {} ${previous};\n")
    endif()
  endforeach()

  configure_file("${CMAKE_CURRENT_SOURCE_DIR}/cmake-templates/libFileMan.map.in"
                 "${CMAKE_CURRENT_BINARY_DIR}/libFileMan.map"
                 @ONLY)

  target_link_options(${PROJECT_NAME}
                      PRIVATE "LINKER:--version-script=${CMAKE_CURRENT_BINARY_DIR}/libFileMan.map")
  set_target_properties(${PROJECT_NAME}
                        PROPERTIES LINK_DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/libFileMan.map")

  if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    # Disable LTO, as the symbols disappear somehow under GCC
    # (https://gcc.gnu.org/bugzilla/show_bug.cgi?id=48200)
    set_source_files_properties(${fm_version_tagging_files} PROPERTIES COMPILE_OPTIONS "-fno-lto")
  endif()
endif()

target_link_options(${PROJECT_NAME} PRIVATE "${linker_flags}")
target_link_options(${PROJECT_NAME}plugin PRIVATE "${linker_flags}")
target_sources(${PROJECT_NAME}
               PUBLIC
               FILE_SET HEADERS
                 FILES FileMan fileman.hpp ${fm_extra_headers})
target_sources(${PROJECT_NAME}Private
               INTERFACE
               FILE_SET HEADERS
                 BASE_DIRS private/
                 FILES private/fileman_p.hpp)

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
  add_subdirectory(tests)
endif()

####################################################################################################
## Installing ######################################################################################

install(TARGETS
        ${PROJECT_NAME} ${fm_qml_mod_output_targets} # install those qml module object targets
        EXPORT ${PROJECT_NAME}Targets
        ARCHIVE COMPONENT devel
        LIBRARY COMPONENT runtime
        OBJECTS # QML module objects go under the INSTALL_LIBDIR (/lib, /lib64 etc)
          COMPONENT devel
          DESTINATION "${CMAKE_INSTALL_LIBDIR}/${fm_ns}/${PROJECT_NAME}"
        FILE_SET HEADERS # This installs the header (.hpp) file properly
          COMPONENT devel
          DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/${fm_ns}/${PROJECT_NAME}")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/fileman_config.hpp"
        COMPONENT devel
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/${fm_ns}/${PROJECT_NAME}")

install(TARGETS ${PROJECT_NAME}Private
        EXPORT ${PROJECT_NAME}Targets
        FILE_SET HEADERS
          EXCLUDE_FROM_ALL
          COMPONENT priv-devel
          DESTINATION
                      "${CMAKE_INSTALL_INCLUDEDIR}/${fm_ns}/${PROJECT_NAME}/${PROJECT_VERSION}/private"
)

# The qml module plugin and related files should be installed under INSTALL_LIBDIR/[qt6/]qml as is
# conventional. QT_QML_OUTPUT_DIR could be manually set but QT6_INSTALL_QML already has the
# structure right
install(TARGETS "${PROJECT_NAME}plugin"
        EXPORT ${PROJECT_NAME}Targets
        ARCHIVE COMPONENT devel DESTINATION "${QT6_INSTALL_QML}/${fm_ns}/${PROJECT_NAME}"
        LIBRARY COMPONENT runtime DESTINATION "${QT6_INSTALL_QML}/${fm_ns}/${PROJECT_NAME}")

install(FILES "${fm_qml_mod_qmldir}" "${fm_qml_mod_typeinfo}"
        DESTINATION "${QT6_INSTALL_QML}/${fm_ns}/${PROJECT_NAME}"
        COMPONENT runtime)

# Auto create the *ConfigVersion.cmake file requires including CMakePackageConfigHelpers
write_basic_package_version_file(${PROJECT_NAME}ConfigVersion.cmake
                                 VERSION ${PROJECT_VERSION}
                                 COMPATIBILITY SameMajorVersion)

# Install the handwritten *Targets.cmake file. Library can now be invoked during linking as
# Lotconn::FileMan
install(EXPORT ${PROJECT_NAME}Targets
        FILE ${PROJECT_NAME}Targets.cmake
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
        COMPONENT devel
        NAMESPACE "${fm_ns}::")

install(FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake-configs/${PROJECT_NAME}Config.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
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

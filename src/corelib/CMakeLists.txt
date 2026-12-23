####################################################################################################
# Local variables #################################################################################

set(fm_extra_headers global/fileman_configmacros.hpp global/fileman_versiontagging.hpp)
set(fm_version_tagging_files global/fileman_versiontagging.hpp global/fileman_versiontagging.cpp)
set(fm_target_name FileMan)

####################################################################################################
## Conditional variables ###########################################################################
set(output_header "${CMAKE_CURRENT_BINARY_DIR}/global/fileman_config.hpp")
configure_file("${CMAKE_CURRENT_SOURCE_DIR}/global/fileman_config.hpp.in" "${output_header}"
               @ONLY
               NEWLINE_STYLE UNIX)

####################################################################################################
# Package/library setup ############################################################################

qt_add_library(${fm_target_name}Private INTERFACE)
qt_add_qml_module(${fm_target_name}
                  URI Lotconn.FileMan
                  VERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR} ${FM_BUILD_AS}
                  SOURCES
                    global/FileMan
                    global/fileman.hpp
                    global/fileman.cpp
                    private/fileman_p.hpp
                    private/fileman_p.cpp
                    ${fm_extra_headers}
                    ${fm_version_tagging_files}
                    "${output_header}"
                    global/add_file_t.cpp
                    global/addFile.cpp
                    global/categoryDir.cpp
                    global/fileName.cpp
                    global/fromStringToCategory.cpp
                    global/fromStringToError.cpp
                    global/refreshStore.cpp
                    global/rm_file_t.cpp
                    global/rmFile.cpp
                    global/storeDir.cpp
                    global/toString.cpp
                    #
                    # qt_add_qml_module() creates some object targets that need to be included with 
                    # the qml module in order for it to work. This is especially necessary on static
                    # builds. OUTPUT_TARGETS enlists all those required objects in the variable
                  OUTPUT_TARGETS fm_qml_mod_output_targets)

# Some variables worth noting down
qt_query_qml_module(${fm_target_name} QMLDIR fm_qml_mod_qmldir TYPEINFO fm_qml_mod_typeinfo)

# Namespaces are always a good idea
add_library(${fm_ns}::${fm_target_name} ALIAS ${fm_target_name})
add_library(${fm_ns}::${fm_target_name}plugin ALIAS ${fm_target_name}plugin)
add_library(${fm_ns}::${fm_target_name}Private ALIAS ${fm_target_name}Private)
# fmt: off
set_target_properties(${fm_target_name} ${fm_target_name}plugin
                      PROPERTIES
                        CXX_EXTENSIONS OFF
                        CXX_STANDARD 20
                        CXX_STANDARD_REQUIRED ON
                        CXX_VISIBILITY_PRESET hidden
                        VISIBILITY_INLINES_HIDDEN ON)

set_target_properties(${fm_target_name}
                      PROPERTIES
                        VERSION ${PROJECT_VERSION}
                        SOVERSION ${PROJECT_VERSION_MAJOR})
# fmt: on

if(ipo_supported)
  set_target_properties(${fm_target_name} ${fm_target_name}plugin
                        PROPERTIES INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
else()
  message(STATUS "Not enabling IPO: ${ipo_check_output}")
endif()

# Use appropriate rpath for Qml modules than the "$ORIGIN:$ORIGIN/../${CMAKE_INSTALL_LIBDIR}",
file(RELATIVE_PATH
     plugin_rpath "${CMAKE_INSTALL_PREFIX}/${QT6_INSTALL_QML}/${fm_ns}/${fm_target_name}"
     "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBDIR}")
set_target_properties(${fm_target_name}plugin
                      PROPERTIES INSTALL_RPATH "$ORIGIN:$ORIGIN/${plugin_rpath}")

####################################################################################################
## Target compiling & linking ######################################################################

# Disable policies older than Qt 6.12. The format is 0xMMmmrr
# MM = Major (06); mm = minor (09); rr = revision (00)
#
# Refer to https://doc.qt.io/qt-6/qtglobal.html#QT_ENABLE_STRICT_MODE_UP_TO for a complete list of
# disabled APIs
target_compile_definitions(${fm_target_name}
                           PRIVATE
                             QT_ENABLE_STRICT_MODE_UP_TO=0x061200
                             $<$<STREQUAL:${FM_BUILD_AS},SHARED>:FM_BUILD_LIB>
                           PUBLIC $<$<STREQUAL:${FM_BUILD_AS},STATIC>:FM_STATIC>)

target_compile_definitions(${fm_target_name}plugin PRIVATE QT_ENABLE_STRICT_MODE_UP_TO=0x061200)
target_compile_options(${fm_target_name} PRIVATE "${compile_flags}")
target_compile_options(${fm_target_name}plugin PRIVATE "${compile_flags}")
target_include_directories(${fm_target_name}
                           PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/private/"
                           PUBLIC
                             $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/global/>
                             $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/global/>
                             $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/>
                             $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/${fm_ns}/${fm_target_name}/>
)

target_include_directories(${fm_target_name}Private
                           INTERFACE
                             $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
                             $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/${fm_ns}/${fm_target_name}/${PROJECT_VERSION}/${fm_target_name}/private/>
)

target_link_libraries(${fm_target_name} PUBLIC Qt::Core Qt::Qml)
target_link_libraries(${fm_target_name}Private INTERFACE ${fm_target_name})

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

  configure_file("${PROJECT_SOURCE_DIR}/cmake/libFileMan.map.in"
                 "${CMAKE_CURRENT_BINARY_DIR}/libFileMan.map"
                 @ONLY
                 NEWLINE_STYLE UNIX)

  target_link_options(${fm_target_name}
                      PRIVATE "LINKER:--version-script=${CMAKE_CURRENT_BINARY_DIR}/libFileMan.map")
  set_target_properties(${fm_target_name}
                        PROPERTIES LINK_DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/libFileMan.map")

  if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    # Disable LTO, as the symbols disappear somehow under GCC
    # (https://gcc.gnu.org/bugzilla/show_bug.cgi?id=48200)
    set_source_files_properties(${fm_version_tagging_files} PROPERTIES COMPILE_OPTIONS "-fno-lto")
  endif()
endif()

target_link_options(${fm_target_name} PRIVATE "${linker_flags}")
target_link_options(${fm_target_name}plugin PRIVATE "${linker_flags}")
target_sources(${fm_target_name}
               PUBLIC
               FILE_SET HEADERS
                 BASE_DIRS global/
                 FILES global/FileMan global/fileman.hpp ${fm_extra_headers})
target_sources(${fm_target_name}Private
               INTERFACE
               FILE_SET HEADERS
                 BASE_DIRS private/
                 FILES private/fileman_p.hpp)

####################################################################################################
## Installing ######################################################################################

install(TARGETS
        ${fm_target_name} ${fm_qml_mod_output_targets} # install those qml module object targets
        EXPORT ${fm_target_name}Targets
        ARCHIVE COMPONENT devel
        LIBRARY COMPONENT runtime
        OBJECTS # QML module objects go under the INSTALL_LIBDIR (/lib, /lib64 etc)
          COMPONENT devel
          DESTINATION "${CMAKE_INSTALL_LIBDIR}/${fm_ns}/${fm_target_name}/"
        FILE_SET HEADERS
          COMPONENT devel
          DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/${fm_ns}/${fm_target_name}/")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/global/fileman_config.hpp"
        COMPONENT devel
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/${fm_ns}/${fm_target_name}/")

install(TARGETS ${fm_target_name}Private
        EXPORT ${fm_target_name}PrivateTargets
        FILE_SET HEADERS
          EXCLUDE_FROM_ALL
          COMPONENT priv-devel
          DESTINATION
                      "${CMAKE_INSTALL_INCLUDEDIR}/${fm_ns}/${fm_target_name}/${PROJECT_VERSION}/${fm_target_name}/private/"
)

# The qml module plugin and related files should be installed under INSTALL_LIBDIR/[qt6/]qml as is
# conventional. QT_QML_OUTPUT_DIR could be manually set but QT6_INSTALL_QML already has the
# structure right
install(TARGETS "${fm_target_name}plugin"
        EXPORT ${fm_target_name}Targets
        ARCHIVE COMPONENT devel DESTINATION "${QT6_INSTALL_QML}/${fm_ns}/${fm_target_name}/"
        LIBRARY COMPONENT runtime DESTINATION "${QT6_INSTALL_QML}/${fm_ns}/${fm_target_name}/")

install(FILES "${fm_qml_mod_qmldir}" "${fm_qml_mod_typeinfo}"
        DESTINATION "${QT6_INSTALL_QML}/${fm_ns}/${fm_target_name}/"
        COMPONENT runtime)

install(EXPORT ${fm_target_name}Targets
        FILE ${fm_target_name}Targets.cmake
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${fm_target_name}/"
        COMPONENT devel
        NAMESPACE "${fm_ns}::")

configure_package_config_file("${PROJECT_SOURCE_DIR}/cmake/${PROJECT_NAME}TemplateConfig.cmake.in"
                              "${CMAKE_CURRENT_BINARY_DIR}/cmake/${fm_target_name}Config.cmake"
                              INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${fm_target_name}/"
)

install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/cmake/${fm_target_name}Config.cmake"
        "${PROJECT_SOURCE_DIR}/cmake/${fm_target_name}PublicDependencyHelpers.cmake"
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${fm_target_name}/"
        COMPONENT devel)

# Private package
set(fm_private_cmake_dir "${CMAKE_INSTALL_LIBDIR}/cmake/${fm_target_name}Private")

install(EXPORT ${fm_target_name}PrivateTargets
        FILE ${fm_target_name}PrivateTargets.cmake
        DESTINATION "${fm_private_cmake_dir}"
        COMPONENT priv-devel
        EXCLUDE_FROM_ALL
        NAMESPACE "${fm_ns}::")

configure_package_config_file("${PROJECT_SOURCE_DIR}/cmake/${fm_target_name}PrivateTemplateConfig.cmake.in"
                              "${CMAKE_CURRENT_BINARY_DIR}/cmake/${fm_target_name}PrivateConfig.cmake"
                              INSTALL_DESTINATION "${fm_private_cmake_dir}")

write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/cmake/${fm_target_name}PrivateConfigVersion.cmake"
                                 VERSION ${PROJECT_VERSION}
                                 COMPATIBILITY SameMajorVersion)

install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/cmake/${fm_target_name}PrivateConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/cmake/${fm_target_name}PrivateConfigVersion.cmake"
        DESTINATION "${fm_private_cmake_dir}"
        COMPONENT priv-devel
        EXCLUDE_FROM_ALL)

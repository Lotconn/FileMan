set(QT_NO_PRIVATE_MODULE_WARNING ON)
find_package(Qt6 REQUIRED COMPONENTS Qml QuickTest Test TestPrivate)

add_definitions(-DQUICK_TEST_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/qmlUnitTests/")
set(CMAKE_FOLDER "tests/")
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/bin/)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/lib/)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/lib/)

macro(package_add_test TESTNAME)
  # create an executable in which the tests will be stored
  qt_add_executable(${TESTNAME} ${ARGN})
  qt_generate_deploy_app_script(TARGET ${TESTNAME} OUTPUT_SCRIPT deploy_script
                                NO_UNSUPPORTED_PLATFORM_ERROR)
  set_target_properties(${TESTNAME} PROPERTIES WIN32_EXECUTABLE TRUE MACOSX_BUNDLE TRUE)
  target_compile_options(${TESTNAME} PRIVATE "${compile_flags}")
  target_include_directories(${TESTNAME}
                             PUBLIC
                               $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
                               $<INSTALL_INTERFACE:include>)
  target_link_libraries(${TESTNAME}
                        PRIVATE
                          Qt::Core Qt::Test Qt::TestPrivate Lotconn::FileMan Lotconn::FileManPrivate
  )
  target_link_options(${TESTNAME} PRIVATE "${link_flags}")
  add_test(NAME ${TESTNAME} COMMAND ${CMAKE_COMMAND} -E env $<TARGET_FILE:${TESTNAME}>)

  install(TARGETS ${TESTNAME}
          BUNDLE DESTINATION .
          RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
          LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
  install(SCRIPT ${deploy_script})
endmacro()

macro(qml_add_module_test TESTNAME SOURCES)
  string(REGEX REPLACE "^.*-" "" uri_name ${TESTNAME})
  qt_add_executable(${TESTNAME} ${SOURCES})
  qt_add_qml_module(${TESTNAME} URI ${uri_name} DEPENDENCIES Lotconn.FileMan)
  target_link_libraries(${TESTNAME} PRIVATE Qt::Qml Qt::QuickTest)

  get_target_property(fm_plugin_type Lotconn::FileMan TYPE)
  if(fm_plugin_type STREQUAL "STATIC_LIBRARY")
    target_compile_definitions(${TESTNAME} PRIVATE FM_STATICPLUGIN)
    target_compile_options(${TESTNAME} PRIVATE "${compile_flags}")
    target_link_libraries(${TESTNAME} PRIVATE Lotconn::FileManplugin)
  else()
    target_link_libraries(${TESTNAME} PRIVATE Lotconn::FileMan)
  endif()
  unset(fm_plugin_type)
  target_link_options(${TESTNAME} PRIVATE "${link_flags}")

  add_test(
    NAME ${TESTNAME}
    COMMAND ${CMAKE_COMMAND} -E env "QT_QPA_PLATFORM=offscreen" $<TARGET_FILE:${TESTNAME}>)
endmacro()

macro(qml_add_rootctx_test TESTNAME SOURCES)
  qt_add_executable(${TESTNAME} ${SOURCES})
  target_compile_options(${TESTNAME} PRIVATE "${compile_flags}")
  target_link_libraries(${TESTNAME} PRIVATE Qt::Qml Qt::QuickTest Lotconn::FileMan)
  target_link_options(${TESTNAME} PRIVATE "${link_flags}")
  add_test(
    NAME ${TESTNAME}
    COMMAND ${CMAKE_COMMAND} -E env "QT_QPA_PLATFORM=offscreen" $<TARGET_FILE:${TESTNAME}>)
endmacro()

#
# Smoke tests
#

set(flag_combos
    "FM_BUILD_AS=SHARED"
    "FM_BUILD_AS=SHARED,FM_BUILD_TESTS=ON"
    "FM_BUILD_AS=SHARED,FM_BUILD_EXAMPLES=ON"
    "FM_BUILD_AS=SHARED,FM_BUILD_EXAMPLES=ON,FM_BUILD_TESTS=ON"
    "FM_BUILD_AS=STATIC"
    "FM_BUILD_AS=STATIC,FM_BUILD_TESTS=ON"
    "FM_BUILD_AS=STATIC,FM_BUILD_EXAMPLES=ON"
    "FM_BUILD_AS=STATIC,FM_BUILD_EXAMPLES=ON,FM_BUILD_TESTS=ON")

foreach(combo ${flag_combos})
  message(STATUS "Using combo: ${combo}")
  string(REPLACE "," "--" combo_name "${combo}")
  string(REPLACE "=" "_" combo_name "${combo_name}")
  set(test_name "test-libBuild-${combo_name}")
  string(REPLACE "," ";" flags "${combo}")

# fmt: off
  add_test(
    NAME "${test_name}"
    COMMAND
      "${CMAKE_CTEST_COMMAND}" --build-and-test
      "${CMAKE_SOURCE_DIR}"
      "${CMAKE_BINARY_DIR}-${test_name}"
      --build-generator ${CMAKE_GENERATOR}
      --build-options "${flags}"
      -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}")
# fmt: on
endforeach()

package_add_test(test-instance smokeTest/test-instance.cpp)
set_tests_properties(test-instance
                     PROPERTIES
                       PASS_REGULAR_EXPRESSION
                       "^file:\/\/([a-zA-Z]:)*(/.*)?FileManTests/libTest/store/\n")

package_add_test(destroyInstance smokeTest/destroyInstance.cpp)
set_tests_properties(destroyInstance PROPERTIES PASS_REGULAR_EXPRESSION "No instance constructed")

package_add_test(test-fileName smokeTest/publicMethods/test-fileName.cpp)
set_tests_properties(test-fileName PROPERTIES PASS_REGULAR_EXPRESSION "^myDoc\\.pdf\n")

package_add_test(test-toString smokeTest/publicMethods/test-toString.cpp)
set_tests_properties(test-toString PROPERTIES PASS_REGULAR_EXPRESSION "^Audio\nImage\nVideo\n")

package_add_test(test-categoryDir smokeTest/publicMethods/test-categoryDir.cpp)
set_tests_properties(test-categoryDir
                     PROPERTIES
                       PASS_REGULAR_EXPRESSION
                       "^file:\/\/([a-zA-Z]:)*(/.*)?FileManTests/apiTest/store/audios/\nfile:\/\/([a-zA-Z]:)*(/.*)?FileManTests/apiTest/store/images/\nfile:\/\/([a-zA-Z]:)*(/.*)?FileManTests/apiTest/store/videos/\n"
)

package_add_test(test-storeDir smokeTest/publicMethods/test-storeDir.cpp)
set_tests_properties(test-storeDir
                     PROPERTIES
                       PASS_REGULAR_EXPRESSION
                       "^file:\/\/([a-zA-Z]:)*(/.*)?FileManTests/apiTest/store/")

package_add_test(test-addFile smokeTest/publicMethods/test-addFile.cpp)
set_tests_properties(test-addFile
                     PROPERTIES
                       PASS_REGULAR_EXPRESSION
                       "\n0 file://(/.*)?FileManTests/apiTest/store/audios/a00\.ac3(\.lnk)?\n0 file://(/.*)?FileManTests/apiTest/store/images/i00\.png(\.lnk)?\n0 file://(/.*)?FileManTests/apiTest/store/audios/a01\.flac(\.lnk)?\n0 file://(/.*)?FileManTests/apiTest/store/videos/v00\.mp4(\.lnk)?\n"
                       WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

package_add_test(test-rmFile smokeTest/publicMethods/test-rmFile.cpp)
set_tests_properties(test-rmFile PROPERTIES PASS_REGULAR_EXPRESSION "\n0 0\n")

package_add_test(test-refreshStore smokeTest/publicMethods/test-refreshStore.cpp)

#
# Qml module tests
#

# qml_add_module_test(test-qmlModule-storeDir smokeTest/QmlModule/main.cpp
#                     smokeTest/QmlModule/storeDir/Main.qml)
# set_tests_properties(test-qmlModule-storeDir
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION
# "^qml:[ \t]+file:\/\/([a-zA-Z]:)*(/.*)?FileManModuleTests/storeDir/store/\n")

# qml_add_module_test(test-qmlModule-categoryToString smokeTest/QmlModule/main.cpp
#                     smokeTest/QmlModule/categoryToString/Main.qml)
# set_tests_properties(test-qmlModule-categoryToString
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION
# "^qml:[ \t]+\nqml:[ \t]+Audio\nqml:[ \t]+Image\nqml:[ \t]+Video\nqml:[ \t]+\n"
# )

# qml_add_module_test(test-qmlModule-addFile smokeTest/QmlModule/main.cpp
#                     smokeTest/QmlModule/addFile/Main.qml)
# set_tests_properties(test-qmlModule-addFile
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION
# "\nqml:[ \t]+0 file://(/.*)?FileManModuleTests/addFile/store/audios/a00\.ac3(\.lnk)?\nqml:[ \t]+0
# file://(/.*)?FileManModuleTests/addFile/store/images/i00\.png(\.lnk)?\nqml:[ \t]+0
# file://(/.*)?FileManModuleTests/addFile/store/audios/a01\.flac(\.lnk)?\nqml:[ \t]+0
# file://(/.*)?FileManModuleTests/addFile/store/videos/v00\.mp4(\.lnk)?\n"
#                        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

# qml_add_module_test(test-qmlModule-rmFile smokeTest/QmlModule/main.cpp
#                     smokeTest/QmlModule/rmFile/Main.qml)
# set_tests_properties(test-qmlModule-rmFile
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION "\nqml:[ \t]+0 0\n" WORKING_DIRECTORY
#                        ${CMAKE_CURRENT_SOURCE_DIR})

#
# QML root context tests
#

# qml_add_rootctx_test(test-qmlRootCtx-storeDir smokeTest/QmlRootCtx/main.cpp
#                      smokeTest/QmlRootCtx/storeDir/Main.qml)
# set_tests_properties(test-qmlRootCtx-storeDir
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION
# "^qml:[ \t]+file:\/\/([a-zA-Z]:)*(/.*)?FileManRootCtxTests/storeDir/store/\n"
# )

# qml_add_rootctx_test(test-qmlRootCtx-categoryToString smokeTest/QmlRootCtx/main.cpp
#                      smokeTest/QmlRootCtx/categoryToString/Main.qml)
# set_tests_properties(test-qmlRootCtx-categoryToString
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION
# "^qml:[ \t]+\nqml:[ \t]+Audio\nqml:[ \t]+Image\nqml:[ \t]+Video\nqml:[ \t]+\n"
# )

# qml_add_rootctx_test(test-qmlRootCtx-addFile smokeTest/QmlRootCtx/main.cpp
#                      smokeTest/QmlRootCtx/addFile/Main.qml)
# set_tests_properties(test-qmlRootCtx-addFile
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION
# "\nqml:[ \t]+0 file://(/.*)?FileManRootCtxTests/addFile/store/audios/a00\.ac3(\.lnk)?\nqml:[ \t]+0
# file://(/.*)?FileManRootCtxTests/addFile/store/images/i00\.png(\.lnk)?\nqml:[ \t]+0
# file://(/.*)?FileManRootCtxTests/addFile/store/audios/a01\.flac(\.lnk)?\nqml:[ \t]+0
# file://(/.*)?FileManRootCtxTests/addFile/store/videos/v00\.mp4(\.lnk)?\n"
#                        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

# qml_add_rootctx_test(test-qmlRootCtx-rmFile smokeTest/QmlRootCtx/main.cpp
#                      smokeTest/QmlRootCtx/rmFile/Main.qml)
# set_tests_properties(test-qmlRootCtx-rmFile
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION "\nqml:[ \t]+0 0\n" WORKING_DIRECTORY
#                        ${CMAKE_CURRENT_SOURCE_DIR})

package_add_test(unitTest-add_file_t unitTests/tst_add_file_t.hpp unitTests/tst_add_file_t.cpp)
package_add_test(unitTest-rm_file_t unitTests/tst_rm_file_t.hpp unitTests/tst_rm_file_t.cpp)
package_add_test(unitTest-FileManPrivateData unitTests/tst_FileManPrivateData.hpp
                 unitTests/tst_FileManPrivateData.cpp)
qml_add_module_test(unitTestsQmlModule qmlUnitTests/main_module.cpp)
qml_add_rootctx_test(unitTestsQmlRootCtx qmlUnitTests/main_rootCtx.cpp)

#
# Black-box tests
#

package_add_test(emptyAppName blackBox/emptyAppName.cpp)
set_tests_properties(emptyAppName
                     PROPERTIES
                       PASS_REGULAR_EXPRESSION "cannot safely isolate the store. Aborting"
                       FAIL_REGULAR_EXPRESSION "^file://([a-zA-Z]:)*(/.*)?\n")

package_add_test(noInstance blackBox/noInstance.cpp)
set_tests_properties(noInstance
                     PROPERTIES
                       PASS_REGULAR_EXPRESSION "No instance constructed" FAIL_REGULAR_EXPRESSION
                       "^file://([a-zA-Z]:)*(/.*)?FileManTests/libTest/store/\n")

package_add_test(doubleInstance blackBox/doubleInstance.cpp)
set_tests_properties(doubleInstance
                     PROPERTIES
                       PASS_REGULAR_EXPRESSION "only one instance.*exist" FAIL_REGULAR_EXPRESSION
                       "^file://([a-zA-Z]:)*(/.*)?FileManTests/libTest/store/\n")

set(QT_NO_PRIVATE_MODULE_WARNING ON)
find_package(Qt6 REQUIRED COMPONENTS QuickTest Test TestPrivate)

add_definitions(-DQUICK_TEST_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/qmlUnitTests/")
set(CMAKE_FOLDER "tests/")
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/bin/)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/lib/)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/lib/)

include(${PROJECT_SOURCE_DIR}/cmake/FileManTestsHelpers.cmake)

#
# Smoke tests
#

set(flag_combos
    "-DFM_BUILD_AS=SHARED"
    "-DFM_BUILD_AS=SHARED,-DFM_BUILD_TESTS=ON"
    "-DFM_BUILD_AS=SHARED,-DFM_BUILD_EXAMPLES=ON"
    "-DFM_BUILD_AS=SHARED,-DFM_BUILD_EXAMPLES=ON,-DFM_BUILD_TESTS=ON"
    "-DFM_BUILD_AS=STATIC"
    "-DFM_BUILD_AS=STATIC,-DFM_BUILD_TESTS=ON"
    "-DFM_BUILD_AS=STATIC,-DFM_BUILD_EXAMPLES=ON"
    "-DFM_BUILD_AS=STATIC,-DFM_BUILD_EXAMPLES=ON,-DFM_BUILD_TESTS=ON")

foreach(combo ${flag_combos})
  # message(STATUS "Using combo: ${combo}")
  string(REPLACE "-D" "" combo_name "${combo}")
  string(REPLACE "," "--" combo_name "${combo_name}")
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
      --build-options ${flags}
      -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}")
# fmt: on
endforeach()

fm_internal_add_test(test-instance smokeTest/test-instance.cpp)
set_tests_properties(test-instance
                     PROPERTIES
                       PASS_REGULAR_EXPRESSION
                       "^file:\/\/([a-zA-Z]:)*(/.*)?FileManTests/libTest/store/\n")

fm_internal_add_test(destroyInstance smokeTest/destroyInstance.cpp)
set_tests_properties(destroyInstance PROPERTIES PASS_REGULAR_EXPRESSION "No instance constructed")

fm_internal_add_test(test-fileName smokeTest/publicMethods/test-fileName.cpp)
set_tests_properties(test-fileName PROPERTIES PASS_REGULAR_EXPRESSION "^myDoc\\.pdf\n")

fm_internal_add_test(test-toString smokeTest/publicMethods/test-toString.cpp)
set_tests_properties(test-toString PROPERTIES PASS_REGULAR_EXPRESSION "^Audio\nImage\nVideo\n")

fm_internal_add_test(test-categoryDir smokeTest/publicMethods/test-categoryDir.cpp)
set_tests_properties(test-categoryDir
                     PROPERTIES
                       PASS_REGULAR_EXPRESSION
                       "^file:\/\/([a-zA-Z]:)*(/.*)?FileManTests/apiTest/store/audios/\nfile:\/\/([a-zA-Z]:)*(/.*)?FileManTests/apiTest/store/images/\nfile:\/\/([a-zA-Z]:)*(/.*)?FileManTests/apiTest/store/videos/\n"
)

fm_internal_add_test(test-storeDir smokeTest/publicMethods/test-storeDir.cpp)
set_tests_properties(test-storeDir
                     PROPERTIES
                       PASS_REGULAR_EXPRESSION
                       "^file:\/\/([a-zA-Z]:)*(/.*)?FileManTests/apiTest/store/")

fm_internal_add_test(test-addFile smokeTest/publicMethods/test-addFile.cpp)
set_tests_properties(test-addFile
                     PROPERTIES
                       PASS_REGULAR_EXPRESSION
                       "\n0 file://(/.*)?FileManTests/apiTest/store/audios/a00\.ac3(\.lnk)?\n0 file://(/.*)?FileManTests/apiTest/store/images/i00\.png(\.lnk)?\n0 file://(/.*)?FileManTests/apiTest/store/audios/a01\.flac(\.lnk)?\n0 file://(/.*)?FileManTests/apiTest/store/videos/v00\.mp4(\.lnk)?\n"
                       WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

fm_internal_add_test(test-rmFile smokeTest/publicMethods/test-rmFile.cpp)
set_tests_properties(test-rmFile PROPERTIES PASS_REGULAR_EXPRESSION "\n0 0\n")

fm_internal_add_test(test-refreshStore smokeTest/publicMethods/test-refreshStore.cpp)

#
# Qml module tests
#

# fm_internal_add_test_qml_module(test-qmlModule-storeDir smokeTest/QmlModule/main.cpp
#                     smokeTest/QmlModule/storeDir/Main.qml)
# set_tests_properties(test-qmlModule-storeDir
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION
# "^qml:[ \t]+file:\/\/([a-zA-Z]:)*(/.*)?FileManModuleTests/storeDir/store/\n")

# fm_internal_add_test_qml_module(test-qmlModule-categoryToString smokeTest/QmlModule/main.cpp
#                     smokeTest/QmlModule/categoryToString/Main.qml)
# set_tests_properties(test-qmlModule-categoryToString
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION
# "^qml:[ \t]+\nqml:[ \t]+Audio\nqml:[ \t]+Image\nqml:[ \t]+Video\nqml:[ \t]+\n"
# )

# fm_internal_add_test_qml_module(test-qmlModule-addFile smokeTest/QmlModule/main.cpp
#                     smokeTest/QmlModule/addFile/Main.qml)
# set_tests_properties(test-qmlModule-addFile
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION
# "\nqml:[ \t]+0 file://(/.*)?FileManModuleTests/addFile/store/audios/a00\.ac3(\.lnk)?\nqml:[ \t]+0
# file://(/.*)?FileManModuleTests/addFile/store/images/i00\.png(\.lnk)?\nqml:[ \t]+0
# file://(/.*)?FileManModuleTests/addFile/store/audios/a01\.flac(\.lnk)?\nqml:[ \t]+0
# file://(/.*)?FileManModuleTests/addFile/store/videos/v00\.mp4(\.lnk)?\n"
#                        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

# fm_internal_add_test_qml_module(test-qmlModule-rmFile smokeTest/QmlModule/main.cpp
#                     smokeTest/QmlModule/rmFile/Main.qml)
# set_tests_properties(test-qmlModule-rmFile
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION "\nqml:[ \t]+0 0\n" WORKING_DIRECTORY
#                        ${CMAKE_CURRENT_SOURCE_DIR})

#
# QML root context tests
#

# fm_internal_add_test_qml_rootctx(test-qmlRootCtx-storeDir smokeTest/QmlRootCtx/main.cpp
#                      smokeTest/QmlRootCtx/storeDir/Main.qml)
# set_tests_properties(test-qmlRootCtx-storeDir
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION
# "^qml:[ \t]+file:\/\/([a-zA-Z]:)*(/.*)?FileManRootCtxTests/storeDir/store/\n"
# )

# fm_internal_add_test_qml_rootctx(test-qmlRootCtx-categoryToString smokeTest/QmlRootCtx/main.cpp
#                      smokeTest/QmlRootCtx/categoryToString/Main.qml)
# set_tests_properties(test-qmlRootCtx-categoryToString
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION
# "^qml:[ \t]+\nqml:[ \t]+Audio\nqml:[ \t]+Image\nqml:[ \t]+Video\nqml:[ \t]+\n"
# )

# fm_internal_add_test_qml_rootctx(test-qmlRootCtx-addFile smokeTest/QmlRootCtx/main.cpp
#                      smokeTest/QmlRootCtx/addFile/Main.qml)
# set_tests_properties(test-qmlRootCtx-addFile
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION
# "\nqml:[ \t]+0 file://(/.*)?FileManRootCtxTests/addFile/store/audios/a00\.ac3(\.lnk)?\nqml:[ \t]+0
# file://(/.*)?FileManRootCtxTests/addFile/store/images/i00\.png(\.lnk)?\nqml:[ \t]+0
# file://(/.*)?FileManRootCtxTests/addFile/store/audios/a01\.flac(\.lnk)?\nqml:[ \t]+0
# file://(/.*)?FileManRootCtxTests/addFile/store/videos/v00\.mp4(\.lnk)?\n"
#                        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

# fm_internal_add_test_qml_rootctx(test-qmlRootCtx-rmFile smokeTest/QmlRootCtx/main.cpp
#                      smokeTest/QmlRootCtx/rmFile/Main.qml)
# set_tests_properties(test-qmlRootCtx-rmFile
#                      PROPERTIES
#                        PASS_REGULAR_EXPRESSION "\nqml:[ \t]+0 0\n" WORKING_DIRECTORY
#                        ${CMAKE_CURRENT_SOURCE_DIR})

fm_internal_add_test(unitTest-add_file_t unitTests/tst_add_file_t.hpp unitTests/tst_add_file_t.cpp)
fm_internal_add_test(unitTest-rm_file_t unitTests/tst_rm_file_t.hpp unitTests/tst_rm_file_t.cpp)
fm_internal_add_test(unitTest-FileManPrivateData unitTests/tst_FileManPrivateData.hpp
                     unitTests/tst_FileManPrivateData.cpp)
fm_internal_add_test_qml_module(unitTestsQmlModule qmlUnitTests/main_module.cpp)
fm_internal_add_test_qml_rootctx(unitTestsQmlRootCtx qmlUnitTests/main_rootCtx.cpp)

#
# Black-box tests
#

fm_internal_add_test(emptyAppName blackBox/emptyAppName.cpp)
set_tests_properties(emptyAppName
                     PROPERTIES
                       PASS_REGULAR_EXPRESSION "cannot safely isolate the store. Aborting"
                       FAIL_REGULAR_EXPRESSION "^file://([a-zA-Z]:)*(/.*)?\n")

fm_internal_add_test(noInstance blackBox/noInstance.cpp)
set_tests_properties(noInstance
                     PROPERTIES
                       PASS_REGULAR_EXPRESSION "No instance constructed" FAIL_REGULAR_EXPRESSION
                       "^file://([a-zA-Z]:)*(/.*)?FileManTests/libTest/store/\n")

fm_internal_add_test(doubleInstance blackBox/doubleInstance.cpp)
set_tests_properties(doubleInstance
                     PROPERTIES
                       PASS_REGULAR_EXPRESSION "only one instance.*exist" FAIL_REGULAR_EXPRESSION
                       "^file://([a-zA-Z]:)*(/.*)?FileManTests/libTest/store/\n")

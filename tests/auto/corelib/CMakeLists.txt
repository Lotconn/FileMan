add_definitions(-DQUICK_TEST_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
add_subdirectory(global/)
add_subdirectory(private/)

fm_internal_add_test_qml_module(autoTestsQmlModule SOURCES shared/main_module.cpp)
fm_internal_add_test_qml_rootctx(autoTestsQmlRootCtx SOURCES shared/main_rootCtx.cpp)

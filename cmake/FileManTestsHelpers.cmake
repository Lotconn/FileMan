macro(fm_internal_generate_test_flags __COMPILE_FLAGS)
  if(compile_msvc)
    list(APPEND ${__COMPILE_FLAGS} /WE4834)
  else()
    list(APPEND ${__COMPILE_FLAGS} -Werror=unused-result -Wno-self-assign-overloaded -Wno-self-move)
  endif()
endmacro()

macro(fm_internal_add_test TESTNAME)
  cmake_parse_arguments(_FM_TEST "" "" "SOURCES" ${ARGN})

  if(NOT _FM_TEST_SOURCES)
    message(FATAL_ERROR "fm_internal_add_test(${TESTNAME}): SOURCES is required")
  endif()

  # create an executable in which the tests will be stored
  qt_add_executable(${TESTNAME} ${_FM_TEST_SOURCES})
  qt_generate_deploy_app_script(TARGET ${TESTNAME} OUTPUT_SCRIPT deploy_script
                                NO_UNSUPPORTED_PLATFORM_ERROR)
  # fmt: off
  set_target_properties(${TESTNAME}
                        PROPERTIES
                          CXX_EXTENSIONS OFF
                          CXX_STANDARD 20
                          CXX_STANDARD_REQUIRED ON
                          CXX_VISIBILITY_PRESET hidden
                          VISIBILITY_INLINES_HIDDEN ON
                          WIN32_EXECUTABLE TRUE
                          MACOSX_BUNDLE TRUE)
  # fmt: on
  fm_internal_generate_test_flags(compile_flags)
  target_compile_options(${TESTNAME} PRIVATE "${compile_flags}")
  target_link_libraries(${TESTNAME}
                        PRIVATE
                          Qt::Core Qt::Test Qt::TestPrivate Lotconn::FileMan Lotconn::FileManPrivate
  )
  target_link_options(${TESTNAME} PRIVATE "${linker_flags}")
  add_test(NAME ${TESTNAME} COMMAND ${CMAKE_COMMAND} -E env $<TARGET_FILE:${TESTNAME}>)

  install(TARGETS ${TESTNAME}
          BUNDLE DESTINATION .
          RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
          LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
  install(SCRIPT ${deploy_script})
endmacro()

macro(fm_internal_add_test_qml_module TESTNAME)
  cmake_parse_arguments(_FM_TEST "" "" "SOURCES" ${ARGN})

  if(NOT _FM_TEST_SOURCES)
    message(FATAL_ERROR "fm_internal_add_test_qml_module(${TESTNAME}): SOURCES is required")
  endif()

  string(REGEX REPLACE "^.*-" "" uri_name ${TESTNAME})
  qt_add_executable(${TESTNAME} ${_FM_TEST_SOURCES})
  qt_add_qml_module(${TESTNAME} URI ${uri_name} DEPENDENCIES Lotconn.FileMan)
  # fmt: off
  set_target_properties(${TESTNAME}
                        PROPERTIES
                          CXX_EXTENSIONS OFF
                          CXX_STANDARD 20
                          CXX_STANDARD_REQUIRED ON
                          CXX_VISIBILITY_PRESET hidden
                          VISIBILITY_INLINES_HIDDEN ON
                          WIN32_EXECUTABLE TRUE
                          MACOSX_BUNDLE TRUE)
  # fmt: on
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
  target_link_options(${TESTNAME} PRIVATE "${linker_flags}")

  add_test(
    NAME ${TESTNAME}
    COMMAND ${CMAKE_COMMAND} -E env "QT_QPA_PLATFORM=offscreen" $<TARGET_FILE:${TESTNAME}>)
endmacro()

macro(fm_internal_add_test_qml_rootctx TESTNAME)
  cmake_parse_arguments(_FM_TEST "" "" "SOURCES" ${ARGN})

  if(NOT _FM_TEST_SOURCES)
    message(FATAL_ERROR "fm_internal_add_test_qml_rootctx(${TESTNAME}): SOURCES is required")
  endif()

  qt_add_executable(${TESTNAME} ${_FM_TEST_SOURCES})
  # fmt: off
  set_target_properties(${TESTNAME}
                        PROPERTIES
                          CXX_EXTENSIONS OFF
                          CXX_STANDARD 20
                          CXX_STANDARD_REQUIRED ON
                          CXX_VISIBILITY_PRESET hidden
                          VISIBILITY_INLINES_HIDDEN ON
                          WIN32_EXECUTABLE TRUE
                          MACOSX_BUNDLE TRUE)
  # fmt: on
  target_compile_options(${TESTNAME} PRIVATE "${compile_flags}")
  target_link_libraries(${TESTNAME} PRIVATE Qt::Qml Qt::QuickTest Lotconn::FileMan)
  target_link_options(${TESTNAME} PRIVATE "${linker_flags}")
  add_test(
    NAME ${TESTNAME}
    COMMAND ${CMAKE_COMMAND} -E env "QT_QPA_PLATFORM=offscreen" $<TARGET_FILE:${TESTNAME}>)
endmacro()

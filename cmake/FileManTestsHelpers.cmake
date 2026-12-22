macro(fm_internal_add_test TESTNAME)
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
  target_link_options(${TESTNAME} PRIVATE "${linker_flags}")
  add_test(NAME ${TESTNAME} COMMAND ${CMAKE_COMMAND} -E env $<TARGET_FILE:${TESTNAME}>)

  install(TARGETS ${TESTNAME}
          BUNDLE DESTINATION .
          RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
          LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
  install(SCRIPT ${deploy_script})
endmacro()

macro(fm_internal_add_test_qml_module TESTNAME SOURCES)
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
  target_link_options(${TESTNAME} PRIVATE "${linker_flags}")

  add_test(
    NAME ${TESTNAME}
    COMMAND ${CMAKE_COMMAND} -E env "QT_QPA_PLATFORM=offscreen" $<TARGET_FILE:${TESTNAME}>)
endmacro()

macro(fm_internal_add_test_qml_rootctx TESTNAME SOURCES)
  qt_add_executable(${TESTNAME} ${SOURCES})
  target_compile_options(${TESTNAME} PRIVATE "${compile_flags}")
  target_link_libraries(${TESTNAME} PRIVATE Qt::Qml Qt::QuickTest Lotconn::FileMan)
  target_link_options(${TESTNAME} PRIVATE "${linker_flags}")
  add_test(
    NAME ${TESTNAME}
    COMMAND ${CMAKE_COMMAND} -E env "QT_QPA_PLATFORM=offscreen" $<TARGET_FILE:${TESTNAME}>)
endmacro()

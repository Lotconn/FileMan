fm_internal_add_test(tst_add_file_t SOURCES tst_add_file_t.cpp)
fm_internal_add_test(tst_rm_file_t SOURCES tst_rm_file_t.cpp)
fm_internal_add_test(tst_FileMan SOURCES tst_FileMan.cpp)

fm_internal_add_test(tst_FileMan_destroyInstance SOURCES crashtests/tst_FileMan_destroyInstance.cpp)
set_tests_properties(tst_FileMan_destroyInstance
                     PROPERTIES PASS_REGULAR_EXPRESSION "No instance constructed")

fm_internal_add_test(tst_FileMan_doubleInstance SOURCES crashtests/tst_FileMan_doubleInstance.cpp)
set_tests_properties(tst_FileMan_doubleInstance
                     PROPERTIES PASS_REGULAR_EXPRESSION "only one instance.*exist")

fm_internal_add_test(tst_FileMan_emptyAppName SOURCES crashtests/tst_FileMan_emptyAppName.cpp)
set_tests_properties(tst_FileMan_emptyAppName
                     PROPERTIES PASS_REGULAR_EXPRESSION "cannot safely isolate the store. Aborting")

fm_internal_add_test(tst_FileMan_noInstance SOURCES crashtests/tst_FileMan_noInstance.cpp)
set_tests_properties(tst_FileMan_noInstance
                     PROPERTIES PASS_REGULAR_EXPRESSION "No instance constructed")

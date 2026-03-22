message(VERBOSE "Tests: ${ENABLE_CLOG_TESTS} Fetching cunit")


add_cross_test(clog-tests clog_tests.c clog cunit)
add_executable(demo demo.c)
target_link_libraries(demo PRIVATE clog)
#target_include_directories(demo PRIVATE ${PROJECT_SOURCE_DIR}/include)
#
#add_executable(clog-tests clog_tests.c)
#target_link_libraries(clog-tests PRIVATE clog cunit)
#target_include_directories(clog-tests PRIVATE ${PROJECT_SOURCE_DIR}/include)
#
#add_test(NAME clog-tests COMMAND clog-tests)

#install(TARGETS demo clog-tests
#        RUNTIME DESTINATION ${PROJECT_SOURCE_DIR}/output/unittests/)
enable_testing()

find_package(cmocka CONFIG REQUIRED)

file(GLOB UNIT_SRCS "unit/*.c")
add_executable(unit_tests ${UNIT_SRCS})
target_link_libraries(stash PRIVATE cmocka::cmocka unit_tests)
add_test(NAME unit_tests COMMAND unit_tests)

#file(GLOB FEATURE_SRCS "feature/*.c")
#add_executable(feature_tests ${FEATURE_SRCS})
#target_link_libraries(feature_tests PRIVATE cmocka::cmocka stash_lib)
#add_test(NAME feature_tests COMMAND feature_tests)
#
#file(GLOB CLI_SRCS "cli/*.c")
#add_executable(cli_tests ${CLI_SRCS})
#target_link_libraries(cli_tests PRIVATE cmocka::cmocka stash_lib)
#add_test(NAME cli_tests COMMAND cli_tests)

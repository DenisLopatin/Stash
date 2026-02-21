enable_testing()

find_package(cmocka CONFIG REQUIRED)

add_executable(unit_tests unit/parser.c)
add_test(NAME unit_tests COMMAND unit_tests)
target_link_libraries(unit_tests PRIVATE cmocka::cmocka memory arguments)

#add_executable(feature_tests feature/test.c)
#add_test(NAME feature_tests COMMAND feature_tests)
#target_link_libraries(feature_tests PRIVATE cmocka::cmocka interactors)
#
#add_executable(cli_tests cli/test.c)
#add_test(NAME cli_tests COMMAND cli_tests)
#target_link_libraries(cli_tests PRIVATE cmocka::cmocka interactors)

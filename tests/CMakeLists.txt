enable_testing()

find_package(cmocka CONFIG REQUIRED)

add_test(NAME unit_tests COMMAND unit_tests)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/unit)

#enable_testing()
#
#find_package(cmocka CONFIG REQUIRED)
#
#add_executable(unit_tests unit/tests.c)
#add_library(router_tests unit/router/router.spec.c)
#add_library(tools_tests unit/tools/concatenate.spec.c)
#
#add_test(NAME unit_tests COMMAND unit_tests)
#
#target_link_libraries(unit_tests PRIVATE router_tests tools_tests)
#target_link_libraries(router_tests PUBLIC cmocka::cmocka router commands)
#target_link_libraries(tools_tests PUBLIC cmocka::cmocka tools)
#
#target_include_directories(router_tests PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/unit/router)
#target_include_directories(router_tests PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/unit/tools)

#add_executable(feature_tests feature/test.c)
#add_test(NAME feature_tests COMMAND feature_tests)
#target_link_libraries(feature_tests PRIVATE cmocka::cmocka interactors)
#
#add_executable(cli_tests cli/test.c)
#add_test(NAME cli_tests COMMAND cli_tests)
#target_link_libraries(cli_tests PRIVATE cmocka::cmocka interactors)

enable_testing()

find_package(cmocka CONFIG REQUIRED)

add_test(NAME unit_tests COMMAND unit_tests)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/unit)

add_test(NAME integration_tests COMMAND integration_tests)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/integration)

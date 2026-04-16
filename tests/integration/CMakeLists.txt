add_executable(integration_tests ${CMAKE_CURRENT_SOURCE_DIR}/tests.c)

add_library(
  bootstrap_tests
    bootstrap/bootstrap.spec.c
    bootstrap/bootstrap.setup.c
    bootstrap/bootstrap.teardown.c
)

target_link_libraries(integration_tests PRIVATE bootstrap_tests fs_tests memory_tests)
target_link_libraries(bootstrap_tests PUBLIC cmocka::cmocka bootstrap environment)

target_include_directories(bootstrap_tests INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/bootstrap)

add_executable(integration_tests ${CMAKE_CURRENT_SOURCE_DIR}/tests.c)
add_library(
  fs_tests
    fs/file.success.spec.c
    fs/file.null.spec.c
    fs/dir,success.spec.c
    fs/dir.null.spec.c
)

target_link_libraries(integration_tests PRIVATE fs_tests)
target_link_libraries(fs_tests PUBLIC cmocka::cmocka fs)

target_include_directories(fs_tests INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/fs)

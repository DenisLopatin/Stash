add_executable(integration_tests ${CMAKE_CURRENT_SOURCE_DIR}/tests.c)

add_library(
  fs_tests
    fs/file.success.spec.c
    fs/file.null.spec.c
    fs/dir.success.spec.c
    fs/dir.null.spec.c
        fs/file.system.setup.c
        fs/file.system.teardown.c
)
add_library(
  memory_tests
    memory/allocate.memory.spec.c
    memory/distribute.memory.spec.c
    memory/reallocate.memory.spec.c
    memory/repay.memory.spec.c
    memory/repayment.memory.spec.c
)

target_link_libraries(integration_tests PRIVATE fs_tests memory_tests)
target_link_libraries(fs_tests PUBLIC cmocka::cmocka fs)
target_link_libraries(memory_tests PUBLIC cmocka::cmocka memory errors)

target_include_directories(fs_tests INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/fs)
target_include_directories(memory_tests INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/memory)

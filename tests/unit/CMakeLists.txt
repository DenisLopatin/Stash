add_executable(unit_tests ${CMAKE_CURRENT_SOURCE_DIR}/tests.c)
add_library(router_tests ${CMAKE_CURRENT_SOURCE_DIR}/router/router.spec.c)
add_library(
  tools_tests
    tools/concatenate.empty.spec.c
    tools/concatenate.nullptr.spec.c
    tools/concatenate.allocate.spec.c
    tools/concatenate.basic.spec.c
)

target_link_libraries(unit_tests PRIVATE router_tests tools_tests)
target_link_libraries(router_tests PUBLIC cmocka::cmocka router commands)
target_link_libraries(tools_tests PUBLIC cmocka::cmocka tools)

target_include_directories(router_tests PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/router)
target_include_directories(router_tests PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/tools)

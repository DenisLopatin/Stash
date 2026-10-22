add_executable(unit_tests ${CMAKE_CURRENT_SOURCE_DIR}/tests.c)
add_library(
  router_tests
    router/router.config.spec.c
    router/router.create.spec.c
    router/router.delete.spec.c
    router/router.drop.spec.c
    router/router.export.spec.c
    router/router.get.spec.c
    router/router.help.spec.c
    router/router.info.spec.c
    router/router.inspire.spec.c
    router/router.migrate.spec.c
    router/route.not.found.spec.c
    router/router.optimize.spec.c
    router/router.put.spec.c
    router/router.redo.spec.c
    router/router.remove.spec.c
    router/router.rename.spec.c
    router/router.restore.spec.c
    router/router.search.spec.c
    router/router.show.spec.c
    router/router.undo.spec.c
    router/router.use.spec.c
    router/router.version.spec.c
    router/router.view.spec.c
    router/route.empty.spec.c
    router/router.open.spec.c
)
add_library(
  tools_tests
    tools/nullable.nullptr.spec.c
    tools/nullable.defined.spec.c
    tools/measure.success.spec.c
    tools/measure.failed.spec.c
    tools/measure.nullptr.spec.c
    tools/resursable.success.spec.c
    tools/resursable.failed.spec.c
    tools/resursable.nullptr.spec.c
)

target_link_libraries(unit_tests PUBLIC iniparser-static PRIVATE router_tests tools_tests)
target_link_libraries(router_tests PUBLIC cmocka::cmocka router commands types)
target_link_libraries(tools_tests PUBLIC cmocka::cmocka tools types)

target_include_directories(unit_tests PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/router)
target_include_directories(unit_tests PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/tools)

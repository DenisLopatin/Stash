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
  commands_test
    commands/command.clean.spec.c
    commands/command.config.spec.c
    commands/command.create.spec.c
    commands/command.delete.spec.c
    commands/command.drop.spec.c
    commands/command.export.spec.c
    commands/command.get.spec.c
    commands/command.help.spec.c
    commands/command.info.spec.c
    commands/command.inspire.spec.c
    commands/command.migrate.spec.c
    commands/command.nullable.spec.c
    commands/command.optimize.spec.c
    commands/command.put.spec.c
    commands/command.redo.spec.c
    commands/command.remove.spec.c
    commands/command.rename.spec.c
    commands/command.restore.spec.c
    commands/command.show.spec.c
    commands/command.undo.spec.c
    commands/command.use.spec.c
    commands/command.version.spec.c
    commands/command.view.spec.c
)
add_library(
  tools_tests
    tools/nullable.nullptr.spec.c
    tools/nullable.defined.spec.c
    tools/ini.get.user.spec.c
    tools/ini.get.history.spec.c
    tools/ini.get.database.spec.c
    tools/ini.get.tables.spec.c
)

target_link_libraries(unit_tests PRIVATE router_tests commands_test tools_tests)
target_link_libraries(router_tests PUBLIC cmocka::cmocka router commands types)
target_link_libraries(commands_test PUBLIC cmocka::cmocka commands types)
target_link_libraries(tools_tests PUBLIC cmocka::cmocka tools types)

target_include_directories(unit_tests PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/router)
target_include_directories(unit_tests PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/tools)

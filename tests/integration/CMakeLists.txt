add_executable(integration_tests ${CMAKE_CURRENT_SOURCE_DIR}/tests.c)

add_library(
  bootstrap_tests
    bootstrap/bootstrap.spec.c
    bootstrap/bootstrap.setup.c
    bootstrap/bootstrap.teardown.c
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

target_link_libraries(integration_tests PRIVATE bootstrap_tests commands_test)
target_link_libraries(bootstrap_tests PUBLIC cmocka::cmocka bootstrap types)
target_link_libraries(commands_test PUBLIC cmocka::cmocka commands types)

target_include_directories(bootstrap_tests INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/bootstrap)

add_executable(integration_tests ${CMAKE_CURRENT_SOURCE_DIR}/tests.c)

add_library(
  bootstrap_tests
    bootstrap/bootstrap.spec.c
    bootstrap/bootstrap.setup.c
    bootstrap/bootstrap.teardown.c
)

add_library(
  commands_tests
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
    commands/command.search.spec.c
    commands/command.show.spec.c
    commands/command.undo.spec.c
    commands/command.use.spec.c
    commands/command.version.spec.c
    commands/command.view.spec.c
)

add_library(
  validators_tests
    validators/validator.config.spec.c
    validators/validator.create.spec.c
    validators/validator.delete.spec.c
    validators/validator.drop.spec.c
    validators/validator.export.spec.c
    validators/validator.get.spec.c
    validators/validator.help.spec.c
    validators/validator.info.spec.c
    validators/validator.inspire.spec.c
    validators/validator.migrate.spec.c
    validators/validator.open.spec.c
    validators/validator.optimize.spec.c
    validators/validator.put.spec.c
    validators/validator.redo.spec.c
    validators/validator.remove.spec.c
    validators/validator.rename.spec.c
    validators/validator.restore.spec.c
    validators/validator.search.spec.c
    validators/validator.show.spec.c
    validators/validator.undo.spec.c
    validators/validator.use.spec.c
    validators/validator.version.spec.c
    validators/validator.view.spec.c
)

target_link_libraries(integration_tests PRIVATE bootstrap_tests commands_tests validators_tests)
target_link_libraries(bootstrap_tests PUBLIC cmocka::cmocka bootstrap types)
target_link_libraries(commands_tests PUBLIC cmocka::cmocka commands types)
target_link_libraries(validators_tests PUBLIC cmocka::cmocka validators types)

target_include_directories(bootstrap_tests INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/bootstrap)

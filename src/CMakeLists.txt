add_library(types INTERFACE)
add_library(
  validators STATIC
    validators/validator_use.c
    validators/validator_create.c
    validators/validator_delete.c
    validators/validator_drop.c
    validators/validator_restore.c
    validators/validator_rename.c
    validators/validator_view.c
    validators/validator_migrate.c
    validators/validator_info.c
        validators/validator_get.c
    validators/validator_put.c
    validators/validator_remove.c
    validators/validator_search.c
    validators/validator_open.c
    validators/validator_show.c
    validators/validator_redo.c
    validators/validator_undo.c
        validators/validator_optimize.c
        validators/validator_optimize.h
        validators/validator_export.c
        validators/validator_export.h
        validators/validator_config.c
        validators/validator_config.h
        validators/validator_help.c
        validators/validator_help.h
        validators/validator_version.c
        validators/validator_version.h
        validators/validator_inspire.c
        validators/validator_inspire.h
)
add_library(app STATIC app/app_setup.c app/app_exec.c app/app_exec.h)
add_library(archivist STATIC archivist/json.c archivist/tar.c)
add_library(router STATIC router/router.c router/routes.c)
add_library(autocomplete STATIC autocomplete/autocomplete.c)
add_library(
  bootstrap STATIC
    bootstrap/bootstrap.c
    bootstrap/producer/producer.c
    bootstrap/producer/root/producer_root.c
    bootstrap/producer/infrastructure/producer_config.c
    bootstrap/producer/infrastructure/producer_logging.c
    bootstrap/producer/infrastructure/producer_history.c
    bootstrap/producer/infrastructure/producer_storage.c
    bootstrap/producer/tables/producer_main_migration.c
    bootstrap/producer/infrastructure/producer_archive.c
)
add_library(spellchecking STATIC spellchecking/levenshtein.c)
add_library(tools STATIC tools/nullable.c tools/measure.c tools/crc32.c tools/resursable.c)
add_library(
  commands STATIC
    commands/cmd_config.c
    commands/cmd_create.c
    commands/cmd_delete.c
    commands/cmd_drop.c
    commands/cmd_export.c
    commands/cmd_get.c
    commands/cmd_help.c
    commands/cmd_info.c
    commands/cmd_inspire.c
    commands/cmd_migrate.c
    commands/cmd_not_found.c
    commands/cmd_optimize.c
    commands/cmd_put.c
    commands/cmd_redo.c
    commands/cmd_remove.c
    commands/cmd_rename.c
    commands/cmd_restore.c
    commands/cmd_search.c
    commands/cmd_show.c
    commands/cmd_undo.c
    commands/cmd_use.c
    commands/cmd_version.c
    commands/cmd_view.c
    commands/cmd_open.c
)

target_link_libraries(app PRIVATE bootstrap router types)
target_link_libraries(validators PRIVATE iniparser-static bootstrap tools types)
target_link_libraries(commands PRIVATE types)
target_link_libraries(router PRIVATE commands validators types)
target_link_libraries(bootstrap PRIVATE tools types)
target_link_libraries(tools PRIVATE bootstrap types)

target_include_directories(app PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/app)
target_include_directories(validators PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/validators)
target_include_directories(types INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/types)
target_include_directories(bootstrap PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/bootstrap)
target_include_directories(tools PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/tools)
target_include_directories(router PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/router)
target_include_directories(commands PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/commands)

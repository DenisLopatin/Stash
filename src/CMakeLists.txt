add_library(errors STATIC errors/errors.c)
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
    bootstrap/producer/tables/producer_scheme_migration.c
)
add_library(
  environment STATIC
    environment/location.c
    environment/environment.c
)
add_library(fs STATIC fs/file.c fs/folder.c)
add_library(memory STATIC memory/allocate.c memory/distribute.c memory/repay.c memory/reallocate.c memory/repayment.c)
add_library(spellchecking STATIC spellchecking/levenshtein.c)
add_library(tools STATIC tools/concatenate.c tools/nullable.c)
add_library(
  commands STATIC
    commands/cmd_clean.c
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
    commands/cmd_show.c
    commands/cmd_undo.c
    commands/cmd_use.c
    commands/cmd_version.c
    commands/cmd_view.c
    commands/cmd_open.c
)

target_link_libraries(environment PRIVATE fs tools)
target_link_libraries(router PRIVATE commands)
target_link_libraries(bootstrap PRIVATE environment memory fs tools)
target_link_libraries(tools PRIVATE memory)
target_link_libraries(fs PRIVATE tools)
target_link_libraries(memory PRIVATE errors)

target_include_directories(environment PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/environment)
target_include_directories(errors PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/errors)
target_include_directories(memory PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/memory)
target_include_directories(fs PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/fs)
target_include_directories(bootstrap PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/bootstrap ${CMAKE_CURRENT_SOURCE_DIR}/types)
target_include_directories(tools PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/tools)
target_include_directories(router PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/router ${CMAKE_CURRENT_SOURCE_DIR}/types)
target_include_directories(commands PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/commands ${CMAKE_CURRENT_SOURCE_DIR}/types)

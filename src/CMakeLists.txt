add_library(archivist STATIC archivist/json.c archivist/tar.c)
add_library(router STATIC router/router.c router/routes.c)
add_library(autocomplete STATIC autocomplete/autocomplete.c)
add_library(
  bootstrap STATIC
    bootstrap/bootstrap.c
    bootstrap/creator/config_creator.c
    bootstrap/creator/config_creator.h
    bootstrap/creator/history_creator.c
    bootstrap/creator/history_creator.h
    bootstrap/creator/storage_creator.c
    bootstrap/creator/storage_creator.h
    bootstrap/creator/entity/main_migration.c
    bootstrap/creator/entity/main_migration.h
    bootstrap/creator/entity/schema_migration.c
    bootstrap/creator/entity/schema_migration.h
)
add_library(config STATIC config/history.c config/preset.c)
add_library(fs STATIC fs/file.c fs/folder.c)
add_library(memory STATIC memory/allocate.c memory/distribute.c memory/repay.c memory/reallocate.c memory/repayment.c)
add_library(spellchecking STATIC spellchecking/levenshtein.c)
add_library(tools STATIC tools/concatenate.c)
add_library(
  commands STATIC
    commands/clean.c
    commands/config.c
    commands/create.c
    commands/delete.c
    commands/drop.c
    commands/export.c
    commands/get.c
    commands/help.c
    commands/info.c
    commands/inspire.c
    commands/migrate.c
    commands/nullable.c
    commands/optimize.c
    commands/put.c
    commands/redo.c
    commands/remove.c
    commands/rename.c
    commands/restore.c
    commands/show.c
    commands/undo.c
    commands/use.c
    commands/version.c
    commands/view.c
)

target_link_libraries(router PRIVATE commands)
target_link_libraries(bootstrap PRIVATE memory fs)
target_link_libraries(tools PRIVATE memory)
target_link_libraries(fs PRIVATE tools)

target_include_directories(memory PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/memory)
target_include_directories(fs PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/fs)
target_include_directories(bootstrap PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/bootstrap ${CMAKE_CURRENT_SOURCE_DIR}/bootstrap/data)
target_include_directories(bootstrap PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/bootstrap/creator ${CMAKE_CURRENT_SOURCE_DIR}/bootstrap/creator/entity)
target_include_directories(tools PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/tools)
target_include_directories(router PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/router ${CMAKE_CURRENT_SOURCE_DIR}/types)
target_include_directories(commands PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/commands ${CMAKE_CURRENT_SOURCE_DIR}/types)

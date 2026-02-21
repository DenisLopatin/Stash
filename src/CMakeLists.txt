add_library(archivist STATIC archivist/json.c archivist/tar.c)
add_library(arguments STATIC arguments/parser.c)
add_library(autocomplete STATIC autocomplete/autocomplete.c)
add_library(config STATIC config/history.c config/preset.c)
add_library(handlers STATIC handlers/on-parser-handler.c)
add_library(memory STATIC memory/allocate.c memory/distribute.c memory/repay.c)
add_library(presentation STATIC presentation/console.c)
add_library(spellchecking STATIC spellchecking/levenshtein.c)
add_library(commander STATIC commander/commander.c)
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
    commands/migrate.c
    commands/optimize.c
    commands/put.c
    commands/redo.c
    commands/remove.c
    commands/rename.c
    commands/restore.c
    commands/undo.c
    commands/use.c
    commands/version.c
    commands/view.c
)

target_link_libraries(arguments PRIVATE memory handlers)

target_include_directories(memory PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/memory)
target_include_directories(arguments PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/arguments)
target_include_directories(handlers PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/handlers)

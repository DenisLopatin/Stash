add_library(archivist STATIC archivist/enroll.c archivist/archive.c archivist/dump.c archivist/json.c)
add_library(arguments STATIC arguments/parser.c)
add_library(autocomplete STATIC autocomplete/autocomplete.c)
add_library(config STATIC config/history.c config/preset.c)
add_library(interactors STATIC interactors/keyboard.c)
add_library(io STATIC io/reading.c io/writing.c io/removing.c)
add_library(memory STATIC memory/allocate.c memory/distribute.c memory/repay.c)
add_library(presentation STATIC presentation/console.c)
add_library(spellchecking STATIC spellchecking/levenshtein.c)
add_library(
        commands STATIC
        commands/clean.c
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
        commands/restore.c
        commands/undo.c
        commands/view.c
)

target_link_libraries(stash PRIVATE archivist)
target_link_libraries(stash PRIVATE arguments)
target_link_libraries(stash PRIVATE autocomplete)
target_link_libraries(stash PRIVATE commands)
target_link_libraries(stash PRIVATE config)
target_link_libraries(stash PRIVATE interactors)
target_link_libraries(stash PRIVATE io)
target_link_libraries(stash PRIVATE memory)
target_link_libraries(stash PRIVATE presentation)
target_link_libraries(stash PRIVATE spellchecking)

add_library(
    commands STATIC
        clean.c
        create.c
        delete.c
        drop.c
        export.c
        get.c
        help.c
        info.c
        migrate.c
        optimize.c
        put.c
        remove.c
        restore.c
        view.c
)

target_link_libraries(stash PRIVATE commands)

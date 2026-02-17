add_library(arguments STATIC parser.c)

target_link_libraries(stash PRIVATE arguments)

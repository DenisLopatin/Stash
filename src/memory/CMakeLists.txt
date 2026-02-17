add_library(memory STATIC xalloc.c xcalloc.c xfree.c)

target_link_libraries(stash PRIVATE memory)

add_library(io STATIC reading.c writing.c removing.c)

target_link_libraries(stash PRIVATE io)

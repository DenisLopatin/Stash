add_library(archivist STATIC enroll.c archive.c dump.c json.c)

target_link_libraries(stash PRIVATE archivist)

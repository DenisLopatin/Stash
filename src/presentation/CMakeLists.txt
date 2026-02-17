add_library(presentation STATIC console.c)

target_link_libraries(stash PRIVATE presentation)

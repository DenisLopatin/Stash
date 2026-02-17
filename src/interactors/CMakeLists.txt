add_library(interactors STATIC history.c preset.c)

target_link_libraries(stash PRIVATE interactors)

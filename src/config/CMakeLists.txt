add_library(config STATIC history.c preset.c)

target_link_libraries(stash PRIVATE config)

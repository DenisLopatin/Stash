add_library(autocomplete STATIC autocomplete.c)

target_link_libraries(stash PRIVATE autocomplete)

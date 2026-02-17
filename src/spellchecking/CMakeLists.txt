add_library(spellchecking STATIC levenshtein.c)

target_link_libraries(stash PRIVATE spellchecking)

#include "reallocate.h"

#include <stdio.h>

void* reallocate(void * entity, const size_t size) {
  void * pointer = realloc(entity, size);

  if (pointer == nullptr) {
    printf("Cannot reallocate memory for entity. It was requested: %lu", size);

    exit(71);
  }

  return pointer;
}

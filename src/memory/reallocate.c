#include "reallocate.h"

#include <stdio.h>

void* reallocate(void * entity, const size_t size, char ** error) {
  void * pointer = realloc(entity, size);

  if (pointer == nullptr) {
    *error = "Cannot reallocate memory for entity.";

    return nullptr;
  }

  return pointer;
}

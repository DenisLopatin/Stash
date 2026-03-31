#include "allocate.h"

#include <math.h>
#include <stdlib.h>

#include "errors.h"

void * allocate(size_t const quantity, char ** error) {
  if (quantity >= 1024ULL * 1024 * 1024) {
    *error = errors.MemoryAllocateError;

    return nullptr;
  }

  void * pointer = malloc(quantity);

  if (pointer == NULL) {
    *error = errors.MemoryAllocateError;

    return nullptr;
  }

  return pointer;
}

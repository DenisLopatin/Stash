#include "distribute.h"

#include <stdio.h>
#include <stdlib.h>

#include "errors.h"

void * distribute(const size_t quantity, const size_t bytes, char ** error) {
  if (quantity * bytes >= 1024ULL * 1024 * 1024) {
    *error = errors.MemoryAllocateError;

    return nullptr;
  }

  void * pointer = calloc(quantity, bytes);

  if (pointer == NULL) {
    *error = errors.MemoryAllocateError;

    return nullptr;
  }

  return pointer;
}

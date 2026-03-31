#include "reallocate.h"

#include "errors.h"

void * reallocate(void * entity, const size_t quantity, char ** error) {
  if (quantity >= 1024ULL * 1024 * 1024) {
    *error = errors.MemoryReallocateError;

    return nullptr;
  }

  void * pointer = realloc(entity, quantity);

  if (pointer == nullptr) {
    *error = errors.MemoryReallocateError;

    return nullptr;
  }

  return pointer;
}

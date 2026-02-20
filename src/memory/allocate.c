#include <stdlib.h>
#include "allocate.h"

void * allocate(size_t const quantity) {
  void * memory = malloc(quantity);

  if (memory == NULL) {
    exit(1);
  }

  return memory;
}

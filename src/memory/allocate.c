#include <stdlib.h>
#include <stdio.h>

#include "allocate.h"

void * allocate(size_t const quantity) {
  void * memory = malloc(quantity);

  if (memory == NULL) {
    printf("There is not enough memory to execute the command. It was requested: %lu", quantity);

    exit(71);
  }

  return memory;
}

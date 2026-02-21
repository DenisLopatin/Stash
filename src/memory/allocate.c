#include <stdlib.h>
#include <stdio.h>

#include "allocate.h"

void * allocate(size_t const quantity) {
  void * memory = malloc(quantity);

  if (memory == NULL) {
    const auto message = "There is not enough memory to execute the command. It was requested: %i";

    printf(message, quantity);

    exit(71);
  }

  return memory;
}

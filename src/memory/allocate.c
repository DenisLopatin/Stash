#include <stdlib.h>
#include <stdio.h>

#include "allocate.h"

void * allocate(size_t const quantity, char ** error) {
  void * memory = malloc(quantity);

  if (memory == NULL) {
    *error = "There is not enough memory to execute the command.";

    return nullptr;
  }

  return memory;
}

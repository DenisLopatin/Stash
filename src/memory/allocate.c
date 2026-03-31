#include <stdlib.h>
#include <stdio.h>

#include "allocate.h"

void * allocate(size_t const quantity, char ** error) {
  void * pointer = malloc(quantity);

  if (pointer == NULL) {
    *error = "There is not enough memory to execute the command.";

    return nullptr;
  }

  return pointer;
}

#include <stdlib.h>
#include <stdio.h>

#include "distribute.h"

void * distribute(const size_t quantity, const size_t bytes, char ** error) {
  void * memory = calloc(quantity, bytes);

  if (memory == NULL) {
    *error = "There is not enough memory to execute the command.";

    return nullptr;
  }

  return memory;
}

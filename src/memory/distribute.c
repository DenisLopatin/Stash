#include <stdlib.h>
#include <stdio.h>

#include "distribute.h"

void * distribute(const size_t quantity, const size_t bytes, char ** error) {
  void * pointer = calloc(quantity, bytes);

  if (pointer == NULL) {
    *error = "There is not enough memory to execute the command.";

    return nullptr;
  }

  return pointer;
}

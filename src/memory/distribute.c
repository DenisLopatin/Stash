#include <stdlib.h>
#include <stdio.h>

#include "distribute.h"

void * distribute(const size_t quantity, const size_t bytes) {
  void * memory = calloc(quantity, bytes);

  if (memory == NULL) {
    const auto message = "There is not enough memory to execute the command. It was requested: %i";

    printf(message, quantity * bytes);

    exit(71);
  }

  return memory;
}

#include <stdlib.h>
#include <stdio.h>

#include "on-parser-handler.h"

void * on_parser_handler(const char * const message, const int available_memory) {
  fprintf(stderr, message, available_memory);

  exit(71);
}

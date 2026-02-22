#include <stdio.h>
#include <stdlib.h>

#include "on-command-handler.h"

void * on_parser_handler(const char * const message, const int code) {
  fprintf(stderr, message, code);

  exit(code);
}

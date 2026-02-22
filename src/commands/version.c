#include <stdio.h>

#include "version.h"

void version([[maybe_unused]] int argc, [[maybe_unused]] const char * const argv[]) {
  char const * const message = "stash version 0.0.1";

  puts(message);
}

#include "version.h"

#include <stdio.h>

int version([[maybe_unused]] int argc, [[maybe_unused]] const char * const argv[]) {
  char const * const message = "stash version 0.0.1\n"
    "\tThis is free software: you can modify and distribute it\n"
    "\tThere are NO GUARANTEES within the limits of the current legislation\n\n"
    "\tAuthor: Denis Lopatin\n"
    "\tSource code: https://github.com/DenisLopatin/stash\n";

  puts(message);

  return 0;
}

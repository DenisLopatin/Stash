#include "cmd_version.h"

#include <stdio.h>
#include <sysexits.h>

#include "colors.h"

int cmd_version([[maybe_unused]] int argc, [[maybe_unused]] const char * const argv[],
                [[maybe_unused]] App * const app) {
  char const * const message =
      ANSI_COLOR_MAGENTA "stash version 0.0.1\n" ANSI_COLOR_RESET
                         "\tThis is free software: you can modify and distribute it\n"
                         "\tThere are NO GUARANTEES within the limits of the current legislation\n\n"
                         "\tAuthor: Denis Lopatin\n" ANSI_COLOR_CYAN
                         "\tSource code: https://github.com/DenisLopatin/stash\n" ANSI_COLOR_RESET;

  puts(message);

  return EX_OK;
}

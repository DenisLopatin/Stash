#include "cmd_not_found.h"

#include <stdio.h>
#include <sysexits.h>

#include "colors.h"

int cmd_not_found([[maybe_unused]] int argc, [[maybe_unused]] const char * const argv[],
                  [[maybe_unused]] App * const app) {
  const char * const message = ANSI_COLOR_RED "Command not found\n" ANSI_COLOR_RESET ANSI_COLOR_GREEN
                                              "\tUse --help command to get help\n" ANSI_COLOR_RESET ANSI_COLOR_CYAN
                                              "\tGood Luck!\n" ANSI_COLOR_RESET;

  puts(message);

  return EX_USAGE;
}

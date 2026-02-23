#include "nullable.h"

#include <stdio.h>

int nullable([[maybe_unused]] int argc, [[maybe_unused]] const char * const argv[]) {
  const char * const message =
      "Command not found\n"
      "\tUse --help command to get help\n"
      "\tGood Luck!\n";

  puts(message);

  return 0;
}

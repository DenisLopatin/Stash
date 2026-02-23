#include "nullable.h"

#include <stdio.h>

void nullable([[maybe_unused]] int argc, [[maybe_unused]] const char * const argv[], [[maybe_unused]] handler handler) {
  const char * const message =
      "Command not found\n"
      "\tUse --help command to get help\n"
      "\tGood Luck!\n";

  puts(message);
}

#include "validator_help.h"

#include <string.h>
#include <sysexits.h>

bool validator_help(const int argc, [[maybe_unused]] const char * const argv[], Routing * const routing,
                    [[maybe_unused]] const App app) {
  if (argc != 1) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  const char * const arg = argv[0];

  if (strncmp(arg, "help", strlen(arg)) != 0 && strncmp(arg, "--help", strlen(arg)) != 0 &&
      strncmp(arg, "-h", strlen(arg)) != 0) {
    routing->message = "Incorrect argument passed for the command, allowed: `help`, `--help` or `-h`.";
    routing->code = EX_USAGE;

    return false;
  }

  return true;
}

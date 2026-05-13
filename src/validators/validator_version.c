#include "validator_version.h"

#include <sysexits.h>

bool validator_help(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc != 1) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  return true;
}

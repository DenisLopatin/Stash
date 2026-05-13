#include "validator_inspire.h"

#include <sysexits.h>

bool validator_inspire(const int argc, [[maybe_unused]] const char * const argv[], Routing * const routing,
                       [[maybe_unused]] const App app) {
  if (argc != 1) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  return true;
}

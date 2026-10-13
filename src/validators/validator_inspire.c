#include "validator_inspire.h"

#include <sysexits.h>

#include "validator_messages.h"

bool validator_inspire(const int argc, [[maybe_unused]] const char * const argv[], Routing * const routing,
                       [[maybe_unused]] const App * const app) {
  if (argc != 1) {
    routing->message = STASH_MSG_INCORRECT_ARGC;
    routing->code = EX_USAGE;

    return false;
  }

  return true;
}

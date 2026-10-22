#include "validator_version.h"

#include <sysexits.h>

#include "validator_messages.h"

bool validator_version(const int argc, [[maybe_unused]] const char * const argv[], [[maybe_unused]] App app) {
  if (argc != 1) {
    app.error.message = STASH_MSG_INCORRECT_ARGC;
    app.error.code = EX_USAGE;

    return false;
  }

  return true;
}

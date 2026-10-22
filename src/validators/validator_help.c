#include "validator_help.h"

#include <string.h>
#include <sysexits.h>

#include "validator_messages.h"

bool validator_help(const int argc, [[maybe_unused]] const char * const argv[], [[maybe_unused]] App app) {
  if (argc != 1) {
    app.error.message = STASH_MSG_INCORRECT_ARGC;
    app.error.code = EX_USAGE;

    return false;
  }

  const char * const arg = argv[0];

  if (strncmp(arg, "help", strlen(arg)) != 0 && strncmp(arg, "--help", strlen(arg)) != 0 &&
      strncmp(arg, "-h", strlen(arg)) != 0) {
    app.error.message = STASH_VALIDATOR_MSG_HELP_INVALID;
    app.error.code = EX_USAGE;

    return false;
  }

  return true;
}

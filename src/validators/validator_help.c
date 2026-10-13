#include "validator_help.h"

#include <string.h>
#include <sysexits.h>

#include "validator_messages.h"

bool validator_help(const int argc, [[maybe_unused]] const char * const argv[], Routing * const routing,
                    [[maybe_unused]] const App * const app) {
  if (argc != 1) {
    routing->message = STASH_MSG_INCORRECT_ARGC;
    routing->code = EX_USAGE;

    return false;
  }

  const char * const arg = argv[0];

  if (strncmp(arg, "help", strlen(arg)) != 0 && strncmp(arg, "--help", strlen(arg)) != 0 &&
      strncmp(arg, "-h", strlen(arg)) != 0) {
    routing->message = STASH_VALIDATOR_MSG_HELP_INVALID;
    routing->code = EX_USAGE;

    return false;
  }

  return true;
}

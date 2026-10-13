#include "validator_show.h"

#include <string.h>
#include <sysexits.h>

#include "validator_messages.h"

bool validator_show(const int argc, [[maybe_unused]] const char * const argv[], Routing * const routing,
                    [[maybe_unused]] const App * const app) {
  if (argc != 2) {
    routing->message = STASH_MSG_INCORRECT_ARGC;
    routing->code = EX_USAGE;

    return false;
  }

  const char * const target = argv[1];

  if (strcmp(target, "tables") != 0 && strcmp(target, "history") != 0 && strcmp(target, "logs") != 0) {
    routing->message = STASH_VALIDATOR_MSG_SHOW_INVALID;
    routing->code = EX_USAGE;

    return false;
  }

  return true;
}

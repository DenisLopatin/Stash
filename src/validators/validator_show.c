#include "validator_show.h"

#include <string.h>
#include <sysexits.h>

#include "validator_messages.h"

bool validator_show(const int argc, [[maybe_unused]] const char * const argv[], [[maybe_unused]] App app) {
  if (argc != 2) {
    app.error.message = STASH_MSG_INCORRECT_ARGC;
    app.error.code = EX_USAGE;

    return false;
  }

  const char * const target = argv[1];

  if (strcmp(target, "tables") != 0 && strcmp(target, "history") != 0 && strcmp(target, "logs") != 0) {
    app.error.message = STASH_VALIDATOR_MSG_SHOW_INVALID;
    app.error.code = EX_USAGE;

    return false;
  }

  return true;
}

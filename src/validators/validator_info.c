#include "validator_info.h"

#include <limits.h>
#include <sysexits.h>
#include <unistd.h>

#include "validator_messages.h"

bool validator_info(const int argc, [[maybe_unused]] const char * const argv[], [[maybe_unused]] App app) {
  if (argc == 1) {
    return true;
  }

  if (argc > 2) {
    app.error.message = STASH_MSG_INCORRECT_ARGC;
    app.error.code = EX_USAGE;

    return false;
  }

  char path[PATH_MAX];
  const char * const table = argv[1];

  const int characters = snprintf(path, PATH_MAX, "%s/%s.db", app.location.storage, table);

  if (characters >= PATH_MAX) {
    app.error.message = STASH_VALIDATOR_MSG_CREATE_PATH_LENGTH_EXCEEDED;
    app.error.code = EX_USAGE;

    return false;
  }

  if (access(path, F_OK) != 0) {
    app.error.message = STASH_MSG_TABLE_NOT_EXISTS;
    app.error.code = EX_NOINPUT;

    return false;
  }

  if (access(path, R_OK) != 0) {
    app.error.message = STASH_MSG_NOPERM;
    app.error.code = EX_NOPERM;

    return false;
  }

  return true;
}

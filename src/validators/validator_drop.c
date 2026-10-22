#include "validator_drop.h"

#include <limits.h>
#include <string.h>
#include <sysexits.h>
#include <unistd.h>

#include "validator_messages.h"

bool validator_drop(const int argc, const char * const argv[], App app) {
  if (argc == 1 || argc > 3) {
    app.error.message = STASH_MSG_INCORRECT_ARGC;
    app.error.code = EX_USAGE;

    return false;
  }

  if (argc == 3) {
    const char * const force = "--force";

    if (strcmp(argv[2], force) != 0) {
      app.error.message = STASH_VALIDATOR_MSG_DROP_FORCE_EXPECTED;
      app.error.code = EX_USAGE;

      return false;
    }
  }

  char path[PATH_MAX];
  const char * const table = argv[1];

  const int characters = snprintf(path, PATH_MAX, "%s/%s.db", app.location.storage, table);

  if (characters >= PATH_MAX) {
    app.error.message = STASH_VALIDATOR_MSG_CREATE_PATH_LENGTH_EXCEEDED;
    app.error.code = EX_USAGE;

    return false;
  }

  const char * const current_table = app.ini.tables_current;

  if (strcmp(table, current_table) == 0) {
    app.error.message = STASH_VALIDATOR_MSG_DROP_PRIMARY;
    app.error.code = EX_USAGE;

    return false;
  }

  if (access(path, F_OK) != 0) {
    app.error.message = STASH_MSG_TABLE_NOT_EXISTS;
    app.error.code = EX_NOINPUT;

    return false;
  }

  if (access(path, W_OK) != 0) {
    app.error.message = STASH_MSG_NOPERM;
    app.error.code = EX_NOPERM;

    return false;
  }

  return true;
}

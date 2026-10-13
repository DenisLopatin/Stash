#include "validator_drop.h"

#include <limits.h>
#include <string.h>
#include <sysexits.h>
#include <unistd.h>

#include "validator_messages.h"

bool validator_drop(const int argc, const char * const argv[], Routing * const routing, const App * const app) {
  if (argc == 1 || argc > 3) {
    routing->message = STASH_MSG_INCORRECT_ARGC;
    routing->code = EX_USAGE;

    return false;
  }

  if (argc == 3) {
    constexpr int force_length = 7;
    const char * const force = "--force";

    if (strncmp(argv[2], force, force_length) != 0) {
      routing->message = STASH_VALIDATOR_MSG_DROP_FORCE_EXPECTED;
      routing->code = EX_USAGE;

      return false;
    }
  }

  char path[PATH_MAX];
  const char * const table = argv[1];

  snprintf(path, PATH_MAX, "%s/%s.db", app->location.storage, table);

  const char * const current_table = app->ini.tables_primary;

  if (strcmp(table, current_table) == 0) {
    routing->message = STASH_VALIDATOR_MSG_DROP_PRIMARY;
    routing->code = EX_USAGE;

    return false;
  }

  if (access(path, F_OK) != 0) {
    routing->message = STASH_MSG_TABLE_NOT_EXISTS;
    routing->code = EX_CANTCREAT;

    return false;
  }

  if (access(path, W_OK) != 0) {
    routing->message = STASH_MSG_NOPERM;
    routing->code = EX_NOPERM;

    return false;
  }

  return true;
}

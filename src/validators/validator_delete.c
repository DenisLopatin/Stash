#include "validator_delete.h"

#include <linux/limits.h>
#include <sysexits.h>
#include <unistd.h>

#include "validator_messages.h"

bool validator_delete(const int argc, const char * const argv[], Routing * const routing, const App * const app) {
  if (argc != 2) {
    routing->message = STASH_MSG_INCORRECT_ARGC;
    routing->code = EX_USAGE;

    return false;
  }

  char path[PATH_MAX];
  const char * const table = argv[1];

  snprintf(path, PATH_MAX, "%s/%s.db", app->location.storage, table);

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

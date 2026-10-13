#include "validator_rename.h"

#include <limits.h>
#include <string.h>
#include <sysexits.h>
#include <unistd.h>

#include "validator_messages.h"

bool validator_rename(const int argc, const char * const argv[], Routing * const routing, const App * const app) {
  if (argc != 3) {
    routing->message = STASH_MSG_INCORRECT_ARGC;
    routing->code = EX_USAGE;

    return false;
  }

  constexpr int max_table_length = 255;

  char path[PATH_MAX];
  const char * const table = argv[1];
  const char * const new_name = argv[2];

  if (strlen(new_name) > max_table_length) {
    routing->message = STASH_VALIDATOR_MSG_CREATE_TABLE_LENGTH_EXCEEDED;
    routing->code = EX_USAGE;

    return false;
  }

  snprintf(path, PATH_MAX, "%s/%s.db", app->location.storage, table);

  if (access(path, F_OK) != 0) {
    routing->message = STASH_MSG_TABLE_NOT_EXISTS;
    routing->code = EX_CANTCREAT;

    return false;
  }

  if (access(path, R_OK) != 0) {
    routing->message = STASH_MSG_NOPERM;
    routing->code = EX_NOPERM;

    return false;
  }

  return true;
}

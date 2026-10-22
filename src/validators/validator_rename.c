#include "validator_rename.h"

#include <limits.h>
#include <string.h>
#include <sysexits.h>
#include <unistd.h>

#include "validator_messages.h"

bool validator_rename(const int argc, const char * const argv[], App app) {
  if (argc != 3) {
    app.error.message = STASH_MSG_INCORRECT_ARGC;
    app.error.code = EX_USAGE;

    return false;
  }

  constexpr int max_table_length = 255;

  char origin[PATH_MAX];
  char destination[PATH_MAX];
  const char * const table = argv[1];
  const char * const new_name = argv[2];

  if (strcmp(new_name, "main") == 0) {
    app.error.message = STASH_VALIDATOR_MSG_MAIN_TABLE_RENAME_DISALLOW;
    app.error.code = EX_USAGE;

    return false;
  }

  if (strlen(new_name) > max_table_length) {
    app.error.message = STASH_VALIDATOR_MSG_CREATE_TABLE_LENGTH_EXCEEDED;
    app.error.code = EX_USAGE;

    return false;
  }

  const int characters_from = snprintf(origin, PATH_MAX, "%s/%s.db", app.location.storage, table);
  const int characters_to = snprintf(destination, PATH_MAX, "%s/%s.db", app.location.storage, new_name);

  if (characters_from >= PATH_MAX || characters_to >= PATH_MAX) {
    app.error.message = STASH_VALIDATOR_MSG_CREATE_PATH_LENGTH_EXCEEDED;
    app.error.code = EX_USAGE;

    return false;
  }

  if (access(destination, F_OK) == 0) {
    app.error.message = STASH_MSG_TABLE_ALREADY_EXISTS;
    app.error.code = EX_CANTCREAT;

    return false;
  }

  if (access(origin, F_OK) != 0) {
    app.error.message = STASH_MSG_TABLE_NOT_EXISTS;
    app.error.code = EX_NOINPUT;

    return false;
  }

  if (access(origin, W_OK) != 0) {
    app.error.message = STASH_MSG_NOPERM;
    app.error.code = EX_NOPERM;

    return false;
  }

  return true;
}

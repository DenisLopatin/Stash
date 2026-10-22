#include "validator_migrate.h"

#include <linux/limits.h>
#include <string.h>
#include <sysexits.h>
#include <unistd.h>

#include "validator_messages.h"

bool validator_migrate(const int argc, const char * const argv[], App app) {
  if (argc != 3) {
    app.error.message = STASH_MSG_INCORRECT_ARGC;
    app.error.code = EX_USAGE;

    return false;
  }

  char old_table_path[PATH_MAX];
  char new_table_path[PATH_MAX];
  const char * const old_table = argv[1];
  const char * const new_table = argv[2];

  const int characters_from = snprintf(old_table_path, PATH_MAX, "%s/%s.db", app.location.storage, old_table);
  const int characters_to = snprintf(new_table_path, PATH_MAX, "%s/%s.db", app.location.storage, new_table);

  if (strcmp(old_table, new_table) == 0) {
    app.error.message = STASH_VALIDATOR_MSG_MIGRATE_ORIGIN_SHOULD_NOT_BE_EQUAL_DEST;
    app.error.code = EX_USAGE;

    return false;
  }

  if (characters_from >= PATH_MAX || characters_to >= PATH_MAX) {
    app.error.message = STASH_VALIDATOR_MSG_CREATE_PATH_LENGTH_EXCEEDED;
    app.error.code = EX_USAGE;

    return false;
  }

  if (access(old_table_path, F_OK) != 0) {
    app.error.message = STASH_VALIDATOR_MSG_MIGRATE_ORIGIN_NOT_EXISTS;
    app.error.code = EX_CANTCREAT;

    return false;
  }

  if (access(new_table_path, F_OK) != 0) {
    app.error.message = STASH_VALIDATOR_MSG_MIGRATE_DEST_NOT_EXISTS;
    app.error.code = EX_CANTCREAT;

    return false;
  }

  if (access(old_table_path, R_OK) != 0 || access(old_table_path, W_OK) != 0) {
    app.error.message = STASH_MSG_NOPERM;
    app.error.code = EX_NOPERM;

    return false;
  }

  return true;
}

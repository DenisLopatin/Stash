#include "validator_restore.h"

#include <linux/limits.h>
#include <sysexits.h>
#include <unistd.h>

#include "validator_messages.h"

bool validator_restore(const int argc, const char * const argv[], App app) {
  if (argc != 2) {
    app.error.message = STASH_MSG_INCORRECT_ARGC;
    app.error.code = EX_USAGE;

    return false;
  }

  char archive_path[PATH_MAX];
  char table_path[PATH_MAX];
  const char * const archive = argv[1];

  const int characters_from = snprintf(archive_path, PATH_MAX, "%s/%s.tar.gz", app.location.archive, archive);
  const int characters_to = snprintf(table_path, PATH_MAX, "%s/%s.db", app.location.storage, archive);

  if (characters_from >= PATH_MAX || characters_to >= PATH_MAX) {
    app.error.message = STASH_VALIDATOR_MSG_CREATE_PATH_LENGTH_EXCEEDED;
    app.error.code = EX_USAGE;

    return false;
  }

  if (access(table_path, F_OK) == 0) {
    app.error.message = STASH_MSG_TABLE_ALREADY_EXISTS;
    app.error.code = EX_CANTCREAT;

    return false;
  }

  if (access(archive_path, F_OK) != 0 || access(archive_path, R_OK) != 0) {
    app.error.message = STASH_VALIDATOR_MSG_RESTORE_NOT_ARCHIVED;
    app.error.code = EX_CANTCREAT;

    return false;
  }

  return true;
}

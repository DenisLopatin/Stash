#include "validator_export.h"

#include <dirent.h>
#include <string.h>
#include <sysexits.h>

#include "validator_messages.h"

bool validator_export(const int argc, const char * const argv[], App app) {
  if (argc != 4) {
    app.error.message = STASH_MSG_INCORRECT_ARGC;
    app.error.code = EX_USAGE;

    return false;
  }

  const char * const export_table = argv[1];
  const char * const export_path = argv[2];
  const char * const export_ext = argv[3];
  char table[PATH_MAX];

  DIR * path = opendir(export_path);

  if (path == nullptr) {
    app.error.message = STASH_VALIDATOR_MSG_EXPORT_DIR_NOT_EXISTS;
    app.error.code = EX_USAGE;

    return false;
  }

  if (strcmp(export_ext, "--tar") != 0 && strcmp(export_ext, "--json") != 0) {
    app.error.message = STASH_VALIDATOR_MSG_EXPORT_EXTENSION_INVALID;
    app.error.code = EX_USAGE;

    closedir(path);

    return false;
  }

  const int characters = snprintf(table, PATH_MAX, "%s/%s.db", app.location.storage, export_table);

  if (characters >= PATH_MAX) {
    app.error.message = STASH_VALIDATOR_MSG_CREATE_PATH_LENGTH_EXCEEDED;
    app.error.code = EX_USAGE;

    closedir(path);

    return false;
  }

  FILE * storage = fopen(table, "r");

  if (storage == nullptr) {
    app.error.message = STASH_MSG_CANT_OPEN_TABLE;
    app.error.code = EX_IOERR;

    closedir(path);

    return false;
  }

  fclose(storage);
  closedir(path);

  return true;
}

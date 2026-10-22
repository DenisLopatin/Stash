#include "validator_optimize.h"

#include <sysexits.h>

#include "validator_messages.h"

bool validator_optimize(const int argc, [[maybe_unused]] const char * const argv[], App app) {
  if (argc < 1 || argc > 2) {
    app.error.message = STASH_MSG_INCORRECT_ARGC;
    app.error.code = EX_USAGE;

    return false;
  }

  if (argc == 1) {
    return true;
  }

  char table[PATH_MAX];
  const char * const passed_table = argv[1];

  const int characters = snprintf(table, PATH_MAX, "%s/%s.db", app.location.storage, passed_table);

  if (characters >= PATH_MAX) {
    app.error.message = STASH_VALIDATOR_MSG_CREATE_PATH_LENGTH_EXCEEDED;
    app.error.code = EX_USAGE;

    return false;
  }

  FILE * storage = fopen(table, "rb");

  if (storage == nullptr) {
    app.error.message = STASH_MSG_CANT_OPEN_TABLE;
    app.error.code = EX_IOERR;

    return false;
  }

  fclose(storage);

  return true;
}

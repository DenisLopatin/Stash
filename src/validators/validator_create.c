#include "validator_create.h"

#include <linux/limits.h>
#include <stdlib.h>
#include <string.h>
#include <sysexits.h>
#include <unistd.h>

#include "validator_messages.h"

bool validator_create(const int argc, const char * const argv[], Routing * const routing, const App * const app) {
  if (argc == 1 || argc > 3) {
    routing->message = STASH_MSG_INCORRECT_ARGC;
    routing->code = EX_USAGE;

    return false;
  }

  if (argc == 3) {
    constexpr int varchar_length = 10;

    const char * varchar_size = argv[2];
    const char * varchar = "--varchar=";
    const char * value = varchar_size + varchar_length;

    if (strncmp(varchar_size, varchar, varchar_length) != 0) {
      routing->message = STASH_VALIDATOR_MSG_CREATE_VARCHAR_FORMAT;
      routing->code = EX_USAGE;

      return false;
    }

    if (*value < '0' || *value > '9') {
      routing->message = STASH_VALIDATOR_MSG_CREATE_VARCHAR_NUMERIC;
      routing->code = EX_USAGE;

      return false;
    }

    char * end_ptr;
    const long int numeric = strtol(value, &end_ptr, 10);

    if (*end_ptr != '\0') {
      routing->message = STASH_VALIDATOR_MSG_CREATE_VARCHAR_NUMERIC;
      routing->code = EX_USAGE;

      return false;
    }

    if (numeric != 0 && numeric != 64 && numeric != 128 && numeric != 256) {
      routing->message = STASH_VALIDATOR_MSG_CREATE_VARCHAR_ALLOWED;
      routing->code = EX_USAGE;

      return false;
    }
  }

  char path[PATH_MAX];
  const char * const table = argv[1];
  constexpr int max_table_length = 255;

  if (strlen(table) > max_table_length) {
    routing->message = STASH_VALIDATOR_MSG_CREATE_TABLE_LENGTH_EXCEEDED;
    routing->code = EX_USAGE;

    return false;
  }

  const int characters = snprintf(path, PATH_MAX, "%s/%s.db", app->location.storage, table);

  if (characters >= PATH_MAX) {
    routing->message = STASH_VALIDATOR_MSG_CREATE_PATH_LENGTH_EXCEEDED;
    routing->code = EX_USAGE;

    return false;
  }

  if (access(path, F_OK) == 0) {
    routing->message = STASH_MSG_TABLE_ALREADY_EXISTS;
    routing->code = EX_CANTCREAT;

    return false;
  }

  return true;
}

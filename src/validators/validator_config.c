#include "validator_config.h"

#include <stdlib.h>
#include <string.h>
#include <sysexits.h>

#include "validator_messages.h"

bool validator_config(const int argc, const char * const argv[], App app) {
  if (argc != 3) {
    app.error.message = STASH_MSG_INCORRECT_ARGC;
    app.error.code = EX_USAGE;

    return false;
  }

  const char * const directive = argv[1];
  const char * const value = argv[2];
  const size_t value_length = strlen(value);

  if (strcmp(directive, "name") == 0) {
    constexpr int max_name_length = 50;

    if (value_length > max_name_length) {
      app.error.message = STASH_VALIDATOR_MSG_CONFIG_NAME_TOO_LONG;
      app.error.code = EX_USAGE;

      return false;
    }

    return true;
  }

  if (strcmp(directive, "history") == 0) {
    if (strcmp(value, "enable") == 0 || strcmp(value, "disable") == 0) {
      return true;
    }

    char * end_ptr;
    const long numeric = strtol(value, &end_ptr, 10);

    if (numeric > 0 && numeric < 100000 && end_ptr != nullptr) {
      return true;
    }

    app.error.message = STASH_VALIDATOR_MSG_CONFIG_HISTORY_INVALID;
    app.error.code = EX_USAGE;

    return false;
  }

  if (strcmp(directive, "tables") == 0) {
    char * end_ptr;
    const long numeric = strtol(value, &end_ptr, 10);

    if (numeric <= 0 || numeric > 100) {
      app.error.message = STASH_VALIDATOR_MSG_CONFIG_TABLES_LIMIT;
      app.error.code = EX_USAGE;

      return false;
    }

    if (*end_ptr == '\0') {
      return true;
    }

    if (strcmp(end_ptr, "MiB") != 0 && strcmp(end_ptr, "MB") != 0) {
      app.error.message = STASH_VALIDATOR_MSG_CONFIG_TABLES_SIZE_SUFFIX;
      app.error.code = EX_USAGE;

      return false;
    }

    return true;
  }

  if (strcmp(directive, "main") == 0) {
    char table[PATH_MAX];

    const int characters = snprintf(table, PATH_MAX, "%s/%s.db", app.location.storage, value);

    if (characters >= PATH_MAX) {
      app.error.message = STASH_VALIDATOR_MSG_CREATE_PATH_LENGTH_EXCEEDED;
      app.error.code = EX_USAGE;

      return false;
    }

    FILE * storage = fopen(table, "r");

    if (storage == nullptr) {
      app.error.message = STASH_MSG_TABLE_NOT_EXISTS;
      app.error.code = EX_NOINPUT;

      return false;
    }

    fclose(storage);

    return true;
  }

  app.error.message = STASH_VALIDATOR_MSG_CONFIG_UNKNOWN_DIRECTIVE;
  app.error.code = EX_USAGE;

  return false;
}

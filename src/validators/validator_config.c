#include "validator_config.h"

#include <stdlib.h>
#include <string.h>
#include <sysexits.h>

#include "validator_messages.h"

bool validator_config(const int argc, const char * const argv[], Routing * const routing, const App * const app) {
  if (argc != 3) {
    routing->message = STASH_MSG_INCORRECT_ARGC;
    routing->code = EX_USAGE;

    return false;
  }

  const char * const directive = argv[1];
  const char * const value = argv[2];
  const size_t value_length = strlen(value);

  if (strcmp(directive, "name") == 0) {
    constexpr int max_name_length = 50;

    if (value_length > max_name_length) {
      routing->message = STASH_VALIDATOR_MSG_CONFIG_NAME_TOO_LONG;
      routing->code = EX_USAGE;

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

    if (numeric > 0 && numeric < 100000) {
      return true;
    }

    routing->message = STASH_VALIDATOR_MSG_CONFIG_HISTORY_INVALID;
    routing->code = EX_USAGE;

    return false;
  }

  if (strcmp(directive, "tables") == 0) {
    char * end_ptr;
    const long numeric = strtol(value, &end_ptr, 10);

    if (numeric <= 0 || numeric > 100) {
      routing->message = STASH_VALIDATOR_MSG_CONFIG_TABLES_LIMIT;
      routing->code = EX_USAGE;

      return false;
    }

    if (*end_ptr == '\0') {
      return true;
    }

    if (strcmp(end_ptr, "MiB") != 0 && strcmp(end_ptr, "MB") != 0) {
      routing->message = STASH_VALIDATOR_MSG_CONFIG_TABLES_SIZE_SUFFIX;
      routing->code = EX_USAGE;

      return false;
    }

    return true;
  }

  if (strcmp(directive, "main") == 0) {
    constexpr int max_table_name = 255;
    char table[max_table_name];

    snprintf(table, max_table_name, "%s/%s.db", app->location.storage, value);

    FILE * storage = fopen(table, "r");

    if (storage == nullptr) {
      routing->message = STASH_MSG_TABLE_NOT_EXISTS;
      routing->code = EX_IOERR;

      return false;
    }

    fclose(storage);

    return true;
  }

  routing->message = STASH_VALIDATOR_MSG_CONFIG_UNKNOWN_DIRECTIVE;
  routing->code = EX_USAGE;

  return false;
}

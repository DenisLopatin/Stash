#include "validator_config.h"

#include <linux/limits.h>
#include <stdlib.h>
#include <string.h>
#include <sysexits.h>
#include <unistd.h>

bool validator_config(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc != 3) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  const char * const directive = argv[1];
  const char * const value = argv[2];
  const size_t value_length = strlen(value);

  if (strcmp(directive, "name") == 0) {
    constexpr int max_name_length = 50;

    if (value_length > max_name_length) {
      routing->message = "The maximum length of a user name cannot exceed 50 bytes.";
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

    routing->message =
        "Incorrect `history` argument has been passed. Expected `enable`, `disable` or numeric value"
        "greater than 0 and less than 100000";
    routing->code = EX_USAGE;

    return false;
  }

  if (strcmp(directive, "tables") == 0) {
    char * end_ptr;
    const long numeric = strtol(value, &end_ptr, 10);

    if (numeric <= 0 || numeric > 100) {
      routing->message = "The maximum size of tables is 100MiB, and the maximum number of tables is 100.";
      routing->code = EX_USAGE;

      return false;
    }

    if (*end_ptr == '\0') {
      return true;
    }

    if (strcmp(end_ptr, "MiB") != 0 && strcmp(end_ptr, "MB") != 0) {
      routing->message = "The correct designations for setting the table size are mebibytes: MiB or MB";
      routing->code = EX_USAGE;

      return false;
    }

    return true;
  }

  if (strcmp(directive, "main") == 0) {
    constexpr int max_table_name = 255;
    char table[max_table_name];

    snprintf(table, max_table_name, "%s/%s.db", app.location.storage, value);

    FILE * storage = fopen(table, "r");

    if (storage == nullptr) {
      routing->message = "The table is not exists";
      routing->code = EX_IOERR;

      return false;
    }

    fclose(storage);

    return true;
  }

  routing->message = "Incorrect command provided. Please see `stash help` for more details";
  routing->code = EX_USAGE;

  return false;
}

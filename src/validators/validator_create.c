#include "validator_create.h"

#include <linux/limits.h>
#include <stdlib.h>
#include <string.h>
#include <sysexits.h>
#include <unistd.h>

bool validator_create(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc == 1 || argc > 3) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  if (argc == 3) {
    constexpr int varchar_length = 10;

    const char * varchar_size = argv[2];
    const char * varchar = "--varchar=";
    const char * value = varchar_size + varchar_length;

    if (strncmp(varchar_size, varchar, varchar_length) != 0) {
      routing->message = "The passed argument is incorrect: it should be `varchar=[size]`.";
      routing->code = EX_USAGE;

      return false;
    }

    if (*value < '0' || *value > '9') {
      routing->message = "The passed argument is incorrect: it should be numeric value.";
      routing->code = EX_USAGE;

      return false;
    }

    char * end_ptr;
    const long int numeric = strtol(value, &end_ptr, 10);

    if (*end_ptr != '\0') {
      routing->message = "The passed argument is incorrect: it should be numeric value.";
      routing->code = EX_USAGE;

      return false;
    }

    if (numeric != 0 && numeric != 64 && numeric != 128 && numeric != 256) {
      routing->message = "The passed argument is incorrect: it should be numeric value like 0, 64, 128, 256.";
      routing->code = EX_USAGE;

      return false;
    }
  }

  char path[PATH_MAX];
  const char * const table = argv[1];
  constexpr int max_table_length = 255;

  if (strlen(table) > max_table_length) {
    routing->message = "The table exceed the maximum possible length.";
    routing->code = EX_USAGE;

    return false;
  }

  const int characters = snprintf(path, PATH_MAX, "%s/%s.db", app.location.storage, table);

  if (characters >= PATH_MAX) {
    routing->message = "The path exceed the maximum possible length.";
    routing->code = EX_USAGE;

    return false;
  }

  if (access(path, F_OK) == 0) {
    routing->message = "The table is already exists.";
    routing->code = EX_CANTCREAT;

    return false;
  }

  return true;
}

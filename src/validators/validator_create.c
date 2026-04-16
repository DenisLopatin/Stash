#include "validator_create.h"

#include <linux/limits.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "notifier.h"

bool validator_create(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc == 1 || argc > 3) {
    routing->message = notifier.validator_incorrect_arguments_count.message;
    routing->code = notifier.validator_incorrect_arguments_count.code;

    return false;
  }

  if (argc == 3) {
    constexpr int varchar_length = 8;

    const char * varchar_arg = argv[2];
    const char * varchar = "varchar=";
    const char * value = varchar_arg + varchar_length;

    if (strncmp(varchar_arg, varchar, varchar_length) == 0) {
      routing->message = notifier.validator_incorrect_argument.message;
      routing->code = notifier.validator_incorrect_argument.code;

      return false;
    }

    char * end_ptr;
    const long numeric = strtol(value, &end_ptr, 10);

    if (*end_ptr != '\0') {
      routing->message = notifier.validator_incorrect_argument.message;
      routing->code = notifier.validator_incorrect_argument.code;

      return false;
    }

    if (numeric != 64 && numeric != 128 && numeric != 256 && numeric != 512 && numeric != 1024) {
      routing->message = notifier.validator_incorrect_argument.message;
      routing->code = notifier.validator_incorrect_argument.code;

      return false;
    }
  }

  char path[PATH_MAX];
  const char * const table = argv[1];
  constexpr int max_table_length = 255;

  if (strlen(table) > max_table_length) {
    routing->message = notifier.validator_table_accessible_length.message;
    routing->code = notifier.validator_table_accessible_length.code;

    return false;
  }

  const int characters = snprintf(path, PATH_MAX, "%s%s.db", app.location.storage, table);

  if (characters >= PATH_MAX) {
    routing->message = notifier.validator_path_accessible_length.message;
    routing->code = notifier.validator_path_accessible_length.code;

    return false;
  }

  if (access(path, F_OK) == 0) {
    routing->message = notifier.validator_table_already_exists.message;
    routing->code = notifier.validator_table_already_exists.code;

    return false;
  }

  return true;
}

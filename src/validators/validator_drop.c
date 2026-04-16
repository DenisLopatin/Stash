#include "validator_drop.h"

#include <limits.h>
#include <string.h>
#include <unistd.h>

#include "notifier.h"

bool validator_drop(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc == 1 || argc > 3) {
    routing->message = notifier.validator_incorrect_arguments_count.message;
    routing->code = notifier.validator_incorrect_arguments_count.code;

    return false;
  }

  if (argc == 3) {
    constexpr int force_length = 7;
    const char * const force = "--force";

    if (strncmp(argv[2], force, force_length) == 0) {
      routing->message = notifier.validator_incorrect_argument.message;
      routing->code = notifier.validator_incorrect_argument.code;

      return false;
    }
  }

  char path[PATH_MAX];
  const char * const table = argv[1];

  snprintf(path, PATH_MAX, "%s%s.db", app.location.storage, table);

  if (access(table, F_OK) != 0) {
    routing->message = notifier.validator_table_not_exists.message;
    routing->code = notifier.validator_table_not_exists.code;

    return false;
  }

  if (access(table, W_OK) != 0) {
    routing->message = notifier.validator_bad_permissions.message;
    routing->code = notifier.validator_bad_permissions.code;

    return false;
  }

  return true;
}

#include "validator_view.h"

#include <limits.h>
#include <unistd.h>

#include "notifier.h"

bool validator_view(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc == 1) {
    // TODO: check all tables
  }

  if (argc != 2) {
    routing->message = notifier.validator_incorrect_arguments_count.message;
    routing->code = notifier.validator_incorrect_arguments_count.code;

    return false;
  }

  char path[PATH_MAX];
  const char * const table = argv[1];

  snprintf(path, PATH_MAX, "%s%s.db", app.location.storage, table);

  if (access(table, F_OK) != 0) {
    routing->message = notifier.validator_table_not_exists.message;
    routing->code = notifier.validator_table_not_exists.code;

    return false;
  }

  if (access(table, R_OK) != 0) {
    routing->message = notifier.validator_bad_permissions.message;
    routing->code = notifier.validator_bad_permissions.code;

    return false;
  }

  return true;
}

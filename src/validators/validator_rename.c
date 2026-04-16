#include "validator_rename.h"

#include <limits.h>
#include <string.h>
#include <unistd.h>

#include "notifier.h"

bool validator_rename(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc != 3) {
    routing->message = notifier.validator_incorrect_arguments_count.message;
    routing->code = notifier.validator_incorrect_arguments_count.code;

    return false;
  }

  constexpr int max_table_length = 255;

  char path[PATH_MAX];
  const char * const table = argv[1];
  const char * const new_name = argv[2];

  if (strlen(new_name) > max_table_length) {
    routing->message = notifier.validator_table_accessible_length.message;
    routing->code = notifier.validator_table_accessible_length.code;

    return false;
  }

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

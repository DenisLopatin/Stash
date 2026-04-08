#include "validator_migrate.h"

#include <linux/limits.h>
#include <unistd.h>

#include "notifier.h"

bool validator_migrate(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc != 3) {
    routing->message = notifier.validator_incorrect_arguments_count.message;
    routing->code = notifier.validator_incorrect_arguments_count.code;

    return false;
  }

  char old_table_path[PATH_MAX];
  char new_table_path[PATH_MAX];
  const char * const old_table = argv[1];
  const char * const new_table = argv[2];

  snprintf(old_table_path, PATH_MAX, "%s%s.db", app.location.storage, old_table);
  snprintf(new_table_path, PATH_MAX, "%s%s.db", app.location.storage, new_table);

  if (access(old_table_path, F_OK) != 0) {
    routing->message = notifier.validator_origin_table_not_exists.message;
    routing->code = notifier.validator_origin_table_not_exists.code;

    return false;
  }

  if (access(new_table_path, F_OK) != 0) {
    routing->message = notifier.validator_destination_table_not_exists.message;
    routing->code = notifier.validator_destination_table_not_exists.code;

    return false;
  }

  if (access(old_table_path, R_OK) != 0) {
    routing->message = notifier.validator_bad_permissions.message;
    routing->code = notifier.validator_bad_permissions.code;

    return false;
  }

  if (access(old_table_path, W_OK) != 0) {
    routing->message = notifier.validator_bad_permissions.message;
    routing->code = notifier.validator_bad_permissions.code;

    return false;
  }

  return true;
}

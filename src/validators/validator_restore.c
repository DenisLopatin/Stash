#include "validator_restore.h"

#include <linux/limits.h>
#include <unistd.h>

#include "notifier.h"

bool validator_restore(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc != 2) {
    routing->message = notifier.validator_incorrect_arguments_count.message;
    routing->code = notifier.validator_incorrect_arguments_count.code;

    return false;
  }

  char archive_path[PATH_MAX];
  char table_path[PATH_MAX];
  const char * const archive = argv[1];

  snprintf(archive_path, PATH_MAX, "%s%s.tar.gz", app.location.archive, archive);
  snprintf(table_path, PATH_MAX, "%s%s.db", app.location.storage, archive);

  if (access(table_path, F_OK) == 0) {
    routing->message = notifier.validator_table_already_exists.message;
    routing->code = notifier.validator_table_already_exists.code;

    return false;
  }

  if (access(archive_path, F_OK) != 0) {
    routing->message = notifier.validator_table_not_exists.message;
    routing->code = notifier.validator_table_not_exists.code;

    return false;
  }

  if (access(archive_path, R_OK) != 0) {
    routing->message = notifier.validator_bad_permissions.message;
    routing->code = notifier.validator_bad_permissions.code;

    return false;
  }

  return true;
}

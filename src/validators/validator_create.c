#include "validator_create.h"

#include <linux/limits.h>
#include <string.h>
#include <unistd.h>

#include "notifier.h"

bool validator_create(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc != 2) {
    routing->message = notifier.validator_incorrect_arguments_count.message;
    routing->code = notifier.validator_incorrect_arguments_count.code;

    return false;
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

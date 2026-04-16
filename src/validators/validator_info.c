#include "validator_info.h"

#include <limits.h>
#include <unistd.h>

#include "notifier.h"

bool validator_info(const int argc, [[maybe_unused]] const char * const argv[], Routing * const routing,
                    [[maybe_unused]] const App app) {
  if (argc > 2) {
    routing->message = notifier.validator_incorrect_arguments_count.message;
    routing->code = notifier.validator_incorrect_arguments_count.code;

    return false;
  }

  if (argc == 2) {
    char path[PATH_MAX];
    const char * const table = argv[1];

    snprintf(path, PATH_MAX, "%s%s.db", app.location.storage, table);

    if (access(table, F_OK) != 0) {
      routing->message = notifier.validator_table_not_exists.message;
      routing->code = notifier.validator_table_not_exists.code;

      return false;
    }
  }

  return true;
}

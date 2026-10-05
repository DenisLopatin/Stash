#include "validator_migrate.h"

#include <linux/limits.h>
#include <sysexits.h>
#include <unistd.h>

bool validator_migrate(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc != 3) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  char old_table_path[PATH_MAX];
  char new_table_path[PATH_MAX];
  const char * const old_table = argv[1];
  const char * const new_table = argv[2];

  snprintf(old_table_path, PATH_MAX, "%s/%s.db", app.location.storage, old_table);
  snprintf(new_table_path, PATH_MAX, "%s/%s.db", app.location.storage, new_table);

  if (access(old_table_path, F_OK) != 0) {
    routing->message = "The origin table is not exists.";
    routing->code = EX_CANTCREAT;

    return false;
  }

  if (access(new_table_path, F_OK) != 0) {
    routing->message = "The destination table is not exists.";
    routing->code = EX_CANTCREAT;

    return false;
  }

  if (access(old_table_path, R_OK) != 0 || access(old_table_path, W_OK) != 0) {
    routing->message = "You do not have permission to manipulate this table.";
    routing->code = EX_NOPERM;

    return false;
  }

  return true;
}

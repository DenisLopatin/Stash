#include "validator_rename.h"

#include <limits.h>
#include <string.h>
#include <sysexits.h>
#include <unistd.h>

bool validator_rename(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc != 3) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  constexpr int max_table_length = 255;

  char path[PATH_MAX];
  const char * const table = argv[1];
  const char * const new_name = argv[2];

  if (strlen(new_name) > max_table_length) {
    routing->message = "The table exceed the maximum possible length.";
    routing->code = EX_USAGE;

    return false;
  }

  snprintf(path, PATH_MAX, "%s%s.db", app.location.storage, table);

  if (access(table, F_OK) != 0) {
    routing->message = "The table is not exists.";
    routing->code = EX_CANTCREAT;

    return false;
  }

  if (access(table, R_OK) != 0) {
    routing->message = "You do not have permission to manipulate this table.";
    routing->code = EX_NOPERM;

    return false;
  }

  return true;
}

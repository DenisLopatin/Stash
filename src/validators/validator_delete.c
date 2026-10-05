#include "validator_delete.h"

#include <dictionary.h>
#include <linux/limits.h>
#include <sysexits.h>
#include <unistd.h>

bool validator_delete(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc != 2) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  char path[PATH_MAX];
  const char * const table = argv[1];

  snprintf(path, PATH_MAX, "%s/%s.db", app.location.storage, table);

  if (access(path, F_OK) != 0) {
    routing->message = "The table is not exists.";
    routing->code = EX_CANTCREAT;

    return false;
  }

  if (access(path, W_OK) != 0) {
    routing->message = "You do not have permission to manipulate this table.";
    routing->code = EX_NOPERM;

    return false;
  }

  return true;
}

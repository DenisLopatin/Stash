#include "validator_restore.h"

#include <linux/limits.h>
#include <sysexits.h>
#include <unistd.h>

bool validator_restore(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc != 2) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  char archive_path[PATH_MAX];
  char table_path[PATH_MAX];
  const char * const archive = argv[1];

  snprintf(archive_path, PATH_MAX, "%s/%s.tar.gz", app.location.archive, archive);
  snprintf(table_path, PATH_MAX, "%s/%s.db", app.location.storage, archive);

  if (access(table_path, F_OK) == 0) {
    routing->message = "The table is already exists.";
    routing->code = EX_CANTCREAT;

    return false;
  }

  if (access(archive_path, F_OK) != 0 || access(archive_path, R_OK) != 0) {
    routing->message = "The table was not archived";
    routing->code = EX_CANTCREAT;

    return false;
  }

  return true;
}

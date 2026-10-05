#include "validator_drop.h"

#include <dictionary.h>
#include <iniparser.h>
#include <limits.h>
#include <string.h>
#include <sysexits.h>
#include <unistd.h>

bool validator_drop(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc == 1 || argc > 3) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  if (argc == 3) {
    constexpr int force_length = 7;
    const char * const force = "--force";

    if (strncmp(argv[2], force, force_length) != 0) {
      routing->message = "Incorrect argument was passed, expected `--force`";
      routing->code = EX_USAGE;

      return false;
    }
  }

  char path[PATH_MAX];
  const char * const table = argv[1];

  snprintf(path, PATH_MAX, "%s/%s.db", app.location.storage, table);

  const dictionary * const ini = iniparser_load(app.location.config);

  if (ini == nullptr) {
    routing->message = "The ini file is not found, check the path `/.config/stash/stash.ini`.";
    routing->code = EX_USAGE;

    return false;
  }

  const char * const current_table = iniparser_getstring(ini, "tables::primary", "main");

  if (strcmp(table, current_table) == 0) {
    routing->message = "The primary table cannot be dropped.";
    routing->code = EX_USAGE;

    return false;
  }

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

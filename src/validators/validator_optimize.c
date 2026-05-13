#include "validator_optimize.h"

#include <iniparser.h>
#include <sysexits.h>

bool validator_optimize(const int argc, [[maybe_unused]] const char * const argv[], Routing * routing, const App app) {
  if (argc < 2 || argc > 3) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  if (argc == 2) {
    return true;
  }

  constexpr int max_table_name = 255;

  char table[max_table_name];
  dictionary * const ini = iniparser_load(app.location.config);

  if (ini == nullptr) {
    routing->message = "The ini file is not found, check the path `/.config/stash/stash.ini`.";
    routing->code = EX_USAGE;

    return false;
  }

  const char * const current_table = iniparser_getstring(ini, "tables::current", "main");

  snprintf(table, max_table_name, "%s%s.db", app.location.storage, current_table);

  FILE * storage = fopen(table, "r");

  if (storage == nullptr) {
    routing->message = "Can't open the table file";
    routing->code = EX_IOERR;

    fclose(storage);
    iniparser_freedict(ini);

    return false;
  }

  fclose(storage);
  iniparser_freedict(ini);

  return true;
}

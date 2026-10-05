#include "validator_optimize.h"

#include <iniparser.h>
#include <sysexits.h>

bool validator_optimize(const int argc, [[maybe_unused]] const char * const argv[], Routing * routing, const App app) {
  if (argc < 1 || argc > 2) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  if (argc == 1) {
    return true;
  }

  constexpr int max_table_name = 255;
  char table[max_table_name];
  const char * const passed_table = argv[1];

  snprintf(table, max_table_name, "%s/%s.db", app.location.storage, passed_table);

  FILE * storage = fopen(table, "rb");

  if (storage == nullptr) {
    routing->message = "Can't open the table file";
    routing->code = EX_IOERR;

    return false;
  }

  fclose(storage);

  return true;
}

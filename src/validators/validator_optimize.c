#include "validator_optimize.h"

#include <sysexits.h>

#include "validator_messages.h"

bool validator_optimize(const int argc, [[maybe_unused]] const char * const argv[], Routing * routing,
                        const App * const app) {
  if (argc < 1 || argc > 2) {
    routing->message = STASH_MSG_INCORRECT_ARGC;
    routing->code = EX_USAGE;

    return false;
  }

  if (argc == 1) {
    return true;
  }

  constexpr int max_table_name = 255;
  char table[max_table_name];
  const char * const passed_table = argv[1];

  snprintf(table, max_table_name, "%s/%s.db", app->location.storage, passed_table);

  FILE * storage = fopen(table, "rb");

  if (storage == nullptr) {
    routing->message = STASH_MSG_CANT_OPEN_TABLE;
    routing->code = EX_IOERR;

    return false;
  }

  fclose(storage);

  return true;
}

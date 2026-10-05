#include "validator_show.h"

#include <string.h>
#include <sysexits.h>

bool validator_show(const int argc, [[maybe_unused]] const char * const argv[], Routing * const routing,
                    [[maybe_unused]] const App app) {
  if (argc != 2) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  const char * const target = argv[1];

  if (strcmp(target, "tables") != 0 && strcmp(target, "history") != 0 && strcmp(target, "logs") != 0) {
    routing->message = "Incorrect argument, allowed: tables, history or logs.";
    routing->code = EX_USAGE;

    return false;
  }

  return true;
}

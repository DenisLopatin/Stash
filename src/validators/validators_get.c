#include "validators_get.h"

#include <sysexits.h>

bool validators_get(const int argc, const char * const argv[], Routing * routing, const App app) {
  if (argc != 2) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  constexpr size_t max_length = 64;

  const char * const get = argv[0];
  const char * const key = argv[1];

  if ()

  return true;
}

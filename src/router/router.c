#include "router.h"

#include <string.h>

#include "cmd_not_found.h"
#include "cmd_version.h"
#include "routes.h"
#include "routing.h"
#include "validator_empty.h"

Routing router(const int argc, const char * const argv[]) {
  Routing routing = {
      .command = nullptr,
      .validator = nullptr,
  };

  if (argc == 0) {
    routing.command = cmd_version;

    return routing;
  }

  constexpr int command_position = 0;
  const char * const command = argv[command_position];

  for (int i = 0; i < routes_size; i++) {
    const char * const route = routes[i].route;
    const validator validator = routes[i].validator;

    if (strcmp(command, route) == 0) {
      routing.command = routes[i].executor;
      routing.validator = validator;

      return routing;
    }
  }

  routing.command = cmd_not_found;
  routing.validator = validator_empty;

  return routing;
}

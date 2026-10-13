#include "router.h"

#include <string.h>

#include "cmd_not_found.h"
#include "cmd_version.h"
#include "routes.h"
#include "routing.h"

Routing router(const int argc, const char * const argv[], const App * const app) {
  Routing routing = {
      .command = nullptr,
      .message = nullptr,
      .code = 0,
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
      if (!validator(argc, argv, &routing, app)) {
        return routing;
      }

      routing.command = routes[i].executor;

      return routing;
    }
  }

  routing.command = cmd_not_found;

  return routing;
}

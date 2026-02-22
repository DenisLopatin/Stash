#include <string.h>

#include "executor.h"
#include "router.h"
#include "routes.h"

executor router(const int argc, const char * const argv[]) {
  if (argc == 0) {
    return version;
  }

  constexpr int command_position = 0;
  const char * const command = argv[command_position];

  for (int i = 0; i < routes_size; i++) {
    if (strcmp(command, routes->route) == 0) {
      return routes->executor;
    }
  }

  return help;
}

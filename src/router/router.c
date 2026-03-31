#include "router.h"

#include <string.h>

#include "cmd_not_found.h"
#include "cmd_version.h"
#include "executor.h"
#include "routes.h"

executor router(const int argc, const char * const argv[], [[maybe_unused]] char ** error) {
  if (argc == 0) {
    return cmd_version;
  }

  constexpr int command_position = 0;
  const char * const command = argv[command_position];

  for (int i = 0; i < routes_size; i++) {
    if (strcmp(command, routes[i].route) == 0) {
      return routes[i].executor;
    }
  }

  return cmd_not_found;
}

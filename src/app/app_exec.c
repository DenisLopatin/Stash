#include "app_exec.h"

#include "executor.h"
#include "router.h"
#include "routing.h"

void app_exec(App * const app, const int argc, const char * const argv[]) {
  const Routing routing = router(argc - 1, argv + 1, app);

  const uint8_t code = routing.code;
  char * const message = routing.message;
  const executor command = routing.command;

  if (code != 0) {
    app->error.code = code;
    app->error.message = message;

    return;
  }

  app->error.code = command(argc - 1, argv + 1, app);
}

#include "app_exec.h"

#include <sysexits.h>

#include "executor.h"
#include "router.h"
#include "routing.h"
#include "validator_messages.h"

App app_exec(App app, const int argc, const char * const argv[]) {
  const Routing routing = router(argc - 1, argv + 1);
  const validator validator = routing.validator;

  if (!validator(argc, argv, app)) {
    app.error.message = STASH_VALIDATOR_VALIDATION_ERROR;
    app.error.code = EX_USAGE;

    return app;
  }

  const executor command = routing.command;

  if (app.error.code != 0) {
    return app;
  }

  const int execution_code = command(argc - 1, argv + 1, app);
  app.error.code = execution_code;

  return app;
}

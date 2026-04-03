#include "app_exec.h"

#include "executor.h"
#include "router.h"

App app_exec(App app, const int argc, const char * const argv[]) {
  char * message = nullptr;

  const executor command = router(argc - 1, argv + 1);
  const int execution_code = command(argc - 1, argv + 1, &message);

  return app;
}

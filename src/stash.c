#include <stdio.h>
#include <stdlib.h>
#include <sysexits.h>

#include "bootstrap.h"
#include "environment.h"
#include "executor.h"
#include "router.h"

int main(int const argc, const char * argv[]) {
  auto error = "An error was occurred.";

  const Environment environment = {
    .config_path = "/.config/stash/",
    .app_path = "/.local/share/stash/",
    .app_storage_path = "/.local/share/stash/tables/"
  };

  const int initialization_code = bootstrap(environment, &error);

  if (initialization_code != EX_OK) {
    puts(error);
    exit(initialization_code);
  }

  const executor command = router(argc - 1, argv + 1);
  const int execution_code = command(argc - 1, argv + 1);

  if (execution_code != EX_OK) {
    puts(error);
    exit(execution_code);
  }

  return execution_code;
}

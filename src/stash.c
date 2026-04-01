#include <linux/limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sysexits.h>

#include "allocate.h"
#include "bootstrap.h"
#include "data/environment.h"
#include "executor.h"
#include "router.h"

int main(int const argc, const char * argv[]) {
  char * error = nullptr;

  const Environment environment = {
      .home_path = getenv("HOME"),
      .config_path = "/.config/stash/",
      .app_path = "/.local/share/stash/",
      .app_storage_path = "/.local/share/stash/tables/",
  };

  const int initialization_code = bootstrap(environment, &error);

  if (initialization_code != EX_OK) {
    puts(error);
    exit(initialization_code);
  }

  const executor command = router(argc - 1, argv + 1, &error);
  const int execution_code = command(argc - 1, argv + 1, &error);

  if (execution_code != EX_OK) {
    puts(error);
    exit(execution_code);
  }

  return execution_code;
}

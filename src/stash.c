#include <stdio.h>
#include <stdlib.h>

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

  bootstrap(environment, &error);

  const executor command = router(argc - 1, argv + 1);
  const int code = command(argc - 1, argv + 1);

  if (code != 0) {
    puts(error);
    exit(code);
  }

  return code;
}

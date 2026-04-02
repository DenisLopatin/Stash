#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sysexits.h>

#include "bootstrap.h"
#include "environment/environment.h"
#include "environment/location.h"
#include "executor.h"
#include "router.h"

int main(int const argc, const char * argv[]) {
  char * error = nullptr;
  const char * home = getenv("HOME");

  const int initialization_code = bootstrap(home, location, &error);

  if (initialization_code != EX_OK) {
    puts(error);
    exit(initialization_code);
  }

  const Environment env = environment(home, location, &error);

  if (strlen(error)) {
    puts(error);
    exit(EX_IOERR);
  }

  const executor command = router(argc - 1, argv + 1, &error);
  const int execution_code = command(argc - 1, argv + 1, &error);

  if (execution_code != EX_OK) {
    puts(error);
    exit(execution_code);
  }

  return execution_code;
}

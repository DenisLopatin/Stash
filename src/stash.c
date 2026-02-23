#include <stdio.h>
#include <stdlib.h>

#include "executor.h"
#include "router.h"

int main(int const argc, const char * argv[]) {
  const executor command = router(argc - 1, argv + 1);
  const int code = command(argc - 1, argv + 1);

  if (code != 0) {
    fprintf(stderr, "An error was occurred, status code: %i", code);

    exit(code);
  }

  return code;
}

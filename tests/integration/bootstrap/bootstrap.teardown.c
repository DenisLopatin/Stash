#include "bootstrap.spec.h"

#include <linux/limits.h>
#include <stdio.h>
#include <stdlib.h>

int bootstrap_teardown([[maybe_unused]] void ** state) {
  const char * home = "app";
  char command[PATH_MAX];

  //snprintf(command, PATH_MAX, "rm -rf \"%s\"", home);

  // return system(command);
  return 0;
}

#include <linux/limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sysexits.h>

#include "data/environment.h"

int bootstrap_teardown(void ** state) {
  const auto environment = (Environment *)*state;
  char command[PATH_MAX];

  snprintf(command, PATH_MAX, "rm -rf \"%s\"", environment->home_path);

  if (strstr(environment->home_path, "stash") != nullptr) {
    return system(command);
  }

  return EX_IOERR;
}

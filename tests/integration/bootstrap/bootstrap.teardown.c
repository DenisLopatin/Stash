#include <sysexits.h>
#include <unistd.h>

#include "data/environment.h"

int bootstrap_teardown(void ** state) {
  const auto environment = (Environment *)*state;

  if (rmdir(environment->home_path) != 0) {
    return EX_IOERR;
  }

  return EX_OK;
}

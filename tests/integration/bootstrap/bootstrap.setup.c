#include <sys/stat.h>
#include <sysexits.h>

#include "data/environment.h"

int bootstrap_setup(void ** state) {
  static Environment environment = {
      .home_path = "stash",
      .config_path = ".config/stash",
      .app_path = ".local/share/stash",
      .app_storage_path = ".local/share/stash/tables",
  };

  if (mkdir(environment.home_path, 0755) != 0) {
    return EX_IOERR;
  }

  if (mkdir("stash/.config", 0755) != 0) {
    return EX_IOERR;
  }

  if (mkdir("stash/.local", 0755) != 0) {
    return EX_IOERR;
  }

  if (mkdir("stash/.local/share", 0755) != 0) {
    return EX_IOERR;
  }

  *state = &environment;

  return EX_OK;
}

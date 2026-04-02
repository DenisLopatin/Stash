#include <sys/stat.h>
#include <sysexits.h>

#include "../../../src/environment/location.h"

int bootstrap_setup(void ** state) {
  static Location locator = {
      .config = ".config/stash",
      .app = ".local/share/stash",
      .storage = ".local/share/stash/tables",
  };

  if (mkdir("stash", 0755) != 0) {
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

  *state = &locator;

  return EX_OK;
}

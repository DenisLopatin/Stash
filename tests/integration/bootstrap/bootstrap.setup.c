#include "bootstrap.spec.h"

#include <sys/stat.h>
#include <sysexits.h>

int bootstrap_setup(void ** state) {
  static TestData data = {
      .location =
          {
                     .config = ".config/stash",
                     .app = ".local/share/stash",
                     .storage = ".local/share/stash/tables",
                     .archive = ".local/share/stash/archive",
                     },
      .environment = {
                     .config = nullptr,
                     .history = nullptr,
                     .logging = nullptr,
                     }
  };

  if (mkdir("app", 0755) != 0) {
    return EX_IOERR;
  }

  if (mkdir("app/.config", 0755) != 0) {
    return EX_IOERR;
  }

  if (mkdir("app/.config/stash", 0755) != 0) {
    return EX_IOERR;
  }

  if (mkdir("app/.local", 0755) != 0) {
    return EX_IOERR;
  }

  if (mkdir("app/.local/share", 0755) != 0) {
    return EX_IOERR;
  }

  if (mkdir("app/.local/share/stash", 0755) != 0) {
    return EX_IOERR;
  }

  *state = &data;

  return EX_OK;
}

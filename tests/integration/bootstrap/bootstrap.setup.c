#include <sys/stat.h>
#include <sysexits.h>

#include "app.h"
#include "bootstrap.spec.h"

int bootstrap_setup(void ** state) {
  const Error error = {
      .code = EX_OK,
      .message = nullptr,
  };

  const Environment environment = {
      .config = nullptr,
      .history = nullptr,
      .logging = nullptr,
  };

  const Location location = {
      .config = ".config/stash",
      .app = ".local/share/stash",
      .storage = ".local/share/stash/tables",
      .archive = ".local/share/stash/archive",
  };

  const Ini ini = {
      .user_name = "Guest",
      .history_enable = "enable",
      .history_max_commands = 500,
      .database_max_tables = 10,
      .tables_current = "main",
      .tables_max_size = "10MiB",
      .location_config_path = "/.config/stash/",
      .location_storage_path = "/.local/share/stash/",
  };

  static App app = {
      .location = location,
      .environment = environment,
      .ini = ini,
      .error = error,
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

  *state = &app;

  return EX_OK;
}

#include "app_setup.h"

#include <linux/limits.h>
#include <stdlib.h>
#include <string.h>
#include <sysexits.h>

#include "bootstrap.h"
#include "environment.h"
#include "ini.h"

App app_setup() {
  const char * home = getenv("HOME");
  char * message = nullptr;

  const Error error = {
    .code = EX_OK,
    .message = message,
  };

  const Environment environment = {
    .config = nullptr,
    .history = nullptr,
    .logging = nullptr,
  };

  const Location location = {
    .config = "/.config/stash/",
    .app = "/.local/share/stash/",
    .storage = "/.local/share/stash/tables/",
    .archive = "/.local/share/stash/archive/",
  };

  const Ini ini = {
    .user_name = "Guest",
    .history_enable = "enable",
    .history_max_commands = 500,
    .database_max_tables = 10,
    .tales_current = "main",
    .tables_max_size = "10MiB",
    .location_config_path = "/.config/stash/",
    .location_storage_path = "/.local/share/stash/",
  };

  App app = {
    .location = location,
    .environment = environment,
    .ini = ini,
    .error = error,
  };

  if (home == nullptr || strlen(home) >= PATH_MAX) {
    app.error.message = "Can't get the home directory";
    app.error.code = EX_IOERR;

    return app;
  }

  const int initialization_code = bootstrap(home, &app);

  if (initialization_code != EX_OK) {
    app.error.code = initialization_code;
    app.error.message = message;
  }

  return app;
}

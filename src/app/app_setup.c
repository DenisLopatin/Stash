#include "app_setup.h"

#include <errno.h>
#include <linux/limits.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sysexits.h>

#include "bootstrap.h"
#include "bootstrap_messages.h"
#include "environment.h"

App app_setup() {
  const char * home = getenv("HOME");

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
      .config = ".config/stash/",
      .app = ".local/share/stash/",
      .storage = ".local/share/stash/tables/",
      .archive = ".local/share/stash/archive/",
  };

  App app = {
      .location = location,
      .environment = environment,
      .error = error,
  };

  if (home == nullptr || strlen(home) >= PATH_MAX) {
    app.error.message = STASH_BOOTSTRAP_MSG_HOME_DIRECTORY;
    app.error.code = EX_IOERR;

    return app;
  }

  snprintf(app.location.config, PATH_MAX, "%s/", home);
  snprintf(app.location.app, PATH_MAX, "%s/", home);
  snprintf(app.location.storage, PATH_MAX, "%s/", home);
  snprintf(app.location.archive, PATH_MAX, "%s/", home);

  if (mkdir(app.location.config, 0755) != 0) {
    if (errno != EEXIST) {
      app.error.code = EX_IOERR;
    }
  }

  if (mkdir(app.location.app, 0755) != 0) {
    if (errno != EEXIST) {
      app.error.code = EX_IOERR;
    }
  }

  if (mkdir(app.location.storage, 0755) != 0) {
    if (errno != EEXIST) {
      app.error.code = EX_IOERR;
    }
  }

  if (mkdir(app.location.archive, 0755) != 0) {
    if (errno != EEXIST) {
      app.error.code = EX_IOERR;
    }
  }

  const int initialization_code = bootstrap(&app);

  if (initialization_code != EX_OK) {
    app.error.code = initialization_code;
  }

  return app;
}

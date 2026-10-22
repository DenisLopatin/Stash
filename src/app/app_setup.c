#include "app_setup.h"

#include <linux/limits.h>
#include <stdlib.h>
#include <string.h>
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
      .state = ".local/state",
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

  snprintf(app.location.config, PATH_MAX, "%s/%s", home, app.location.config);
  snprintf(app.location.app, PATH_MAX, "%s/%s", home, app.location.app);
  snprintf(app.location.storage, PATH_MAX, "%s/%s", home, app.location.storage);
  snprintf(app.location.archive, PATH_MAX, "%s/%s", home, app.location.archive);
  snprintf(app.location.state, PATH_MAX, "%s/%s", home, app.location.state);

  const int initialization_code = bootstrap(&app);

  if (initialization_code != EX_OK) {
    app.error.code = initialization_code;
  }

  return app;
}

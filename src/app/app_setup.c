#include "app_setup.h"

#include <stdlib.h>
#include <sysexits.h>

#include "environment.h"
#include "bootstrap.h"

App app_setup() {
  const char * home = getenv("HOME");
  char * message = nullptr;

  Error error = {
    .code = EX_OK,
    .message = message,
  };

  Environment environment = {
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

  const App app = {
    .location = location,
    .environment = environment,
    .error = error,
  };

  const int initialization_code = bootstrap(home, location, &environment, &message);

  if (initialization_code != EX_OK) {
    error.code = initialization_code;
    error.message = message;
  }

  return app;
}


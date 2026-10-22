#include "bootstrap.h"

#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sysexits.h>

#include "app.h"
#include "bootstrap.spec.h"

int bootstrap_setup(void ** state) {
  const char * home = "app";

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
      .state = ".local/state/",
  };

  static App app = {
      .location = location,
      .environment = environment,
      .error = error,
  };

  if (mkdir("app", 0755) != 0) {
    return EX_IOERR;
  }

  // if (mkdir("app/.config", 0755) != 0) {
  //   return EX_IOERR;
  // }
  //
  // if (mkdir("app/.config/stash", 0755) != 0) {
  //   return EX_IOERR;
  // }
  //
  // if (mkdir("app/.local", 0755) != 0) {
  //   return EX_IOERR;
  // }
  //
  // if (mkdir("app/.local/state", 0755) != 0) {
  //   return EX_IOERR;
  // }
  //
  // if (mkdir("app/.local/share", 0755) != 0) {
  //   return EX_IOERR;
  // }
  //
  // if (mkdir("app/.local/share/stash", 0755) != 0) {
  //   return EX_IOERR;
  // }
  //
  // if (mkdir("app/.local/share/stash/archive", 0755) != 0) {
  //   return EX_IOERR;
  // }
  //
  // if (mkdir("app/.local/share/stash/tables", 0755) != 0) {
  //   return EX_IOERR;
  // }

  // if (mkdir("app/.local/share/stash/tables/dummy.db", 0644) != 0) {
  //   return EX_IOERR;
  // }
  //
  // creat("app/.local/share/stash/tables/dummy.db", S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
  // creat("app/.local/share/stash/archive/archive.tar.gz", S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

  snprintf(app.location.config, PATH_MAX, "%s/%s", home, location.config);
  snprintf(app.location.app, PATH_MAX, "%s/%s", home, location.app);
  snprintf(app.location.storage, PATH_MAX, "%s/%s", home, location.storage);
  snprintf(app.location.archive, PATH_MAX, "%s/%s", home, location.archive);
  snprintf(app.location.state, PATH_MAX, "%s/%s", home, app.location.state);

  const int initialization_code = bootstrap(&app);

  puts(app.error.message);

  if (mkdir("app/.local/share/stash/tables/dummy.db", 0644) != 0) {
    return EX_IOERR;
  }

  creat("app/.local/share/stash/tables/dummy.db", S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
  creat("app/.local/share/stash/archive/archive.tar.gz", S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
  printf("%d", initialization_code);

  if (initialization_code != 0) {
    return EX_USAGE;
  }

  *state = &app;

  return EX_OK;
}

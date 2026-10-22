#include <stdio.h>
#include <stdlib.h>
#include <sysexits.h>

#include "app_exec.h"
#include "app_setup.h"
#include "app_teardown.h"

int main(int const argc, const char * const argv[]) {
  App app = app_setup();

  if (app.error.code != EX_OK) {
    puts(app.error.message);
    app_teardown(&app);
    exit(app.error.code);
  }

  app = app_exec(app, argc, argv);

  if (app.error.code != EX_OK) {
    puts(app.error.message);
    app_teardown(&app);
    exit(app.error.code);
  }

  app_teardown(&app);

  return EX_OK;
}

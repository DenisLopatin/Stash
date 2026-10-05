#include <cmocka.h>
#include <sysexits.h>
#include <unistd.h>

#include "app.h"
#include "routing.h"
#include "validator_redo.h"
#include "validators.spec.h"

void validator_redo_success_test(void ** state) {
  constexpr char argc = 2;
  const char * const argv[] = {"/home/user/desktop/stash", "redo"};
  const auto app = (App *)*state;
  Routing routing = {};

  constexpr char command[] = "put key value\n";
  fwrite(command, sizeof(command) - 1, 1, app->environment.history);
  fflush(app->environment.history);
  rewind(app->environment.history);

  const int status = validator_redo(argc - 1, argv + 1, &routing, *app);

  fflush(app->environment.history);
  ftruncate(fileno(app->environment.history), 0);
  rewind(app->environment.history);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_redo_failed_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "redo"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_redo(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

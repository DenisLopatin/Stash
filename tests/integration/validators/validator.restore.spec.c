#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_restore.h"
#include "validators.spec.h"

void validator_restore_success_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "restore", "archive"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_restore(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_restore_failed_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "restore", "null"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_restore(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_CANTCREAT);
}

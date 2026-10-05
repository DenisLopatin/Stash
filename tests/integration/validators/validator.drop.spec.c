#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_drop.h"
#include "validators.spec.h"

void validator_drop_table_success_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "drop", "dummy"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_drop(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_drop_table_failed_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "drop", "main"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_drop(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_drop_force_table_success_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "drop", "dummy", "--force"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_drop(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_drop_force_table_failed_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "drop", "main", "--force"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_drop(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

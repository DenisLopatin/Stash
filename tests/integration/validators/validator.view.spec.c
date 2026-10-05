#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_view.h"
#include "validators.spec.h"

void validator_view_current_success_test(void ** state) {
  constexpr char argc = 2;
  const char * const argv[] = {"/home/user/desktop/stash", "view"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_view(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_view_current_failed_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "view", "some", "args"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_view(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_view_other_success_test(void ** state) {
  constexpr char argc = 2;
  const char * const argv[] = {"/home/user/desktop/stash", "view", "dummy"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_view(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_view_other_failed_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "view", "null"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_view(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

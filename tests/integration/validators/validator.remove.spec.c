#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_remove.h"
#include "validators.spec.h"

void validator_remove_success_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "remove", "key"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_remove(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_remove_failed_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "remove", "key", "arg"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_remove(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

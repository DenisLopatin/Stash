#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_help.h"
#include "validators.spec.h"

void validator_help_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 2;
  const char * const argv[] = {"/home/user/desktop/stash", "--help"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_help(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_help_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 2;
  const char * const argv[] = {"/home/user/desktop/stash", "-help"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_help(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_inspire.h"
#include "validators.spec.h"

void validator_inspire_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 2;
  const char * const argv[] = {"/home/user/desktop/stash", "inspire"};
  const App app = {};
  Routing routing = {};

  const int status = validator_inspire(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_inspire_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "inspire", "arg"};
  const App app = {};
  Routing routing = {};

  const int status = validator_inspire(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

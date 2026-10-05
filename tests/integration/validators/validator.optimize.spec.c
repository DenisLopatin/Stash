#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_optimize.h"
#include "validators.spec.h"

void validator_optimize_success_test(void ** state) {
  constexpr char argc = 2;
  const char * const argv[] = {"/home/user/desktop/stash", "optimize"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_optimize(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_optimize_failed_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "optimize", "main", "table"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_optimize(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_optimize_table_success_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "optimize", "main"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_optimize(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_optimize_table_failed_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "optimize", "null"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_optimize(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_IOERR);
}

#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_optimize.h"
#include "validators.spec.h"

void validator_optimize_table_success_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "optimize", "main"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_optimize(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

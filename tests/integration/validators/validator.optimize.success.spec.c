#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_optimize.h"
#include "validators.spec.h"

void validator_optimize_success_test(void ** state) {
  constexpr char argc = 2;
  const char * const argv[] = {"/home/user/desktop/stash", "optimize"};
  const auto app = (App *)*state;

  const int status = validator_optimize(argc - 1, argv + 1, *app);

  assert_true(status);
  assert_int_equal(app->error.code, EX_OK);
}

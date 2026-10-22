#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_optimize.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_optimize_failed_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "optimize", "main", "table"};
  const auto app = (App *)*state;

  const int status = validator_optimize(argc - 1, argv + 1, *app);

  assert_false(status);
  assert_int_equal(app->error.code, EX_USAGE);
  assert_string_equal(app->error.message, STASH_MSG_INCORRECT_ARGC);
}

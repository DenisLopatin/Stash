#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_create.h"
#include "validators.spec.h"

void validator_create_table_success_test(void ** state) {
  constexpr int argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "fixture"};
  const auto app = (App *)*state;

  const int status = validator_create(argc - 1, argv + 1, *app);

  assert_true(status);
  assert_int_equal(app->error.code, EX_OK);
}

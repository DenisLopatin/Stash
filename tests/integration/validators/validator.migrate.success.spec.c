#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_migrate.h"
#include "validators.spec.h"

void validator_migrate_success_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "migrate", "main", "dummy"};
  const auto app = (App *)*state;

  const int status = validator_migrate(argc - 1, argv + 1, *app);

  assert_true(status);
  assert_int_equal(app->error.code, EX_OK);
}

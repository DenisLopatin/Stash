#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_migrate.h"
#include "validators.spec.h"

void validator_migrate_success_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "migrate", "main", "dummy"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_migrate(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_migrate_failed_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "migrate", "main", "null"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_migrate(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_CANTCREAT);
}

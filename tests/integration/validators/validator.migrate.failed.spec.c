#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_migrate.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_migrate_failed_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "migrate", "main", "null"};
  const auto app = (App *)*state;

  const int status = validator_migrate(argc - 1, argv + 1, *app);

  assert_false(status);
  assert_int_equal(app->error.code, EX_CANTCREAT);
  assert_string_equal(app->error.message, STASH_VALIDATOR_MSG_MIGRATE_DEST_NOT_EXISTS);
}

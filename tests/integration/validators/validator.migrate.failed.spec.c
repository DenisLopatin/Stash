#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_migrate.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_migrate_failed_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "migrate", "main", "null"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_migrate(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_CANTCREAT);
  assert_string_equal(routing.message, STASH_VALIDATOR_MSG_MIGRATE_DEST_NOT_EXISTS);
}

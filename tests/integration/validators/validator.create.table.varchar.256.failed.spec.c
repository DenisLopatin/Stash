#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_create.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_create_table_varchar_256_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar=32x"};
  const App app = {};
  Routing routing = {};

  const int status = validator_create(argc - 1, argv + 1, &routing, &app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
  assert_string_equal(routing.message, STASH_VALIDATOR_MSG_CREATE_VARCHAR_NUMERIC);
}

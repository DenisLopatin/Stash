#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_create.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_create_table_varchar_128_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar=512"};
  const App app = {};

  const int status = validator_create(argc - 1, argv + 1, app);

  assert_false(status);
  assert_int_equal(app.error.code, EX_USAGE);
  assert_string_equal(app.error.message, STASH_VALIDATOR_MSG_CREATE_VARCHAR_ALLOWED);
}

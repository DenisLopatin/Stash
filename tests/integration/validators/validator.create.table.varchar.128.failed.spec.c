#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_create.h"
#include "validators.spec.h"

void validator_create_table_varchar_128_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar = 128"};
  const App app = {};
  Routing routing = {};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

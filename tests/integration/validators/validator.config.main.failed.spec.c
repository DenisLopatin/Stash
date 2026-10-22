#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_config.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_config_main_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "main", "not_exists_table"};
  const App app = {};

  const int status = validator_config(argc - 1, argv + 1, app);

  assert_false(status);
  assert_int_equal(app.error.code, EX_IOERR);
  assert_string_equal(app.error.message, STASH_MSG_TABLE_NOT_EXISTS);
}

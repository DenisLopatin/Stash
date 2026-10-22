#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_config.h"
#include "validators.spec.h"

void validator_config_history_disable_success_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "history", "disable"};
  const App app = {};

  const int status = validator_config(argc - 1, argv + 1, app);

  assert_true(status);
  assert_int_equal(app.error.code, EX_OK);
}

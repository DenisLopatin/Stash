#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_config.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_config_argc_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "name"};
  const App app = {};
  Routing routing = {};

  const int status = validator_config(argc - 1, argv + 1, &routing, &app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
  assert_string_equal(routing.message, STASH_MSG_INCORRECT_ARGC);
}

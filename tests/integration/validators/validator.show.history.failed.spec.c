#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_show.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_show_history_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "show", "histories"};
  const App app = {};
  Routing routing = {};

  const int status = validator_show(argc - 1, argv + 1, &routing, &app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
  assert_string_equal(routing.message, STASH_VALIDATOR_MSG_SHOW_INVALID);
}

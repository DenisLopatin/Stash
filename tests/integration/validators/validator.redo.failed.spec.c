#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_redo.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_redo_failed_test(void ** state) {
  constexpr int argc = 2;
  const char * const argv[] = {"/home/user/desktop/stash", "redo"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_redo(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
  assert_string_equal(routing.message, STASH_VALIDATOR_MSG_HISTORY_EMPTY);
}

#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_undo.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_undo_failed_test(void ** state) {
  constexpr int argc = 2;
  const char * const argv[] = {"/home/user/desktop/stash", "undo"};
  const auto app = (App *)*state;

  const int status = validator_undo(argc - 1, argv + 1, *app);

  assert_false(status);
  assert_int_equal(app->error.code, EX_USAGE);
  assert_string_equal(app->error.message, STASH_VALIDATOR_MSG_HISTORY_EMPTY);
}

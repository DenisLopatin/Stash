#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_view.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_view_other_failed_test(void ** state) {
  constexpr int argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "view", "null"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_view(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_CANTCREAT);
  assert_string_equal(routing.message, STASH_MSG_TABLE_NOT_EXISTS);
}

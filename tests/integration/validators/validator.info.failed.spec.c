#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_info.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_info_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "info", "table", "main"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_info(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
  assert_string_equal(routing.message, STASH_MSG_INCORRECT_ARGC);
}

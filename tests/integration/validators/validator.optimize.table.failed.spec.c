#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_optimize.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_optimize_table_failed_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "optimize", "null"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_optimize(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_IOERR);
  assert_string_equal(routing.message, STASH_MSG_CANT_OPEN_TABLE);
}

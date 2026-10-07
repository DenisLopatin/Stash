#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_delete.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_delete_table_failed_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "delete", "main", "table"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_delete(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
  assert_string_equal(routing.message, STASH_MSG_INCORRECT_ARGC);
}

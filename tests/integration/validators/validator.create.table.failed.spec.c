#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_create.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_create_table_failed_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "dummy"};
  const auto app = (App *)*state;

  const int status = validator_create(argc - 1, argv + 1, *app);

  assert_false(status);
  assert_int_equal(app->error.code, EX_CANTCREAT);
  assert_string_equal(app->error.message, STASH_MSG_TABLE_ALREADY_EXISTS);
}

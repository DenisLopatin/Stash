#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_rename.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_rename_failed_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "rename", "null", "none"};
  const auto app = (App *)*state;

  const int status = validator_rename(argc - 1, argv + 1, *app);

  assert_false(status);
  assert_int_equal(app->error.code, EX_CANTCREAT);
  assert_string_equal(app->error.message, STASH_MSG_TABLE_NOT_EXISTS);
}

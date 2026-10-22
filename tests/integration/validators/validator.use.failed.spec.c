#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_use.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_use_failed_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "use", "null"};
  const auto app = (App *)*state;

  const int status = validator_use(argc - 1, argv + 1, *app);

  assert_false(status);
  assert_int_equal(app->error.code, EX_CANTCREAT);
  assert_string_equal(app->error.message, STASH_MSG_TABLE_NOT_EXISTS);
}

#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_delete.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_delete_table_failed_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "delete", "main", "table"};
  const auto app = (App *)*state;

  const int status = validator_delete(argc - 1, argv + 1, *app);

  assert_false(status);
  assert_int_equal(app->error.code, EX_USAGE);
  assert_string_equal(app->error.message, STASH_MSG_INCORRECT_ARGC);
}

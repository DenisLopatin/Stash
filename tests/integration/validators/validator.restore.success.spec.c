#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_restore.h"
#include "validators.spec.h"

void validator_restore_success_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "restore", "archive"};
  const auto app = (App *)*state;

  const int status = validator_restore(argc - 1, argv + 1, *app);

  assert_true(status);
  assert_int_equal(app->error.code, EX_OK);
}

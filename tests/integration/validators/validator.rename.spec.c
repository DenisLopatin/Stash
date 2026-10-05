#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_rename.h"
#include "validators.spec.h"

void validator_rename_success_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "rename", "main", "primary"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_rename(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_rename_failed_test(void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "rename", "null", "none"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_rename(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_CANTCREAT);
}

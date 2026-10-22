#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_info.h"
#include "validators.spec.h"

void validator_info_table_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "info", "main"};
  const auto app = (App *)*state;

  const int status = validator_info(argc - 1, argv + 1, *app);

  assert_true(status);
  assert_int_equal(app->error.code, EX_OK);
}

#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_view.h"
#include "validators.spec.h"

void validator_view_other_success_test(void ** state) {
  constexpr int argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "view", "dummy"};
  const auto app = (App *)*state;

  const int status = validator_view(argc - 1, argv + 1, *app);

  assert_true(status);
  assert_int_equal(app->error.code, EX_OK);
}

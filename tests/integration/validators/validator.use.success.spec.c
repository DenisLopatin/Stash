#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_use.h"
#include "validators.spec.h"

void validator_use_success_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "use", "main"};
  const auto app = (App *)*state;

  const int status = validator_use(argc - 1, argv + 1, *app);

  assert_true(status);
  assert_int_equal(app->error.code, EX_OK);
}

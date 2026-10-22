#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_put.h"
#include "validators.spec.h"

void validator_put_success_test(void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "put", "key", "value"};
  const auto app = (App *)*state;

  const int status = validator_put(argc - 1, argv + 1, *app);

  assert_true(status);
  assert_int_equal(app->error.code, EX_OK);
}

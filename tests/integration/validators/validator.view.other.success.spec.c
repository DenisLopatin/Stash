#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_view.h"
#include "validators.spec.h"

void validator_view_other_success_test(void ** state) {
  constexpr char argc = 2;
  const char * const argv[] = {"/home/user/desktop/stash", "view", "dummy"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_view(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

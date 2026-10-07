#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_config.h"
#include "validators.spec.h"

void validator_config_main_success_test(void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "main", "main"};
  const auto app = (App *)*state;
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};

  const int status = validator_config(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

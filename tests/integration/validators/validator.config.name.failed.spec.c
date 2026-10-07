#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_config.h"
#include "validators.spec.h"

void validator_config_name_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  constexpr char long_name[] = "This is long name _________________________________";
  const char * const argv[] = {"/home/user/desktop/stash", "config", "name", long_name};
  const App app = {};
  Routing routing = {};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

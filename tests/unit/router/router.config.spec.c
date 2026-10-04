#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "cmd_config.h"
#include "router.spec.h"

void config_route_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop/stash", "config", "name", "username"};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const Routing routing = router(argc - 1, argv + 1, app);

  assert_ptr_equal(routing.command, cmd_config);
}

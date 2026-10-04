#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "cmd_optimize.h"
#include "router.spec.h"

void optimize_route_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop/stash", "optimize"};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const Routing routing = router(argc - 1, argv + 1, app);

  assert_ptr_equal(routing.command, cmd_optimize);
}

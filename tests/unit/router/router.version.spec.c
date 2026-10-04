#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "cmd_version.h"
#include "router.spec.h"

void version_route_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop/stash", "version"};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const Routing routing = router(argc - 1, argv + 1, app);

  assert_ptr_equal(routing.command, cmd_version);
}

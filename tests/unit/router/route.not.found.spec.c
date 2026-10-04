#include <cmocka.h>

#include "cmd_not_found.h"
#include "router.h"
#include "router.spec.h"

void incorrect_route_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 5;
  const char * const argv[100] = {"/home/user/desktop/stash", "some", "useless", "arguments", "provide"};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const Routing routing = router(argc - 1, argv + 1, app);

  assert_ptr_equal(routing.command, cmd_not_found);
}

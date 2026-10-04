#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "cmd_put.h"
#include "router.spec.h"

void put_route_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop/stash", "put", "key", "value"};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const Routing routing = router(argc - 1, argv + 1, app);

  assert_ptr_equal(routing.command, cmd_put);
}

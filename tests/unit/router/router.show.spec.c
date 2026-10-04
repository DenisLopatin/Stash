#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "cmd_show.h"
#include "router.spec.h"

void show_route_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop/stash", "show", "tables"};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const Routing routing = router(argc - 1, argv + 1, app);

  assert_ptr_equal(routing.command, cmd_show);
}

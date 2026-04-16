#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "cmd_clean.h"
#include "router.spec.h"

void clean_route_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "clean", "key"};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const Routing routing = router(argc - 1, argv + 1, app);

  assert_ptr_equal(routing.command, cmd_clean);
}

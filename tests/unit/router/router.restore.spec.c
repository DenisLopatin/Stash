#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "cmd_restore.h"
#include "router.spec.h"

void restore_route_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop/stash", "restore", "table"};

  const Routing routing = router(argc - 1, argv + 1);

  assert_ptr_equal(routing.command, cmd_restore);
}

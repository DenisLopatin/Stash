#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "cmd_restore.h"
#include "router.spec.h"

void restore_route_test_success([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "restore", "table"};

  const executor command = router(argc - 1, argv + 1, &error);

  assert_ptr_equal(command, cmd_restore);
}

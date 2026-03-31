#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "cmd_rename.h"
#include "router.spec.h"

void rename_route_test_success([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "rename", "table_old_name", "table_new_name"};

  const executor command = router(argc - 1, argv + 1, &error);

  assert_ptr_equal(command, cmd_rename);
}

#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "cmd_migrate.h"
#include "router.spec.h"

void migrate_route_test_success([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "migrate", "origin_table", "destination_table"};

  const executor command = router(argc - 1, argv + 1, &error);

  assert_ptr_equal(command, cmd_migrate);
}

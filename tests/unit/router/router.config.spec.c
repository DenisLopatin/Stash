#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "cmd_config.h"
#include "router.spec.h"
#include "executor.h"

void config_route_test_success([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "config", "name", "username"};

  const executor command = router(argc - 1, argv + 1, &error);

  assert_ptr_equal(command, cmd_config);
}

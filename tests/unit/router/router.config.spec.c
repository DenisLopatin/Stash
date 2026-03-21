#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "config.h"
#include "router.spec.h"

void config_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "config", "name", "username"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, config);
}

#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "cmd_version.h"
#include "router.spec.h"

void version_route_test_success([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "version"};

  const executor command = router(argc - 1, argv + 1, &error);

  assert_ptr_equal(command, cmd_version);
}

#include <cmocka.h>
#include <string.h>

#include "cmd_version.h"
#include "router.h"
#include "router.spec.h"

void empty_route_test_success([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr int argc = 1;
  const char * const argv[100] = {"/home/user/desktop"};

  const executor command = router(argc - 1, argv + 1, &error);

  assert_ptr_equal(command, cmd_version);
}

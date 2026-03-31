#include <cmocka.h>
#include <string.h>

#include "cmd_not_found.h"
#include "router.h"
#include "router.spec.h"

void incorrect_route_test_success([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr int argc = 5;
  const char * const argv[100] = {"/home/user/desktop", "some", "useless", "arguments", "provide"};

  const executor command = router(argc - 1, argv + 1, &error);

  assert_ptr_equal(command, cmd_not_found);
}

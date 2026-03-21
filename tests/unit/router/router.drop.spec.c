#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "drop.h"
#include "router.spec.h"

void drop_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "drop", "table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, drop);
}

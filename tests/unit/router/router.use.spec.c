#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "router.spec.h"
#include "use.h"

void use_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "use", "table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, use);
}

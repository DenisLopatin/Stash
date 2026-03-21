#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "optimize.h"
#include "router.spec.h"

void optimize_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "optimize"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, optimize);
}

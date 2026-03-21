#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "put.h"
#include "router.spec.h"

void put_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "put", "key", "value"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, put);
}

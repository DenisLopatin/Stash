#include <cmocka.h>
#include <string.h>

#include "nullable.h"
#include "router.h"
#include "router.spec.h"

void call_with_incorrect_args_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 5;
  const char * const argv[100] = {"/home/user/desktop", "some", "useless", "arguments", "provide"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, nullable);
}

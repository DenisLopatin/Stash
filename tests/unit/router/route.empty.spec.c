#include <cmocka.h>
#include <string.h>

#include "version.h"
#include "router.h"
#include "router.spec.h"

void call_without_args_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 1;
  const char * const argv[100] = {"/home/user/desktop"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, version);
}

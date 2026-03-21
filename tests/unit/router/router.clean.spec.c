#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "clean.h"
#include "router.spec.h"

void clean_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/user/desktop", "clean", "key"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, clean);
}

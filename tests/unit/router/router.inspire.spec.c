#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "inspire.h"
#include "router.spec.h"

void inspire_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/user/desktop", "inspire"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, inspire);
}

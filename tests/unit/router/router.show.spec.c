#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "router.h"
#include "router.spec.h"
#include "show.h"

void show_route_test_success([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "show", "tables"};

  const executor command = router(argc - 1, argv + 1, &error);

  assert_ptr_equal(command, show);
}

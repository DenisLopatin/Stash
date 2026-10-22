#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "cmd_search.h"
#include "router.spec.h"

void search_route_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop/stash", "search", "key", "/^[0-9]{2,4}/"};

  const Routing routing = router(argc - 1, argv + 1);

  assert_ptr_equal(routing.command, cmd_search);
}

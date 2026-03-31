#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "cmd_export.h"
#include "router.spec.h"

void export_route_test_success([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr int argc = 5;
  const char * const argv[100] = {"/home/user/desktop", "export", "table", "/home/user/desktop/table", "--tar"};

  const executor command = router(argc - 1, argv + 1, &error);

  assert_ptr_equal(command, cmd_export);
}

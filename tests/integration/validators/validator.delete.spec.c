#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_delete.h"
#include "validators.spec.h"

void validator_delete_table_success_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "delete", "dummy"};
  const auto app = (App *)*state;
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};

  const int status = validator_delete(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_delete_table_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "delete", "main"};
  const auto app = (App *)*state;
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};

  const int status = validator_delete(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

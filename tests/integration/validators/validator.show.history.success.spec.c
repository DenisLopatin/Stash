#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_show.h"
#include "validators.spec.h"

void validator_show_history_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "show", "history"};
  const App app = {};

  const int status = validator_show(argc - 1, argv + 1, app);

  assert_true(status);
  assert_int_equal(app.error.code, EX_OK);
}

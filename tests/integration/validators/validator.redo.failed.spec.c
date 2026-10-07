#include <cmocka.h>
#include <sysexits.h>
#include <unistd.h>

#include "app.h"
#include "routing.h"
#include "validator_redo.h"
#include "validators.spec.h"

void validator_redo_failed_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "redo"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_redo(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

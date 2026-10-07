#include <cmocka.h>
#include <sysexits.h>
#include <unistd.h>

#include "app.h"
#include "routing.h"
#include "validator_undo.h"
#include "validators.spec.h"

void validator_undo_failed_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "undo"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_undo(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_version.h"
#include "validators.spec.h"

void validator_version_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 2;
  const char * const argv[] = {"/home/user/desktop/stash", "version"};
  const App app = {};

  const int status = validator_version(argc - 1, argv + 1, app);

  assert_true(status);
  assert_int_equal(app.error.code, EX_OK);
}

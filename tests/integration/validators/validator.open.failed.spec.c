#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_open.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_open_failed_test(void ** state) {
  constexpr char argc = 3;
  const char * long_key =
    "________________________________________________________________________________________"
    "________________________________________________________________________________________";
  const char * const argv[] = {"/home/user/desktop/stash", "open", long_key};
  const auto app = (App *)*state;

  const int status = validator_open(argc - 1, argv + 1, *app);

  assert_false(status);
  assert_int_equal(app->error.code, EX_USAGE);
  assert_string_equal(app->error.message, STASH_MSG_KEY_LENGTH_EXCEEDED);
}

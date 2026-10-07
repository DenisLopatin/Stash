#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_get.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_get_failed_test(void ** state) {
  constexpr int argc = 3;
  const char * long_key =
      "________________________________________________________________________________________"
      "________________________________________________________________________________________";
  const char * const argv[] = {"/home/user/desktop/stash", "get", long_key};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_get(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
  assert_string_equal(routing.message, STASH_MSG_KEY_LENGTH_EXCEEDED);
}

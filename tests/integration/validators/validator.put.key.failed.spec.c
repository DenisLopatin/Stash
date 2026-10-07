#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_put.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_put_key_failed_test(void ** state) {
  constexpr int argc = 4;
  // key_length for bootstrap main table is 56
  constexpr char key[] = "long--------------------------------------------------------";
  const char * const argv[] = {"/home/user/desktop/stash", "put", key, "value"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_put(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
  assert_string_equal(routing.message, STASH_MSG_KEY_LENGTH_EXCEEDED);
}

#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_get.h"
#include "validators.spec.h"

void validator_get_success_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "get", "key"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_get(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_get_failed_test(void ** state) {
  constexpr char argc = 3;
  const char * long_key =
      "________________________________________________________________________________________"
      "________________________________________________________________________________________";
  const char * const argv[] = {"/home/user/desktop/stash", "get", long_key};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_get(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

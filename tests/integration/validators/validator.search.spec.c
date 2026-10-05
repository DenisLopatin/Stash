#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_search.h"
#include "validators.spec.h"

void validator_search_success_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "search", "/([a-z])+\\s?(a|b){1,2}$/"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_search(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_search_failed_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "search", "/([a-z)+/"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_search(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_search.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_search_failed_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "search", "db", "/([a-z)+/"};
  const auto app = (App *)*state;

  const int status = validator_search(argc - 1, argv + 1, *app);

  assert_false(status);
  assert_int_equal(app->error.code, EX_USAGE);
  assert_string_equal(app->error.message, STASH_VALIDATOR_MSG_SEARCH_REGEX_INVALID);
}

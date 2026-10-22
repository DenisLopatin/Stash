#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_search.h"
#include "validators.spec.h"

void validator_search_success_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "search", "documentations", "/([a-z])+\\s?(a|b){1,2}$/"};
  const auto app = (App *)*state;

  const int status = validator_search(argc - 1, argv + 1, *app);

  assert_true(status);
  assert_int_equal(app->error.code, EX_OK);
}

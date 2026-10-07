#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_export.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_export_json_table_failed_test(void ** state) {
  constexpr char argc = 5;
  const char * const argv[] = {"/home/user/desktop/stash", "export", "app/.local/share/stash/null", "main", "--json"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_export(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
  assert_string_equal(routing.message, STASH_VALIDATOR_MSG_EXPORT_DIR_NOT_EXISTS);
}

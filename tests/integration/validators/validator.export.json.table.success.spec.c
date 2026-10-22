#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "validator_export.h"
#include "validators.spec.h"

void validator_export_json_table_success_test(void ** state) {
  constexpr char argc = 5;
  const char * const argv[] = {"/home/user/desktop/stash", "export", "main", "app/.local/share/stash", "--json"};
  const auto app = (App *)*state;

  const int status = validator_export(argc - 1, argv + 1, *app);

  assert_true(status);
  assert_int_equal(app->error.code, EX_OK);
}

#include <cmocka.h>
#include <linux/limits.h>
#include <stdio.h>
#include <sysexits.h>
#include <sys/stat.h>

#include "app.h"
#include "routing.h"
#include "validator_delete.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_delete_table_noperm_failed_test(void ** state) {
  constexpr int argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "delete", "main"};
  const auto app = (App *)*state;
  Routing routing = {};

  char path[PATH_MAX];
  snprintf(path, PATH_MAX, "%s/main.db", app->location.storage);

  chmod(path, S_IRUSR | S_IRGRP | S_IROTH);

  const int status = validator_delete(argc - 1, argv + 1, &routing, *app);

  chmod(path, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

  assert_false(status);
  assert_int_equal(routing.code, EX_NOPERM);
  assert_string_equal(routing.message, STASH_MSG_NOPERM);
}

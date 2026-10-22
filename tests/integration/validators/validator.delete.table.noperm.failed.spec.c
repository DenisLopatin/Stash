#include <assert.h>
#include <cmocka.h>
#include <linux/limits.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sysexits.h>

#include "app.h"
#include "stash_messages.h"
#include "validator_delete.h"
#include "validators.spec.h"

void validator_delete_table_noperm_failed_test(void ** state) {
  constexpr int argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "delete", "main"};
  const auto app = (App *)*state;

  char path[PATH_MAX];
  const int characters = snprintf(path, PATH_MAX, "%s/main.db", app->location.storage);

  assert(characters <= PATH_MAX && characters >= 0);

  chmod(path, S_IRUSR | S_IRGRP | S_IROTH);

  const int status = validator_delete(argc - 1, argv + 1, *app);

  chmod(path, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

  assert_false(status);
  assert_int_equal(app->error.code, EX_NOPERM);
  assert_string_equal(app->error.message, STASH_MSG_NOPERM);
}

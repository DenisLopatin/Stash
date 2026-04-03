#include "bootstrap.spec.h"

#include <cmocka.h>
#include <linux/limits.h>
#include <stdio.h>
#include <unistd.h>

#include "../../../src/types/location.h"
#include "bootstrap.h"

void bootstrap_initialization_app_success(void ** state) {
  char * error = nullptr;
  const char * home = "stash";
  const auto locator = (Location *)*state;

  char config[PATH_MAX];
  char logging[PATH_MAX];
  char history[PATH_MAX];
  char main_table[PATH_MAX];
  char scheme_table[PATH_MAX];

  snprintf(config, PATH_MAX, "%s/%s/config.ini", home, locator->config);
  snprintf(logging, PATH_MAX, "%s/%s/stash.log", home, locator->app);
  snprintf(history, PATH_MAX, "%s/%s/.history", home, locator->app);
  snprintf(main_table, PATH_MAX, "%s/%s/main.db", home, locator->storage);
  snprintf(scheme_table, PATH_MAX, "%s/%s/scheme.db", home, locator->storage);

  const int code = bootstrap(home, *locator, &error);

  assert_int_equal(code, 0);
  assert_int_equal(access(config, F_OK), 0);
  assert_int_equal(access(logging, F_OK), 0);
  assert_int_equal(access(history, F_OK), 0);
  assert_int_equal(access(main_table, F_OK), 0);
  assert_int_equal(access(scheme_table, F_OK), 0);
}

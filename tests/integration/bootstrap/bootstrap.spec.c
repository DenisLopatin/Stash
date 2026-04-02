#include "bootstrap.spec.h"

#include <cmocka.h>
#include <linux/limits.h>
#include <stdio.h>
#include <unistd.h>

#include "bootstrap.h"
#include "data/environment.h"

void bootstrap_initialization_app_success(void ** state) {
  char * error = nullptr;
  const auto environment = (Environment *)*state;

  char config[PATH_MAX];
  char logging[PATH_MAX];
  char history[PATH_MAX];
  char main_table[PATH_MAX];
  char scheme_table[PATH_MAX];

  snprintf(config, PATH_MAX, "%s/%s/config.ini", environment->home_path, environment->config_path);
  snprintf(logging, PATH_MAX, "%s/%s/stash.log", environment->home_path, environment->app_path);
  snprintf(history, PATH_MAX, "%s/%s/.history", environment->home_path, environment->app_path);
  snprintf(main_table, PATH_MAX, "%s/%s/main.db", environment->home_path, environment->app_storage_path);
  snprintf(scheme_table, PATH_MAX, "%s/%s/scheme.db", environment->home_path, environment->app_storage_path);

  const int code = bootstrap(*environment, &error);

  assert_int_equal(code, 0);
  assert_int_equal(access(config, F_OK), 0);
  assert_int_equal(access(logging, F_OK), 0);
  assert_int_equal(access(history, F_OK), 0);
  assert_int_equal(access(main_table, F_OK), 0);
  assert_int_equal(access(scheme_table, F_OK), 0);
}

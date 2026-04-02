#include "bootstrap.spec.h"

#include <cmocka.h>
#include <linux/limits.h>
#include <stdio.h>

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

  FILE * config_file = fopen(config, "r");
  FILE * logging_file = fopen(logging, "r");
  FILE * history_file = fopen(history, "r");
  FILE * main_table_file = fopen(main_table, "r");
  FILE * scheme_table_file = fopen(scheme_table, "r");

  assert_int_equal(code, 0);
  assert_non_null(config_file);
  assert_non_null(logging_file);
  assert_non_null(history_file);
  assert_non_null(main_table_file);
  assert_non_null(scheme_table_file);

  fclose(config_file);
  fclose(logging_file);
  fclose(history_file);
  fclose(main_table_file);
  fclose(scheme_table_file);
}

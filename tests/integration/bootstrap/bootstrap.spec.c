#include "bootstrap.spec.h"

#include <cmocka.h>
#include <linux/limits.h>
#include <stdio.h>

#include "bootstrap.h"
#include "data/environment.h"

void bootstrap_initialization_app_success(void ** state) {
  char * error = nullptr;
  const auto environment = (Environment *)*state;
  char config_path[PATH_MAX];
  char history_path[PATH_MAX];
  char main_table_path[PATH_MAX];
  char scheme_table_path[PATH_MAX];

  snprintf(config_path, sizeof(config_path), "%s/%s/config.ini", environment->home_path, environment->config_path);
  snprintf(history_path, sizeof(history_path), "%s/%s/.history", environment->home_path, environment->app_path);
  snprintf(main_table_path, sizeof(main_table_path), "%s/%s/main.db", environment->home_path,
           environment->app_storage_path);
  snprintf(scheme_table_path, sizeof(scheme_table_path), "%s/%s/scheme.db", environment->home_path,
           environment->app_storage_path);

  const int code = bootstrap(*environment, &error);
  FILE * config = fopen(config_path, "r");
  FILE * history = fopen(history_path, "r");
  FILE * main_table = fopen(main_table_path, "r");
  FILE * scheme_table = fopen(scheme_table_path, "r");

  assert_int_equal(code, 0);
  assert_non_null(config);
  assert_non_null(history);
  assert_non_null(main_table);
  assert_non_null(scheme_table);
}

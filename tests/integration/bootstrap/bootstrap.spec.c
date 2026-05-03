#include "bootstrap.spec.h"

#include <cmocka.h>
#include <linux/limits.h>
#include <stdio.h>
#include <sysexits.h>
#include <unistd.h>

#include "bootstrap.h"
#include "data/config.h"
#include "data/storage.h"

void bootstrap_initialization_app_success(void ** state) {
  char * error = nullptr;
  const char * home = "app";
  const auto app = (App *)*state;

  char configuration[PATH_MAX];
  char logging[PATH_MAX];
  char history[PATH_MAX];
  char archive[PATH_MAX];
  char main_table[PATH_MAX];

  snprintf(configuration, PATH_MAX, "%s/%s/config.ini", home, app->location.config);
  snprintf(logging, PATH_MAX, "%s/%s/stash.log", home, app->location.app);
  snprintf(history, PATH_MAX, "%s/%s/.history", home, app->location.app);
  snprintf(archive, PATH_MAX, "%s/%s", home, app->location.archive);
  snprintf(main_table, PATH_MAX, "%s/%s/main.db", home, app->location.storage);

  const int initialization_code = bootstrap(home, app);

  assert_null(error);
  assert_int_equal(initialization_code, 0);

  assert_non_null(app->environment.config);
  assert_non_null(app->environment.history);
  assert_non_null(app->environment.logging);

  assert_int_equal(access(configuration, F_OK), 0);
  assert_int_equal(access(logging, F_OK), 0);
  assert_int_equal(access(history, F_OK), 0);
  assert_int_equal(access(archive, F_OK), 0);
  assert_int_equal(access(main_table, F_OK), 0);

  char created_logging[8];
  FILE * logging_file = fopen(logging, "r");
  fread(created_logging, sizeof(config), 1, logging_file);

  assert_string_equal(created_logging, "");

  char created_history[8];
  FILE * history_file = fopen(history, "r");
  fread(created_history, sizeof(config), 1, history_file);

  assert_string_equal(created_history, "");

  char created_config[sizeof(config)];
  FILE * configuration_file = fopen(configuration, "r");
  fread(created_config, sizeof(config), 1, configuration_file);

  assert_string_equal(created_config, config);

  CustomTable128Scheme table_scheme;
  FILE * table = fopen(main_table, "r+b");
  fread(&table_scheme, sizeof(table_scheme), 1, table);

  assert_non_null(table_scheme.CRC32);
  assert_int_equal(table_scheme.status, 1);
  assert_int_equal(table_scheme.reserved, 0);
  assert_int_equal(table_scheme.k_len, 13);
  assert_int_equal(table_scheme.v_len, 47);
  assert_string_equal((char *) table_scheme.key, "documentation");
  assert_string_equal((char *) table_scheme.value, "https://github.com/DenisLopatin.github.io/stash");

  const int application_ready_code = bootstrap(home, app);

  assert_int_equal(application_ready_code, EX_OK);

  assert_string_equal("Guest", app->ini.user_name);
  assert_string_equal("enable", app->ini.history_enable);
  assert_int_equal(500, app->ini.history_max_commands);
  assert_int_equal(10, app->ini.database_max_tables);
  assert_string_equal("main", app->ini.tables_current);
  assert_string_equal("10MiB", app->ini.tables_max_size);
  assert_string_equal("/.config/stash/", app->ini.location_config_path);
  assert_string_equal("/.local/share/stash/", app->ini.location_storage_path);

  fclose(logging_file);
  fclose(history_file);
  fclose(configuration_file);
  fclose(table);
}

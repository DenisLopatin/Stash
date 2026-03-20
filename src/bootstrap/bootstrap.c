#include "bootstrap.h"

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sysexits.h>

#include "config.h"
#include "tables.h"
#include "distribute.h"
#include "file.h"
#include "repayment.h"
#include "folder.h"

int bootstrap(const Environment environment, char ** error) {
  const char * const home = getenv("HOME");

  if (home == nullptr) {
    *error = "Home directory doesn't exists.";

    return EX_OSFILE;
  }

  char * config_path = distribute(PATH_MAX, sizeof(*config_path));
  char * history_path = distribute(PATH_MAX, sizeof(*history_path));
  char * tables_path = distribute(PATH_MAX, sizeof(*tables_path));
  char * main_table = distribute(PATH_MAX, sizeof(*main_table));
  char * scheme_table = distribute(PATH_MAX, sizeof(*scheme_table));

  snprintf(config_path, PATH_MAX, "%s/%s/config.ini", home, environment.config_path);
  snprintf(history_path, PATH_MAX, "%s/%s/.history", home, environment.config_path);
  snprintf(tables_path, PATH_MAX, "%s/%s", home, environment.app_storage_path);
  snprintf(main_table, PATH_MAX, "%s/%s/main.db", home, environment.app_storage_path);
  snprintf(scheme_table, PATH_MAX, "%s/%s/scheme.db", home, environment.app_storage_path);

  FILE * const is_config_exists = file(config_path, "r", error);

  if (is_config_exists == nullptr) {
    FILE * const config_file = file(config_path, "a+", error);

    if (config_file == nullptr) {
      repayment(config_path, history_path, tables_path, main_table, scheme_table, nullptr);

      return EX_IOERR;
    }

    fwrite(config, strlen(config), 1, config_file);
    fclose(config_file);
  }

  FILE * const is_history_exists = file(history_path, "r", error);

  if (is_history_exists == nullptr) {
    FILE * const history_file = file(history_path, "a+", error);

    if (history_file == nullptr) {
      repayment(config_path, history_path, tables_path, main_table, scheme_table, nullptr);

      return EX_IOERR;
    }

    fclose(history_file);
  }

  DIR * is_tables_dir_exists = folder(tables_path, error);

  if (is_tables_dir_exists == nullptr) {
    const int status = mkdir(tables_path, 0755);

    if (status == -1) {
      *error = "The standard configuration path `/.local/share/` not exists";

      repayment(config_path, history_path, tables_path, main_table, scheme_table, nullptr);

      return EX_IOERR;
    }
  }

  FILE * is_main_table_exists = file(main_table, "r", error);

  if (is_main_table_exists == nullptr) {
    FILE * const main_table_file = fopen(main_table, "w+b");

    if (main_table_file == nullptr) {
      repayment(config_path, history_path, tables_path, main_table, scheme_table, nullptr);

      return EX_IOERR;
    }

    fclose(main_table_file);
  }

  FILE * is_scheme_table_exists = file(scheme_table, "r", error);

  if (is_scheme_table_exists == nullptr) {
    FILE * const scheme_table_file = fopen(scheme_table, "w+b");

    if (scheme_table_file == nullptr) {
      repayment(config_path, history_path, tables_path, main_table, scheme_table, nullptr);

      return EX_IOERR;
    }

    const SystemTableScheme scheme = {
        .length = 21, .active_records = 0, .remove_records = 0, .memory_usage = 0, .is_system = 1};

    fwrite(&scheme, sizeof(scheme), 1, scheme_table_file);
    fwrite("main", 4, 1, scheme_table_file);
    fclose(scheme_table_file);
  }

  if (is_config_exists != nullptr) {
    fclose(is_config_exists);
  }

  if (is_history_exists != nullptr) {
    fclose(is_history_exists);
  }

  if (is_main_table_exists != nullptr) {
    fclose(is_main_table_exists);
  }

  if (is_scheme_table_exists != nullptr) {
    fclose(is_scheme_table_exists);
  }

  if (is_tables_dir_exists != nullptr) {
    closedir(is_tables_dir_exists);
  }

  repayment(config_path, history_path, tables_path, main_table, scheme_table, nullptr);

  return EX_OK;
}

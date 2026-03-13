#include "bootstrap.h"

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sysexits.h>
#include <sys/stat.h>

#include "distribute.h"

int bootstrap() {
  const char * const home = getenv("HOME");

  if (home == nullptr) {
    return EX_OSFILE;
  }

  char * const config_path = distribute(PATH_MAX, sizeof(*config_path));
  char * const history_path = distribute(PATH_MAX, sizeof(*history_path));
  char * const tables_path = distribute(PATH_MAX, sizeof(*tables_path));
  char * const main_table = distribute(10, sizeof(*main_table));
  char * const scheme_table = distribute(10, sizeof(*scheme_table));

  strcat(config_path, home);
  strcat(config_path, "/.config/stash/config.ini");

  strcat(history_path, home);
  strcat(history_path, "/.local/share/stash/.history");

  strcat(tables_path, home);
  strcat(tables_path, "/.local/share/stash/tables/");

  strcat(main_table, tables_path);
  strcat(main_table, "main.db");

  strcat(scheme_table, tables_path);
  strcat(scheme_table, "scheme.db");

  FILE * const is_config_exists = fopen(config_path, "r");

  if (is_config_exists == nullptr) {
    FILE * const config = fopen(config_path, "a+");

    fwrite(basic_configuration, 10, 1, config);
    fclose(is_config_exists);
    fclose(config);
  }

  FILE * const is_history_exists = fopen(history_path, "r");

  if (is_history_exists == nullptr) {
    FILE * const history = fopen(history_path, "a+");

    fclose(is_history_exists);
    fclose(history);
  }

  DIR * is_tables_dir_exists = opendir(tables_path);

  if (is_tables_dir_exists == nullptr) {
    mkdir(tables_path, 0755);

    closedir(is_tables_dir_exists);
  }

  FILE * is_main_table_exists = fopen(main_table, "r");

  if (fopen(main_table, "r") == nullptr) {
    FILE * const main_table_file = fopen(main_table, "w+b");

    fwrite("", 0, 1, main_table_file);
    fclose(is_main_table_exists);
    fclose(main_table_file);
  }

  FILE * is_scheme_table_exists = fopen(scheme_table, "r");

  if (is_scheme_table_exists == nullptr) {
    FILE * const scheme_table_file = fopen(scheme_table, "w+b");

    const Scheme scheme = {
        .length = 21, .active_records = 0, .remove_records = 0, .memory_usage = 0, .is_system = 1, .table = "main"};

    fwrite(&scheme, sizeof(scheme), 1, scheme_table_file);
    fclose(is_scheme_table_exists);
    fclose(scheme_table_file);
  }

  return EX_OK;
}

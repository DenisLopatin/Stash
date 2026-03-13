#include "bootstrap.h"

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sysexits.h>

#include "distribute.h"
#include "file.h"
#include "folder.h"

void bootstrap() {
  const char * const home = getenv("HOME");

  if (home == nullptr) {
    puts("Home directory doesn't exists.");

    exit(EX_OSFILE);
  }

  char * const config_path = distribute(PATH_MAX, sizeof(*config_path));
  char * const history_path = distribute(PATH_MAX, sizeof(*history_path));
  char * const tables_path = distribute(PATH_MAX, sizeof(*tables_path));
  char * const main_table = distribute(PATH_MAX, sizeof(*main_table));
  char * const scheme_table = distribute(PATH_MAX, sizeof(*scheme_table));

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

    if (config == nullptr) {
      strcat(*error, "The configuration path `/.config/stash/` doesn't exists");

      free(config_path);
      free(history_path);
      free(tables_path);
      free(main_table);
      free(scheme_table);

      return EX_IOERR;
    }

    fwrite(basic_configuration, strlen(basic_configuration), 1, config);
    fclose(config);
  }

  FILE * const is_history_exists = fopen(history_path, "r");

  if (is_history_exists == nullptr) {
    FILE * const history = fopen(history_path, "a+");

    fclose(history);
  }

  DIR * is_tables_dir_exists = opendir(tables_path);

  if (is_tables_dir_exists == nullptr) {
    const int status =  mkdir(tables_path, 0755);

    if (status == -1) {
      strcat(*error, "The standard configuration path `/.local/share/` not exists");

      free(config_path);
      free(history_path);
      free(tables_path);
      free(main_table);
      free(scheme_table);

      return EX_IOERR;
    }
  }

  FILE * is_main_table_exists = fopen(main_table, "r");

  if (is_main_table_exists == nullptr) {
    FILE * const main_table_file = fopen(main_table, "w+b");

    fclose(main_table_file);
  }

  FILE * is_scheme_table_exists = fopen(scheme_table, "r");

  if (is_scheme_table_exists == nullptr) {
    FILE * const scheme_table_file = fopen(scheme_table, "w+b");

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

  free(config_path);
  free(history_path);
  free(tables_path);
  free(main_table);
  free(scheme_table);

  return EX_OK;
}

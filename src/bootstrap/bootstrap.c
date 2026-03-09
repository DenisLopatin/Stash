#include "bootstrap.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#include "allocate.h"

void bootstrap() {
  char * const config_path = allocate(50 * sizeof(*config_path));
  char * const history_path = allocate(50 * sizeof(*history_path));
  char * const tables_path = allocate(50 * sizeof(*tables_path));
  char * const main_table = allocate(50 * sizeof(*main_table));
  char * const scheme_table = allocate(50 * sizeof(*scheme_table));

  strcat(config_path, getenv("HOME"));
  strcat(config_path, "/.config/stash/config.ini");

  strcat(history_path, getenv("HOME"));
  strcat(history_path, "/.local/share/stash/.history");

  strcat(tables_path, getenv("HOME"));
  strcat(tables_path, "/.local/share/stash/tables/");

  strcat(main_table, tables_path);
  strcat(main_table, "main.db");

  strcat(scheme_table, tables_path);
  strcat(scheme_table, "scheme.db");

  if (fopen(config_path, "r") == nullptr) {
    FILE * const config = fopen(config_path, "a+");

    fwrite(basic_configuration, 10, 1, config);
  }

  if (fopen(history_path, "r") == nullptr) {
    fopen(history_path, "a+");
  }

  if (opendir(tables_path) == nullptr) {
    mkdir(tables_path, 0644);
  }

  if (fopen(main_table, "r") == nullptr) {
    FILE * const main_table_file = fopen(main_table, "w+b");

    fwrite("", 100, 1, main_table_file);
  }

  if (fopen(scheme_table, "r") == nullptr) {
    FILE * const scheme_table_file = fopen(scheme_table, "w+b");

    fwrite("", 100, 1, scheme_table_file);
  }
}

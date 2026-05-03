#include "ini_parser.h"

#include <stdlib.h>
#include <string.h>
#include <sysexits.h>

int ini_parser(App * const app) {
  char * line = nullptr;
  size_t line_size = 0;

  while (getline(&line, &line_size, app->environment.config) != -1) {
    line[strcspn(line, "\n")] = '\0';

    const char * ptr = strchr(line, '=');

    if (ptr == nullptr) {
      continue;
    }

    char key[64] = {0};
    strncpy(key, line, ptr - line);

    if (strcmp(key, "name") == 0) {
      constexpr int value_size = sizeof(app->ini.user_name);

      strncpy(app->ini.user_name, ptr + 1, value_size - 1);
      app->ini.user_name[value_size - 1] = '\0';
    }

    if (strcmp(key, "history") == 0) {
      constexpr int value_size_enable = sizeof(app->ini.history_enable);
      constexpr int value_size_max_commands = sizeof(app->ini.history_max_commands);

      if (strncmp(ptr + 1, "enable", value_size_enable) == 0 || strncmp(ptr + 1, "disable", value_size_enable) == 0) {
        strncpy(app->ini.history_enable, ptr + 1, value_size_enable - 1);
        app->ini.user_name[value_size_enable - 1] = '\0';
      }

      if (strncmp(ptr + 1, "max_commands", value_size_max_commands) == 0) {
        char * end_ptr = nullptr;

        app->ini.history_max_commands = strtol(ptr + 1, &end_ptr, 10);
      }
    }

    if (strcmp(key, "database") == 0) {
      char * end_ptr = nullptr;

      app->ini.database_max_tables = strtol(ptr + 1, &end_ptr, 10);
    }

    if (strcmp(key, "tables") == 0) {
      constexpr int value_size_current = sizeof(app->ini.tables_current);
      constexpr int value_size_max_size = sizeof(app->ini.tables_max_size);

      if (strncmp(ptr + 1, "tales_current", value_size_current) == 0) {
        strncpy(app->ini.tables_current, ptr + 1, value_size_current - 1);
        app->ini.user_name[value_size_current - 1] = '\0';
      }

      if (strncmp(ptr + 1, "tables_max_size", value_size_max_size) == 0) {
        strncpy(app->ini.tables_current, ptr + 1, value_size_max_size - 1);
        app->ini.user_name[value_size_max_size - 1] = '\0';
      }
    }

    if (strcmp(key, "location") == 0) {
      constexpr int value_size = sizeof(app->ini.history_enable);

      if (strncmp(ptr + 1, "config_path", value_size) == 0 || strncmp(ptr + 1, "storage_path", value_size) == 0) {
        strncpy(app->ini.tables_current, ptr + 1, value_size - 1);
        app->ini.user_name[value_size - 1] = '\0';
      }
    }
  }

  free(line);

  return EX_OK;
}

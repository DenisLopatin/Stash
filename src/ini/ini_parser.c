#include "ini_parser.h"

#include <stdlib.h>
#include <string.h>
#include <sysexits.h>

int ini_parser(App * const app) {
  int user_section_count = 1;
  int history_section_count = 2;
  int database_section_count = 1;
  int tables_section_count = 2;
  int location_section_count = 2;

  char * line = nullptr;
  size_t line_size = 0;

  while (getline(&line, &line_size, app->environment.config) != -1) {
    char section_key[64] = {0};

    line[strcspn(line, "\n")] = '\0';
    strcpy(section_key, line);

    if (strcmp(section_key, "[User]") == 0) {
      while (getline(&line, &line_size, app->environment.config) != -1) {
        user_section_count -= 1;

        const char * ptr = strchr(line, '=');
        char directive_key[64] = {0};

        if (ptr == nullptr) {
          app->error.message = "Invalid directive in the [User] section, there is no assignment operation.";
          app->error.code = EX_USAGE;

          free(line);

          return EX_IOERR;
        }

        line[strcspn(line, "\n")] = '\0';
        strncpy(directive_key, line, ptr - line);

        if (strcmp(directive_key, "name") == 0) {
          constexpr int value_size = sizeof(app->ini.user_name);

          strncpy(app->ini.user_name, ptr + 1, value_size - 1);
          app->ini.user_name[value_size - 1] = '\0';
        }

        if (user_section_count == 0) {
          break;
        }
      }
    }

    if (strcmp(section_key, "[History]") == 0) {
      while (getline(&line, &line_size, app->environment.config) != -1) {
        constexpr int value_size_enable = sizeof(app->ini.history_enable);
        constexpr int value_size_max_commands = sizeof(app->ini.history_max_commands);

        history_section_count -= 1;

        const char * ptr = strchr(line, '=');
        char directive_key[64] = {0};

        if (ptr == nullptr) {
          app->error.message = "Invalid directive in the [History] section, there is no assignment operation.";
          app->error.code = EX_USAGE;

          free(line);

          return EX_IOERR;
        }

        line[strcspn(line, "\n")] = '\0';
        strncpy(directive_key, line, ptr - line);

        if (strncmp(directive_key, "enable", value_size_enable) == 0 ||
            strncmp(directive_key, "disable", value_size_enable) == 0) {
          strncpy(app->ini.history_enable, ptr + 1, value_size_enable - 1);
          app->ini.history_enable[value_size_enable - 1] = '\0';
        }

        if (strncmp(directive_key, "max_commands", value_size_max_commands) == 0) {
          char * end_ptr = nullptr;

          app->ini.history_max_commands = strtol(ptr + 1, &end_ptr, 10);
        }

        if (history_section_count == 0) {
          break;
        }
      }
    }

    if (strcmp(section_key, "[Database]") == 0) {
      while (getline(&line, &line_size, app->environment.config) != -1) {
        database_section_count -= 1;

        char * end_ptr = nullptr;
        const char * ptr = strchr(line, '=');
        char directive_key[64] = {0};

        if (ptr == nullptr) {
          app->error.message = "Invalid directive in the [Database] section, there is no assignment operation.";
          app->error.code = EX_USAGE;

          free(line);

          return EX_IOERR;
        }

        line[strcspn(line, "\n")] = '\0';
        strncpy(directive_key, line, ptr - line);

        app->ini.database_max_tables = strtol(ptr + 1, &end_ptr, 10);

        if (database_section_count == 0) {
          break;
        }
      }
    }

    if (strcmp(section_key, "[Tables]") == 0) {
      while (getline(&line, &line_size, app->environment.config) != -1) {
        constexpr int value_size_current = sizeof(app->ini.tables_current);
        constexpr int value_size_max_size = sizeof(app->ini.tables_max_size);

        tables_section_count -= 1;

        const char * ptr = strchr(line, '=');
        char directive_key[64] = {0};

        if (ptr == nullptr) {
          app->error.message = "Invalid directive in the [Tables] section, there is no assignment operation.";
          app->error.code = EX_USAGE;

          free(line);

          return EX_IOERR;
        }

        line[strcspn(line, "\n")] = '\0';
        strncpy(directive_key, line, ptr - line);

        if (strncmp(directive_key, "tales_current", value_size_current) == 0) {
          strncpy(app->ini.tables_current, ptr + 1, value_size_current - 1);
          app->ini.tables_current[value_size_current - 1] = '\0';
        }

        if (strncmp(directive_key, "tables_max_size", value_size_max_size) == 0) {
          strncpy(app->ini.tables_max_size, ptr + 1, value_size_max_size - 1);
          app->ini.tables_max_size[value_size_max_size - 1] = '\0';
        }

        if (tables_section_count == 0) {
          break;
        }
      }
    }

    if (strcmp(section_key, "[Location]") == 0) {
      while (getline(&line, &line_size, app->environment.config) != -1) {
        constexpr int value_size = sizeof(app->ini.history_enable);

        location_section_count -= 1;

        const char * ptr = strchr(line, '=');
        char directive_key[64] = {0};

        if (ptr == nullptr) {
          app->error.message = "Invalid directive in the [Location] section, there is no assignment operation.";
          app->error.code = EX_USAGE;

          free(line);

          return EX_IOERR;
        }

        line[strcspn(line, "\n")] = '\0';
        strncpy(directive_key, line, ptr - line);

        if (strncmp(directive_key, "config_path", value_size) == 0) {
          strncpy(app->ini.location_config_path, ptr + 1, value_size - 1);
          app->ini.location_config_path[value_size - 1] = '\0';
        }

        if (strncmp(directive_key, "storage_path", value_size) == 0) {
          strncpy(app->ini.location_storage_path, ptr + 1, value_size - 1);
          app->ini.location_storage_path[value_size - 1] = '\0';
        }

        if (tables_section_count == 0) {
          break;
        }
      }
    }
  }

  free(line);

  if (user_section_count != 0 || history_section_count != 0 || database_section_count != 0 ||
      tables_section_count != 0 || location_section_count != 0) {
    app->error.message = "There are not enough sections for the correct operation of the .ini configuration file.";
    app->error.code = EX_USAGE;

    return EX_USAGE;
  }

  return EX_OK;
}

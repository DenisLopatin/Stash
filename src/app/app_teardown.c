#include "app_teardown.h"

#include <iniparser.h>
#include <string.h>

#include "constants.h"

void app_teardown(App const * app) {
  fclose(app->environment.config);
  fclose(app->environment.history);
  fclose(app->environment.logging);

  char history_commands[16];
  char tables_limit[16];
  char tables_quantity[16];
  snprintf(history_commands, sizeof(history_commands), "%zu", app->ini.history_commands);
  snprintf(tables_limit, sizeof(tables_limit), "%zu", app->ini.tables_limit);
  snprintf(tables_quantity, sizeof(tables_quantity), "%zu", app->ini.tables_quantity);

  iniparser_set(app->environment.ini, INI_USER_NAME, app->ini.user_name);
  iniparser_set(app->environment.ini, INI_HISTORY_STATUS, app->ini.history_status);
  iniparser_set(app->environment.ini, INI_HISTORY_COMMANDS, history_commands);
  iniparser_set(app->environment.ini, INI_TABLES_LIMIT, tables_limit);
  iniparser_set(app->environment.ini, INI_TABLES_LIMIT, tables_quantity);
  iniparser_set(app->environment.ini, INI_TABLES_CURRENT, app->ini.tables_current);
  iniparser_set(app->environment.ini, INI_TABLES_PRIMARY, app->ini.tables_primary);
  iniparser_set(app->environment.ini, INI_TABLES_SIZE, app->ini.tables_size);
  iniparser_set(app->environment.ini, INI_LOCATION_CONFIG, app->ini.location_config);
  iniparser_set(app->environment.ini, INI_LOCATION_STORAGE, app->ini.location_storage);
  iniparser_set(app->environment.ini, INI_LOCATION_STATE, app->ini.location_state);

  iniparser_dump_ini(app->environment.ini, app->environment.config);

  iniparser_freedict(app->environment.ini);
}

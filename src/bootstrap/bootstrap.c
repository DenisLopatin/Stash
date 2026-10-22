#include "bootstrap.h"

#include <dictionary.h>
#include <dirent.h>
#include <iniparser.h>
#include <stdio.h>
#include <sysexits.h>

#include "constants.h"
#include "bootstrap_messages.h"
#include "bootstrapper.h"
#include "measure.h"
#include "nullable.h"
#include "producer/infrastructure/producer_archive.h"
#include "producer/infrastructure/producer_config.h"
#include "producer/infrastructure/producer_history.h"
#include "producer/infrastructure/producer_logging.h"
#include "producer/infrastructure/producer_state.h"
#include "producer/infrastructure/producer_storage.h"
#include "producer/producer.h"
#include "producer/root/producer_root.h"
#include "producer/tables/producer_main_migration.h"

int bootstrap(App * const app) {
  char app_config_folder[PATH_MAX];
  char app_share_folder[PATH_MAX];
  char config_path[PATH_MAX];
  char state_path[PATH_MAX];
  char history_path[PATH_MAX];
  char logging_path[PATH_MAX];
  char tables_path[PATH_MAX];
  char archive_path[PATH_MAX];
  char main_table[PATH_MAX];

  snprintf(app_config_folder, PATH_MAX, "%s", app->location.config);
  snprintf(app_share_folder, PATH_MAX, "%s", app->location.app);
  snprintf(tables_path, PATH_MAX, "%s", app->location.storage);
  snprintf(archive_path, PATH_MAX, "%s", app->location.archive);
  snprintf(state_path, PATH_MAX, "%s", app->location.state);

  const int ini_chars = snprintf(config_path, PATH_MAX, "%s/stash.ini", app->location.config);
  const int log_chars = snprintf(logging_path, PATH_MAX, "%s/stash.log", app->location.state);
  const int history_chars = snprintf(history_path, PATH_MAX, "%s/.history", app->location.state);
  const int main_db_chars = snprintf(main_table, PATH_MAX, "%s/main.db", app->location.storage);

  if (ini_chars > PATH_MAX || log_chars > PATH_MAX || history_chars > PATH_MAX || main_db_chars > PATH_MAX) {
    app->error.message = STASH_BOOTSTRAP_MSG_FILENAME_TOO_LONG;
    app->error.code = EX_IOERR;

    return EX_IOERR;
  }

  if (!measure(8, app_config_folder, app_share_folder, config_path, logging_path, history_path, tables_path,
               archive_path, main_table)) {
    app->error.message = STASH_BOOTSTRAP_MSG_LOCATION_TOO_LONG;
    app->error.code = EX_IOERR;

    return EX_IOERR;
  }

  const Bootstrapper bootstrapper[] = {
      {.loader.builder = producer_root,           .loader.resource = app_config_folder},
      {.loader.builder = producer_root,           .loader.resource = app_share_folder },
      {.loader.builder = producer_config,         .loader.resource = config_path      },
      {.loader.builder = producer_state,          .loader.resource = state_path       },
      {.loader.builder = producer_logging,        .loader.resource = logging_path     },
      {.loader.builder = producer_history,        .loader.resource = history_path     },
      {.loader.builder = producer_storage,        .loader.resource = tables_path      },
      {.loader.builder = producer_archive,        .loader.resource = archive_path     },
      {.loader.builder = producer_main_migration, .loader.resource = main_table       },
      nullptr
  };

  const int producer_code = producer(bootstrapper, &app->error.message);

  if (producer_code != EX_OK) {
    return producer_code;
  }

  FILE * config = fopen(config_path, "w");
  FILE * logging = fopen(logging_path, "a");
  FILE * history = fopen(history_path, "a");

  if (nullable(3, config, logging, history)) {
    const char * const message = STASH_BOOTSTRAP_MSG_OPEN_FILES_FORMAT;

    if (asprintf(&app->error.message, message, config_path, logging_path, history_path) == -1) {
      return EX_OSERR;
    }

    return EX_IOERR;
  }

  dictionary * const ini = iniparser_load(config_path);

  app->environment.config = config;
  app->environment.logging = logging;
  app->environment.history = history;
  app->environment.ini = ini;

  if (ini == nullptr) {
    app->error.message = STASH_BOOTSTRAP_MSG_INI_NOT_FOUND;
    app->error.code = EX_USAGE;

    return EX_USAGE;
  }

  app->ini.user_name = (char *)iniparser_getstring(ini, INI_USER_NAME, "Guest");
  app->ini.history_status = (char *)iniparser_getstring(ini, INI_HISTORY_STATUS, "enable");
  app->ini.history_commands = (size_t)iniparser_getint(ini, INI_HISTORY_COMMANDS, 500);
  app->ini.tables_limit = (size_t)iniparser_getint(ini, INI_TABLES_LIMIT, 10);
  app->ini.tables_current = (char *)iniparser_getstring(ini, INI_TABLES_CURRENT, "main");
  app->ini.tables_primary = (char *)iniparser_getstring(ini, INI_TABLES_PRIMARY, "main");
  app->ini.tables_size = (char *)iniparser_getstring(ini, INI_TABLES_SIZE, "10MiB");
  app->ini.location_config = (char *)iniparser_getstring(ini, INI_LOCATION_CONFIG, "/.config/stash/");
  app->ini.location_storage = (char *)iniparser_getstring(ini, INI_LOCATION_STORAGE, "/.local/share/stash/");
  app->ini.location_storage = (char *)iniparser_getstring(ini, INI_LOCATION_STATE, "/.local/share/stash/");

  return EX_OK;
}

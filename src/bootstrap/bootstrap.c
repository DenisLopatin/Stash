#include "bootstrap.h"

#include <dictionary.h>
#include <dirent.h>
#include <iniparser.h>
#include <stdio.h>
#include <sysexits.h>

#include "bootstrapper.h"
#include "measure.h"
#include "nullable.h"
#include "producer/infrastructure/producer_archive.h"
#include "producer/infrastructure/producer_config.h"
#include "producer/infrastructure/producer_history.h"
#include "producer/infrastructure/producer_logging.h"
#include "producer/infrastructure/producer_storage.h"
#include "producer/producer.h"
#include "producer/root/producer_root.h"
#include "producer/tables/producer_main_migration.h"

int bootstrap(App * const app) {
  char app_config_folder[PATH_MAX];
  char app_share_folder[PATH_MAX];
  char config_path[PATH_MAX];
  char history_path[PATH_MAX];
  char logging_path[PATH_MAX];
  char tables_path[PATH_MAX];
  char archive_path[PATH_MAX];
  char main_table[PATH_MAX];

  snprintf(app_config_folder, PATH_MAX, "%s", app->location.config);
  snprintf(app_share_folder, PATH_MAX, "%s", app->location.app);
  snprintf(tables_path, PATH_MAX, "%s", app->location.storage);
  snprintf(archive_path, PATH_MAX, "%s", app->location.archive);
  snprintf(config_path, PATH_MAX, "%s/stash.ini", app->location.config);
  snprintf(logging_path, PATH_MAX, "%s/stash.log", app->location.app);
  snprintf(history_path, PATH_MAX, "%s/.history", app->location.app);
  snprintf(main_table, PATH_MAX, "%s/main.db", app->location.storage);

  if (!measure(8, app_config_folder, app_share_folder, config_path, logging_path, history_path, tables_path,
               archive_path, main_table)) {
    app->error.message = "The directory location is longer than the maximum possible string length.";
    app->error.code = EX_IOERR;

    return EX_IOERR;
  }

  const Bootstrapper bootstrapper[] = {
      {.loader.builder = producer_root,           .loader.resource = app_config_folder},
      {.loader.builder = producer_root,           .loader.resource = app_share_folder },
      {.loader.builder = producer_config,         .loader.resource = config_path      },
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

  FILE * config = fopen(config_path, "a");
  FILE * logging = fopen(logging_path, "a");
  FILE * history = fopen(history_path, "a");

  if (nullable(3, config, logging, history)) {
    const char * const message = "Can't open application file via initialization: %s, %s, %s";

    if (asprintf(&app->error.message, message, config_path, logging_path, history_path) == -1) {
      return EX_OSERR;
    }

    return EX_IOERR;
  }

  app->environment.config = config;
  app->environment.logging = logging;
  app->environment.history = history;

  dictionary * const ini = iniparser_load(app->location.config);

  if (ini == nullptr) {
    app->error.message = "The ini file is not found, check the path `/.config/stash/stash.ini`.";
    app->error.code = EX_USAGE;

    return EX_USAGE;
  }

  app->ini.user_name = (char *)iniparser_getstring(ini, "user::name", "Guest");
  app->ini.history_history = (char *)iniparser_getstring(ini, "history::history", "enable");
  app->ini.history_max_commands = (size_t)iniparser_getstring(ini, "history::max_commands", "500");
  app->ini.database_max_tables = (size_t)iniparser_getstring(ini, "database::max_tables", "10");
  app->ini.tables_current = (char *)iniparser_getstring(ini, "tables::current", "main");
  app->ini.tables_primary = (char *)iniparser_getstring(ini, "tables::primary", "main");
  app->ini.tables_max_size = (char *)iniparser_getstring(ini, "tables::max_size", "10MiB");
  app->ini.location_config_path = (char *)iniparser_getstring(ini, "location::config_path", "/.config/stash/");
  app->ini.location_storage_path = (char *)iniparser_getstring(ini, "location::storage_path", "/.local/share/stash/");

  iniparser_freedict(ini);

  return EX_OK;
}

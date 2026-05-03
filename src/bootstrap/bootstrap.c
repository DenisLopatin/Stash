#include "bootstrap.h"

#include <dirent.h>
#include <stdio.h>
#include <sysexits.h>

#include "bootstrapper.h"
#include "ini_parser.h"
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

int bootstrap(const char * home, App * const app) {
  if (home == nullptr) {
    app->error.message = "Home directory doesn't exists.";

    return EX_OSFILE;
  }

  char app_config_folder[PATH_MAX];
  char app_share_folder[PATH_MAX];
  char config_path[PATH_MAX];
  char history_path[PATH_MAX];
  char logging_path[PATH_MAX];
  char tables_path[PATH_MAX];
  char archive_path[PATH_MAX];
  char main_table[PATH_MAX];

  snprintf(app_config_folder, PATH_MAX, "%s/%s", home, app->location.config);
  snprintf(app_share_folder, PATH_MAX, "%s/%s", home, app->location.app);
  snprintf(config_path, PATH_MAX, "%s/%s/config.ini", home, app->location.config);
  snprintf(logging_path, PATH_MAX, "%s/%s/stash.log", home, app->location.app);
  snprintf(history_path, PATH_MAX, "%s/%s/.history", home, app->location.app);
  snprintf(tables_path, PATH_MAX, "%s/%s/", home, app->location.storage);
  snprintf(archive_path, PATH_MAX, "%s/%s/", home, app->location.archive);
  snprintf(main_table, PATH_MAX, "%s/%s/main.db", home, app->location.storage);

  if (!measure(8, app_config_folder, app_share_folder, config_path, logging_path, history_path, tables_path,
               archive_path, main_table)) {
    app->error.message = "The directory location is longer than the maximum possible string length.";

    return EX_IOERR;
  }

  const Bootstrapper bootstrapper[] = {
      {producer_root,           app_config_folder},
      {producer_root,           app_share_folder },
      {producer_config,         config_path      },
      {producer_logging,        logging_path     },
      {producer_history,        history_path     },
      {producer_storage,        tables_path      },
      {producer_archive,        archive_path     },
      {producer_main_migration, main_table       },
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

  const int ini_initialize_code = ini_parser(app);

  if (ini_initialize_code != EX_OK) {
    const char * const message = "Can't initialization ini file by path: %s";

    if (asprintf(&app->error.message, message, config_path) == -1) {
      return EX_OSERR;
    }

    return EX_IOERR;
  }

  return EX_OK;
}

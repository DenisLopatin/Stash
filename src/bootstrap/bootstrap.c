#include "bootstrap.h"

#include <dirent.h>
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
#include "producer/tables/producer_scheme_migration.h"

int bootstrap(const char * home, const Location location, Environment * const environment, char ** error) {
  if (home == nullptr) {
    *error = "Home directory doesn't exists.";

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
  char scheme_table[PATH_MAX];

  snprintf(app_config_folder, PATH_MAX, "%s/%s", home, location.config);
  snprintf(app_share_folder, PATH_MAX, "%s/%s", home, location.app);
  snprintf(config_path, PATH_MAX, "%s/%s/config.ini", home, location.config);
  snprintf(logging_path, PATH_MAX, "%s/%s/stash.log", home, location.app);
  snprintf(history_path, PATH_MAX, "%s/%s/.history", home, location.app);
  snprintf(tables_path, PATH_MAX, "%s/%s/", home, location.storage);
  snprintf(archive_path, PATH_MAX, "%s/%s/", home, location.archive);
  snprintf(main_table, PATH_MAX, "%s/%s/main.db", home, location.storage);
  snprintf(scheme_table, PATH_MAX, "%s/%s/scheme.db", home, location.storage);

  if (!measure(8, app_config_folder, app_share_folder, config_path, logging_path, history_path, tables_path,
               archive_path, main_table, scheme_table)) {
    *error = "The directory location is longer than the maximum possible string length.";

    return EX_IOERR;
  }

  const Bootstrapper bootstrapper[] = {
      {producer_root,             app_config_folder},
      {producer_root,             app_share_folder },
      {producer_config,           config_path      },
      {producer_logging,          logging_path     },
      {producer_history,          history_path     },
      {producer_storage,          tables_path      },
      {producer_archive,          archive_path     },
      {producer_main_migration,   main_table       },
      {producer_scheme_migration, scheme_table     },
      nullptr
  };

  const int producer_code = producer(bootstrapper, error);

  if (producer_code != EX_OK) {
    return producer_code;
  }

  FILE * config = fopen(config_path, "a");
  FILE * logging = fopen(logging_path, "a");
  FILE * history = fopen(history_path, "a");

  if (nullable(3, config, logging, history)) {
    const char * const message = "Can't open application file via initialization: %s, %s, %s";

    if (asprintf(error, message, config_path, logging_path, history_path) == -1) {
      return EX_OSERR;
    }

    return EX_IOERR;
  }

  environment->config = config;
  environment->logging = logging;
  environment->history = history;

  return EX_OK;
}

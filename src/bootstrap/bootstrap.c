#include "bootstrap.h"

#include <dirent.h>
#include <stdio.h>
#include <sysexits.h>

#include "bootstrapper.h"
#include "producer/infrastructure/producer_config.h"
#include "producer/infrastructure/producer_history.h"
#include "producer/infrastructure/producer_logging.h"
#include "producer/infrastructure/producer_storage.h"
#include "producer/producer.h"
#include "producer/root/producer_root.h"
#include "producer/tables/producer_main_migration.h"
#include "producer/tables/producer_scheme_migration.h"

int bootstrap(const char * const home, const Location locator, char ** error) {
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
  char main_table[PATH_MAX];
  char scheme_table[PATH_MAX];

  // TODO: path max check

  snprintf(app_config_folder, PATH_MAX, "%s/%s", home, locator.config);
  snprintf(app_share_folder, PATH_MAX, "%s/%s", home, locator.app);
  snprintf(config_path, PATH_MAX, "%s/%s/config.ini", home, locator.config);
  snprintf(logging_path, PATH_MAX, "%s/%s/stash.log", home, locator.app);
  snprintf(history_path, PATH_MAX, "%s/%s/.history", home, locator.app);
  snprintf(tables_path, PATH_MAX, "%s/%s/", home, locator.storage);
  snprintf(main_table, PATH_MAX, "%s/%s/main.db", home, locator.storage);
  snprintf(scheme_table, PATH_MAX, "%s/%s/scheme.db", home, locator.storage);

  const Bootstrapper bootstrapper[] = {
      {producer_root,             app_config_folder},
      {producer_root,             app_share_folder },
      {producer_config,           config_path      },
      {producer_logging,          logging_path     },
      {producer_history,          history_path     },
      {producer_storage,          tables_path      },
      {producer_main_migration,   main_table       },
      {producer_scheme_migration, scheme_table     },
      nullptr
  };

  return producer(bootstrapper, error);
}

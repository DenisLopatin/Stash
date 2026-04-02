#include "bootstrap.h"

#include <dirent.h>
#include <stdio.h>
#include <sysexits.h>

#include "maker.h"
#include "producer/infrastructure/producer_config.h"
#include "producer/infrastructure/producer_history.h"
#include "producer/infrastructure/producer_logging.h"
#include "producer/infrastructure/producer_storage.h"
#include "producer/producer.h"
#include "producer/root/producer_root.h"
#include "producer/tables/producer_main_migration.h"
#include "producer/tables/producer_scheme_migration.h"

int bootstrap(const Environment environment, char ** error) {
  if (environment.home_path == nullptr) {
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

  snprintf(app_config_folder, PATH_MAX, "%s/%s", environment.home_path, environment.config_path);
  snprintf(app_share_folder, PATH_MAX, "%s/%s", environment.home_path, environment.app_path);
  snprintf(config_path, PATH_MAX, "%s/%s/config.ini", environment.home_path, environment.config_path);
  snprintf(logging_path, PATH_MAX, "%s/%s/stash.log", environment.home_path, environment.app_path);
  snprintf(history_path, PATH_MAX, "%s/%s/.history", environment.home_path, environment.app_path);
  snprintf(tables_path, PATH_MAX, "%s/%s/", environment.home_path, environment.app_storage_path);
  snprintf(main_table, PATH_MAX, "%s/%s/main.db", environment.home_path, environment.app_storage_path);
  snprintf(scheme_table, PATH_MAX, "%s/%s/scheme.db", environment.home_path, environment.app_storage_path);

  const maker makers[] = {
      producer_root,    producer_root,           producer_config,           producer_logging, producer_history,
      producer_storage, producer_main_migration, producer_scheme_migration, nullptr,
  };

  const char * resources[] = {
      app_config_folder, app_share_folder, config_path,  logging_path, history_path,
      tables_path,       main_table,       scheme_table, nullptr,
  };

  return producer(makers, resources, error);
}

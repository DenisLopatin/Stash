#include "bootstrap.h"

#include <dirent.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sysexits.h>

#include "creator/creator.h"
#include "creator/infrastructure/config_creator.h"
#include "creator/infrastructure/history_creator.h"
#include "creator/infrastructure/storage_creator.h"
#include "creator/tables/main_migration.h"
#include "creator/tables/schema_migration.h"
#include "distribute.h"
#include "maker.h"
#include "nullable.h"
#include "repayment.h"

int bootstrap(const Environment environment, char ** error) {
  if (environment.home_path == nullptr) {
    *error = "Home directory doesn't exists.";

    return EX_OSFILE;
  }

  char config_stash_path[PATH_MAX];
  char app_stash_path[PATH_MAX];

  snprintf(config_stash_path, sizeof(config_stash_path), "%s/%s", environment.home_path, environment.config_path);
  snprintf(app_stash_path, sizeof(app_stash_path), "%s/%s", environment.home_path, environment.app_path);

  if (opendir(config_stash_path) == nullptr) {
    if (mkdir(config_stash_path, 0755) != 0) {
      *error = "Can't create 'stash' root folder for configurations.";

      return EX_IOERR;
    }
  }

  if (opendir(app_stash_path) == nullptr) {
    if (mkdir(app_stash_path, 0755) != 0) {
      *error = "Can't create 'stash' root folder for application.";

      return EX_IOERR;
    }
  }

  char * config_path = distribute(PATH_MAX, sizeof(*config_path), error);
  char * history_path = distribute(PATH_MAX, sizeof(*history_path), error);
  char * tables_path = distribute(PATH_MAX, sizeof(*tables_path), error);
  char * main_table = distribute(PATH_MAX, sizeof(*main_table), error);
  char * scheme_table = distribute(PATH_MAX, sizeof(*scheme_table), error);

  if (nullable(5, config_path, history_path, tables_path, main_table, scheme_table)) {
    return EX_OSERR;
  }

  snprintf(config_path, PATH_MAX, "%s/%s/config.ini", environment.home_path, environment.config_path);
  snprintf(history_path, PATH_MAX, "%s/%s/.history", environment.home_path, environment.app_path);
  snprintf(tables_path, PATH_MAX, "%s/%s/", environment.home_path, environment.app_storage_path);
  snprintf(main_table, PATH_MAX, "%s/%s/main.db", environment.home_path, environment.app_storage_path);
  snprintf(scheme_table, PATH_MAX, "%s/%s/scheme.db", environment.home_path, environment.app_storage_path);

  const maker makers[] = {config_creator, history_creator, storage_creator, main_migration, scheme_migration, nullptr};
  const char * resources[] = {config_path, history_path, tables_path, main_table, scheme_table, nullptr};

  const int code = creator(makers, resources, error);

  if (code != EX_OK) {
    repayment((void **)&config_path, &history_path, &tables_path, &main_table, &scheme_table, nullptr);
  }

  return code;
}

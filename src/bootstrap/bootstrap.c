#include "bootstrap.h"

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <sysexits.h>

#include "config_creator.h"
#include "distribute.h"
#include "history_creator.h"
#include "main_migration.h"
#include "nullable.h"
#include "repayment.h"
#include "schema_migration.h"
#include "storage_creator.h"

int bootstrap(const Environment environment, char ** error) {
  const char * const home = getenv("HOME");

  if (home == nullptr) {
    *error = "Home directory doesn't exists.";

    return EX_OSFILE;
  }

  char * config_path = distribute(PATH_MAX, sizeof(*config_path), error);
  char * history_path = distribute(PATH_MAX, sizeof(*history_path), error);
  char * tables_path = distribute(PATH_MAX, sizeof(*tables_path), error);
  char * main_table = distribute(PATH_MAX, sizeof(*main_table), error);
  char * scheme_table = distribute(PATH_MAX, sizeof(*scheme_table), error);

  if (config_path == nullptr || history_path == nullptr || tables_path == nullptr || main_table == nullptr ||
      scheme_table == nullptr) {
    return EX_OSERR;
  }

  snprintf(config_path, PATH_MAX, "%s/%s/config.ini", home, environment.config_path);
  snprintf(history_path, PATH_MAX, "%s/%s/.history", home, environment.config_path);
  snprintf(tables_path, PATH_MAX, "%s/%s", home, environment.app_storage_path);
  snprintf(main_table, PATH_MAX, "%s/%s/main.db", home, environment.app_storage_path);
  snprintf(scheme_table, PATH_MAX, "%s/%s/scheme.db", home, environment.app_storage_path);

  if (config_creator(config_path, error) != EX_OK) {
    repayment(config_path, history_path, tables_path, main_table, scheme_table, nullptr);

    return EX_IOERR;
  }

  if (history_creator(history_path, error) != EX_OK) {
    repayment(config_path, history_path, tables_path, main_table, scheme_table, nullptr);

    return EX_IOERR;
  }

  if (storage_creator(tables_path, error) != EX_OK) {
    repayment(config_path, history_path, tables_path, main_table, scheme_table, nullptr);

    return EX_IOERR;
  }

  if (main_migration(main_table, error) != EX_OK) {
    repayment(config_path, history_path, tables_path, main_table, scheme_table, nullptr);

    return EX_IOERR;
  }

  if (scheme_migration(scheme_table, error) != EX_OK) {
    repayment(config_path, history_path, tables_path, main_table, scheme_table, nullptr);

    return EX_IOERR;
  }

  repayment(config_path, history_path, tables_path, main_table, scheme_table, nullptr);

  return EX_OK;
}

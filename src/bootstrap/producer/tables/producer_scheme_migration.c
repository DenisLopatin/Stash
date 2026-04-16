#include <stdio.h>
#include <sysexits.h>

#include "data/storage.h"
#include "producer_scheme_migration.h"

int producer_scheme_migration(const char * const path, char ** error) {
  FILE * is_scheme_table_exists = fopen(path, "r");

  if (is_scheme_table_exists == nullptr) {
    FILE * const scheme_table_file = fopen(path, "w+b");

    if (scheme_table_file == nullptr) {
      *error = "Can't create scheme table.";

      return EX_IOERR;
    }

    const SystemTableScheme scheme = {
        .length = 21,
        .active_records = 0,
        .remove_records = 0,
        .memory_usage = 0,
        .is_system = 1,
    };

    fwrite(&scheme, sizeof(scheme), 1, scheme_table_file);
    fwrite("main", 4, 1, scheme_table_file);

    fclose(scheme_table_file);

    return EX_OK;
  }

  fclose(is_scheme_table_exists);

  return EX_OK;
}

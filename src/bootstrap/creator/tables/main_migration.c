#include "main_migration.h"

#include <stdio.h>
#include <sysexits.h>

#include "file.h"

int main_migration(const char * const path, char ** error) {
  FILE * is_main_table_exists = file(path, "r", error);

  if (is_main_table_exists == nullptr) {
    FILE * const main_table_file = fopen(path, "w+b");

    if (main_table_file == nullptr) {

      return EX_IOERR;
    }

    fclose(main_table_file);

    return EX_OK;
  }

  fclose(is_main_table_exists);

  return EX_OK;
}

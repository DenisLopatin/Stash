#include "producer_main_migration.h"

#include <stdio.h>
#include <sysexits.h>

#include "crc32.h"
#include "data/storage.h"

int producer_main_migration(const char * const path, char ** error) {
  FILE * is_main_table_exists = fopen(path, "r");

  if (is_main_table_exists == nullptr) {
    FILE * const main_table_file = fopen(path, "w+b");

    if (main_table_file == nullptr) {
      *error = "Can't create main table.";

      return EX_IOERR;
    }

    CustomTable128Scheme main_table = {
        .CRC32 = 0,
        .status = 1,
        .reserved = 0,
        .k_len = 13,
        .v_len = 47,
        .key = "documentation",
        .value = "https://github.com/DenisLopatin.github.io/stash",
    };

    constexpr int length = sizeof(main_table) - offsetof(CustomTable128Scheme, status);
    main_table.CRC32 = crc32(&main_table.status, length);

    fwrite(&main_table, sizeof(main_table), 1, main_table_file);
    fclose(main_table_file);

    return EX_OK;
  }

  fclose(is_main_table_exists);

  return EX_OK;
}

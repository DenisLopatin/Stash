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

    TableHeaderScheme table_header_scheme = {
        .CRC32 = 0,
        .reserved = 0,
        .is_protected = 1,
        .key_length = 56,
        .value_length = 64,
        .memory_usage = 16,
        .active_records = 1,
        .remove_records = 0,
    };

    Table128Scheme main_table = {
        .CRC32 = 0,
        .status = 1,
        .reserved = 0,
        .k_len = 13,
        .v_len = 47,
        .key = "documentation",
        .value = "https://github.com/DenisLopatin.github.io/stash",
    };

    constexpr int header_size = sizeof(table_header_scheme) - offsetof(TableHeaderScheme, is_protected);
    constexpr int data_size = sizeof(main_table) - offsetof(Table128Scheme, status);

    table_header_scheme.CRC32 = crc32(&table_header_scheme.is_protected, header_size);
    main_table.CRC32 = crc32(&main_table.status, data_size);

    fwrite(&table_header_scheme, sizeof(table_header_scheme), 1, main_table_file);
    fwrite(&main_table, sizeof(main_table), 1, main_table_file);
    fclose(main_table_file);

    return EX_OK;
  }

  fclose(is_main_table_exists);

  return EX_OK;
}

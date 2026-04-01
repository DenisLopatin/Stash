#include "main_migration.h"

#include <stdio.h>
#include <sysexits.h>

#include "data/storage.h"
#include "file.h"

int main_migration(const char * const path, char ** error) {
  FILE * is_main_table_exists = file(path, "r", error);

  if (is_main_table_exists == nullptr) {
    FILE * const main_table_file = fopen(path, "w+b");

    if (main_table_file == nullptr) {
      return EX_IOERR;
    }

    constexpr int key_len = 13;
    constexpr int val_len = 47;
    constexpr char key[key_len] = "documentation";
    constexpr char value[val_len] = "https://github.com/DenisLopatin.github.io/stash";

    const CustomTableScheme main = {
      .status = 1,
      .count = 1,
      .k_len = key_len,
      .v_len = val_len
    };

    const CustomTableReverseScheme main_reverse = {
      .v_len = val_len,
      .k_len = key_len,
      .count = 1,
      .status = 1
    };

    fwrite(&main, sizeof(main), 1, main_table_file);
    fwrite(key, sizeof(key), 1, main_table_file);
    fwrite(value, sizeof(value), 1, main_table_file);
    fwrite(&main_reverse, sizeof(main_reverse), 1, main_table_file);

    fclose(main_table_file);

    return EX_OK;
  }

  fclose(is_main_table_exists);

  return EX_OK;
}

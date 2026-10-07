#include "validator_put.h"

#include <string.h>
#include <sysexits.h>

#include "crc32.h"
#include "data/storage.h"

bool validator_put(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc != 3) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  constexpr int max_table_name = 255;

  const char * const key = argv[1];
  const char * const value = argv[2];
  char table[max_table_name];

  const char * const current_table = app.ini.tables_current;

  snprintf(table, max_table_name, "%s/%s.db", app.location.storage, current_table);

  FILE * storage = fopen(table, "rb");

  if (storage == nullptr) {
    routing->message = "Can't open the table file";
    routing->code = EX_IOERR;

    return false;
  }

  TableHeaderScheme table_header_scheme;

  constexpr int size = sizeof(table_header_scheme) - offsetof(TableHeaderScheme, is_protected);
  const size_t count = fread(&table_header_scheme, sizeof(table_header_scheme), 1, storage);

  if (count != 1) {
    routing->message = "The file may have been corrupted.";
    routing->code = EX_IOERR;

    fclose(storage);

    return false;
  }

  const uint32_t crc = crc32(&table_header_scheme.is_protected, size);

  if (table_header_scheme.CRC32 != crc) {
    routing->message = "The table header has been corrupted, migrate the data to another table.";
    routing->code = EX_IOERR;

    fclose(storage);

    return false;
  }

  const int key_length = table_header_scheme.key_length;
  const int value_length = table_header_scheme.value_length;

  if (strlen(key) > key_length) {
    routing->message = "The maximum key length for this table has been exceeded.";
    routing->code = EX_USAGE;

    fclose(storage);

    return false;
  }

  if (strlen(value) > value_length) {
    routing->message = "The maximum value length for this table has been exceeded.";
    routing->code = EX_USAGE;

    fclose(storage);

    return false;
  }

  fclose(storage);

  return true;
}

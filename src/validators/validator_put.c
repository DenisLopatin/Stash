#include "validator_put.h"

#include <string.h>
#include <sysexits.h>

#include "crc32.h"
#include "data/storage.h"
#include "validator_messages.h"

bool validator_put(const int argc, const char * const argv[], App app) {
  if (argc != 3) {
    app.error.message = STASH_MSG_INCORRECT_ARGC;
    app.error.code = EX_USAGE;

    return false;
  }

  const char * const key = argv[1];
  const char * const value = argv[2];
  char table[PATH_MAX];

  const char * const current_table = app.ini.tables_current;

  const int characters = snprintf(table, PATH_MAX, "%s/%s.db", app.location.storage, current_table);

  if (characters >= PATH_MAX) {
    app.error.message = STASH_VALIDATOR_MSG_CREATE_PATH_LENGTH_EXCEEDED;
    app.error.code = EX_USAGE;

    return false;
  }

  FILE * storage = fopen(table, "rb");

  if (storage == nullptr) {
    app.error.message = STASH_MSG_CANT_OPEN_TABLE;
    app.error.code = EX_IOERR;

    return false;
  }

  TableHeaderScheme table_header_scheme;

  constexpr int size = sizeof(table_header_scheme) - offsetof(TableHeaderScheme, is_protected);
  const size_t count = fread(&table_header_scheme, sizeof(table_header_scheme), 1, storage);

  if (count != 1) {
    app.error.message = STASH_MSG_FILE_CORRUPTED;
    app.error.code = EX_IOERR;

    fclose(storage);

    return false;
  }

  const uint32_t crc = crc32(&table_header_scheme.is_protected, size);

  if (table_header_scheme.CRC32 != crc) {
    app.error.message = STASH_MSG_HEADER_CORRUPTED;
    app.error.code = EX_IOERR;

    fclose(storage);

    return false;
  }

  const int key_length = table_header_scheme.key_length;
  const int value_length = table_header_scheme.value_length;

  if (strlen(key) > key_length) {
    app.error.message = STASH_MSG_KEY_LENGTH_EXCEEDED;
    app.error.code = EX_USAGE;

    fclose(storage);

    return false;
  }

  if (strlen(value) > value_length) {
    app.error.message = STASH_MSG_VALUE_LENGTH_EXCEEDED;
    app.error.code = EX_USAGE;

    fclose(storage);

    return false;
  }

  fclose(storage);

  return true;
}

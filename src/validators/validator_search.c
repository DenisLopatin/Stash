#include "validator_search.h"

#include <regex.h>
#include <string.h>
#include <sysexits.h>

#include "crc32.h"
#include "data/storage.h"
#include "validator_messages.h"

bool validator_search(const int argc, const char * const argv[], Routing * const routing, const App * const app) {
  if (argc != 2) {
    routing->message = STASH_MSG_INCORRECT_ARGC;
    routing->code = EX_USAGE;

    return false;
  }

  constexpr int max_table_name = 255;

  const char * const key_or_value = argv[0];
  const char * const pattern = argv[1];
  char table[max_table_name];
  regex_t regex;

  const int status = regcomp(&regex, pattern, REG_EXTENDED | REG_NOSUB);

  if (status != 0) {
    routing->message = STASH_VALIDATOR_MSG_SEARCH_REGEX_INVALID;
    routing->code = EX_USAGE;

    regfree(&regex);

    return false;
  }

  const char * const current_table = app->ini.tables_current;

  snprintf(table, max_table_name, "%s/%s.db", app->location.storage, current_table);

  FILE * storage = fopen(table, "rb");

  if (storage == nullptr) {
    routing->message = STASH_MSG_CANT_OPEN_TABLE;
    routing->code = EX_IOERR;

    return false;
  }

  TableHeaderScheme table_header_scheme;

  constexpr int size = sizeof(table_header_scheme) - offsetof(TableHeaderScheme, is_protected);
  const size_t count = fread(&table_header_scheme, sizeof(table_header_scheme), 1, storage);

  if (count != 1) {
    routing->message = STASH_MSG_FILE_CORRUPTED;
    routing->code = EX_IOERR;

    fclose(storage);

    return false;
  }

  const uint32_t crc = crc32(&table_header_scheme.is_protected, size);

  if (table_header_scheme.CRC32 != crc) {
    routing->message = STASH_MSG_HEADER_CORRUPTED;
    routing->code = EX_IOERR;

    fclose(storage);

    return false;
  }

  const int key_length = table_header_scheme.key_length;
  const int value_length = table_header_scheme.value_length;
  const int length = key_length > value_length ? key_length : value_length;

  if (strlen(key_or_value) > length || strlen(pattern) > length) {
    routing->message = STASH_MSG_SEARCH_LENGTH_EXCEEDED;
    routing->code = EX_USAGE;

    fclose(storage);

    return false;
  }

  fclose(storage);

  return true;
}

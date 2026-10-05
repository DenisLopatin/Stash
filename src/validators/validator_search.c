#include "validator_search.h"

#include <iniparser.h>
#include <regex.h>
#include <string.h>
#include <sysexits.h>

#include "crc32.h"
#include "data/storage.h"

bool validator_search(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc != 2) {
    routing->message = "Incorrect number of arguments passed for the command.";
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
    routing->message = "The regular expression is not valid.";
    routing->code = EX_USAGE;

    regfree(&regex);

    return false;
  }

  dictionary * const ini = iniparser_load(app.location.config);

  if (ini == nullptr) {
    routing->message = "The ini file is not found, check the path `/.config/stash/stash.ini`.";
    routing->code = EX_USAGE;

    return false;
  }

  const char * const current_table = iniparser_getstring(ini, "tables::current", "main");

  snprintf(table, max_table_name, "%s/%s.db", app.location.storage, current_table);

  FILE * storage = fopen(table, "rb");

  if (storage == nullptr) {
    routing->message = "Can't open the table file";
    routing->code = EX_IOERR;

    iniparser_freedict(ini);

    return false;
  }

  TableHeaderScheme table_header_scheme;

  constexpr int size = sizeof(table_header_scheme) - offsetof(TableHeaderScheme, is_protected);
  const size_t count = fread(&table_header_scheme, sizeof(table_header_scheme), 1, storage);

  if (count != 1) {
    routing->message = "The file may have been corrupted.";
    routing->code = EX_IOERR;

    fclose(storage);
    iniparser_freedict(ini);

    return false;
  }

  const uint32_t crc = crc32(&table_header_scheme.is_protected, size);

  if (table_header_scheme.CRC32 != crc) {
    routing->message = "The table header has been corrupted, migrate the data to another table.";
    routing->code = EX_IOERR;

    fclose(storage);
    iniparser_freedict(ini);

    return false;
  }

  const int key_length = table_header_scheme.key_length;
  const int value_length = table_header_scheme.value_length;
  const int length = key_length > value_length ? key_length : value_length;

  if (strlen(key_or_value) > length || strlen(pattern) > length) {
    routing->message = "The maximum length for this table has been exceeded.";
    routing->code = EX_USAGE;

    fclose(storage);
    iniparser_freedict(ini);

    return false;
  }

  fclose(storage);
  iniparser_freedict(ini);

  return true;
}

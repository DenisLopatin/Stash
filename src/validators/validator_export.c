#include "validator_export.h"

#include <dirent.h>
#include <string.h>
#include <sysexits.h>

bool validator_export(const int argc, const char * const argv[], Routing * const routing, const App app) {
  if (argc != 4) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  constexpr int max_table_name = 255;

  const char * const export_table = argv[1];
  const char * const export_path = argv[2];
  const char * const export_ext = argv[3];
  char table[max_table_name];

  DIR * path = opendir(export_path);

  if (path == nullptr) {
    routing->message = "Export directory is not exists.";
    routing->code = EX_USAGE;

    return false;
  }

  if (strcmp(export_ext, "--tar") != 0 && strcmp(export_ext, "--json") != 0) {
    routing->message = "Incorrect extension, available: --tar, --json.";
    routing->code = EX_USAGE;

    return false;
  }

  snprintf(table, max_table_name, "%s/%s.db", app.location.storage, export_table);

  FILE * storage = fopen(table, "r");

  if (storage == nullptr) {
    routing->message = "Can't open the table file";
    routing->code = EX_IOERR;

    return false;
  }

  fclose(storage);
  closedir(path);

  return true;
}

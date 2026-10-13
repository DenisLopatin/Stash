#include "cmd_get.h"

#include <fcntl.h>
#include <sys/stat.h>
#include <sysexits.h>
#include <unistd.h>

#include "data/storage.h"

int cmd_get(const int argc [[maybe_unused]], const char * const argv[], App * const app) {
  const char * const value = argv[1];

  constexpr int max_table_name = 255;
  char table[max_table_name];

  const char * const current_table = app->ini.tables_current;
  snprintf(table, max_table_name, "%s/%s.db", app->location.storage, current_table);

  TableHeaderScheme table_header_scheme;
  const int fd = open(table, O_APPEND);
  read(fd, &table_header_scheme, sizeof(table_header_scheme));

  const int value_length = table_header_scheme.value_length;

  if (value_length == 0 || value_length == 40) {
    Table64Scheme table64_scheme;
    constexpr long row = 64;

    struct stat file_info;
    fstat(fd, &file_info);

    long size = file_info.st_size - row;

    while (size > 0) {
      pread(fd, &table64_scheme, row, size);



      size -= row;
    }
  }

  if (value_length == 64) {
    int row = 128;
  }

  if (value_length == 192) {
    int row = 256;
  }

  return EX_OK;
}

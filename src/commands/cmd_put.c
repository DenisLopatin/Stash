#include "cmd_put.h"

#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <sysexits.h>
#include <unistd.h>

#include "command_messages.h"
#include "crc32.h"
#include "data/storage.h"

int cmd_put([[maybe_unused]] const int argc, const char * const argv[], App app) {
  constexpr int max_table_name = 255;
  char table[max_table_name];

  const char * const current_table = app.ini.tables_current;
  snprintf(table, max_table_name, "%s/%s.db", app.location.storage, current_table);

  TableHeaderScheme table_header_scheme = {};
  const int fd = open(table, O_RDWR | O_APPEND);
  read(fd, &table_header_scheme, sizeof(table_header_scheme));

  const int value_length = table_header_scheme.value_length;

  if (value_length == 0) {
    TableScheme table_scheme = {};
    const char * key = argv[1];
    const size_t key_len = strlen(key);

    table_scheme.status = 1;
    table_scheme.reserved = 0;
    table_scheme.k_len = key_len;
    table_scheme.v_len = 0;
    memcpy(table_scheme.key, key, key_len);
    memcpy(table_scheme.value, "", 0);

    constexpr int size = sizeof(table_scheme) - offsetof(TableScheme, status);
    const uint32_t crc = crc32(&table_scheme.status, size);
    table_scheme.CRC32 = crc;

    if (write(fd, &table_scheme, sizeof(table_scheme)) == -1) {
      app.error.message = STASH_COMMAND_MSG_PUT_WRITE_FAILED;
      app.error.code = EX_IOERR;

      return EX_IOERR;
    }

    return EX_OK;
  }

  if (value_length == 40) {
    int row = 128;
  }

  if (value_length == 64) {
    int row = 128;
  }

  if (value_length == 192) {
    int row = 256;
  }

  return EX_OK;
}

#include "cmd_put.h"

#include <assert.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <sysexits.h>
#include <unistd.h>

#include "command_messages.h"
#include "crc32.h"
#include "data/storage.h"

int cmd_put([[maybe_unused]] const int argc, const char * const argv[], App app) {
  char table[PATH_MAX];

  const char * const current_table = app.ini.tables_current;
  const int characters = snprintf(table, PATH_MAX, "%s/%s.db", app.location.storage, current_table);

  assert(characters <= PATH_MAX && characters >= 0);

  TableHeaderScheme table_header_scheme = {};
  const int fd = open(table, O_RDWR | O_APPEND);
  read(fd, &table_header_scheme, sizeof(table_header_scheme));

  const int value_length = table_header_scheme.value_length;

  void * record_ptr = nullptr;

  if (value_length == 0) {
    TableScheme table_scheme = {};

    const char * key = argv[1];
    const size_t key_len = strlen(key);

    table_scheme.status = 1;
    table_scheme.reserved = 0;
    table_scheme.key_length = key_len;
    table_scheme.value_length = 0;
    memcpy(table_scheme.key, key, key_len);
    memcpy(table_scheme.value, "", 0);

    constexpr int size = sizeof(table_scheme) - offsetof(TableScheme, status);
    const uint32_t crc = crc32(&table_scheme.status, size);
    table_scheme.CRC32 = crc;

    record_ptr = &table_scheme;

    goto commit_record;
  }

  if (value_length == 40) {
    Table64Scheme table64_scheme = {};

    const char * key = argv[1];
    const size_t key_len = strlen(key);

    table64_scheme.status = 1;
    table64_scheme.reserved = 0;
    table64_scheme.key_length = key_len;
    table64_scheme.value_length = 0;
    memcpy(table64_scheme.key, key, key_len);
    memcpy(table64_scheme.value, "", 0);

    constexpr int size = sizeof(table64_scheme) - offsetof(Table64Scheme, status);
    const uint32_t crc = crc32(&table64_scheme.status, size);
    table64_scheme.CRC32 = crc;

    record_ptr = &table64_scheme;

    goto commit_record;
  }

  if (value_length == 64) {
    Table128Scheme table128_scheme = {};

    const char * key = argv[1];
    const size_t key_len = strlen(key);

    table128_scheme.status = 1;
    table128_scheme.reserved = 0;
    table128_scheme.key_length = key_len;
    table128_scheme.value_length = 0;
    memcpy(table128_scheme.key, key, key_len);
    memcpy(table128_scheme.value, "", 0);

    constexpr int size = sizeof(table128_scheme) - offsetof(Table128Scheme, status);
    const uint32_t crc = crc32(&table128_scheme.status, size);
    table128_scheme.CRC32 = crc;

    record_ptr = &table128_scheme;

    goto commit_record;
  }

  if (value_length == 192) {
    Table256Scheme table256_scheme = {};

    const char * key = argv[1];
    const size_t key_len = strlen(key);

    table256_scheme.status = 1;
    table256_scheme.reserved = 0;
    table256_scheme.key_length = key_len;
    table256_scheme.value_length = 0;
    memcpy(table256_scheme.key, key, key_len);
    memcpy(table256_scheme.value, "", 0);

    constexpr int size = sizeof(table256_scheme) - offsetof(Table256Scheme, status);
    const uint32_t crc = crc32(&table256_scheme.status, size);
    table256_scheme.CRC32 = crc;

    record_ptr = &table256_scheme;
  }

commit_record:
  if (write(fd, record_ptr, sizeof(record_ptr)) == -1) {
    app.error.message = STASH_COMMAND_MSG_PUT_WRITE_FAILED;
    app.error.code = EX_IOERR;

    return EX_IOERR;
  }

  return EX_OK;
}

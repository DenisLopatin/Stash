#include "cmd_get.h"

#include <assert.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <sysexits.h>
#include <unistd.h>

#include "command_messages.h"
#include "data/storage.h"

int cmd_get(const int argc [[maybe_unused]], const char * const argv[], App app) {
  const char * const key = argv[1];

  char table[PATH_MAX];

  const char * const current_table = app.ini.tables_current;
  const int characters = snprintf(table, PATH_MAX, "%s/%s.db", app.location.storage, current_table);

  assert(characters <= PATH_MAX && characters >= 0);

  TableHeaderScheme table_header_scheme = {};
  const int fd = open(table, O_RDONLY);
  read(fd, &table_header_scheme, sizeof(table_header_scheme));

  const int key_length = table_header_scheme.key_length;
  const int value_length = table_header_scheme.value_length;

  void * record_ptr = nullptr;
  TableScheme table_scheme = {};
  Table64Scheme table64_scheme = {};
  Table128Scheme table128_scheme = {};
  Table256Scheme table256_scheme = {};

  struct stat st;
  if (fstat(fd, &st) == -1) {
    app.error.message = STASH_COMMAND_MSG_GET_READ_FAILED;
    app.error.code = EX_IOERR;

    return EX_IOERR;
  }

  long size = st.st_size;
  size_t offset = sizeof(TableHeaderScheme);

  if (value_length == 0) {
    while (size > offset) {
      if (pread(fd, &table_scheme, sizeof(TableScheme), size - (long)sizeof(TableScheme)) == -1) {
        app.error.message = STASH_COMMAND_MSG_GET_READ_FAILED;
        app.error.code = EX_IOERR;

        return EX_IOERR;
      }

      const size_t search_len = strlen(table_scheme.value);

      if (table_scheme.key_length == search_len) {
        if (memcmp(table_scheme.key, key, search_len) == 0) {
          printf("%s\n", (char *)table_scheme.key);

          return EX_OK;
        }
      }

      size -= (long)sizeof(TableScheme);
    }
  }

  if (value_length == 40) {
    while (size > offset) {
      if (pread(fd, &table64_scheme, sizeof(Table64Scheme), size - (long)sizeof(Table64Scheme)) == -1) {
        app.error.message = STASH_COMMAND_MSG_GET_READ_FAILED;
        app.error.code = EX_IOERR;

        return EX_IOERR;
      }

      const size_t search_len = strlen(key);

      if (table64_scheme.key_length == search_len) {
        if (memcmp(table64_scheme.key, key, search_len) == 0) {
          printf("%s\n", (char *)table64_scheme.key);

          return EX_OK;
        }
      }

      size -= (long)sizeof(Table64Scheme);
    }
  }

  if (value_length == 64) {
    while (size > offset) {
      if (pread(fd, &table128_scheme, sizeof(Table128Scheme), size - (long)sizeof(Table128Scheme)) == -1) {
        app.error.message = STASH_COMMAND_MSG_GET_READ_FAILED;
        app.error.code = EX_IOERR;

        return EX_IOERR;
      }

      const size_t search_len = strlen(key);

      if (table128_scheme.key_length == search_len) {
        if (memcmp(table128_scheme.key, key, search_len) == 0) {
          printf("%s\n", (char *)table128_scheme.key);

          return EX_OK;
        }
      }

      size -= (long)sizeof(Table128Scheme);
    }
  }

  if (value_length == 192) {
    while (size > offset) {
      if (pread(fd, &table256_scheme, sizeof(Table256Scheme), size - (long)sizeof(Table256Scheme)) == -1) {
        app.error.message = STASH_COMMAND_MSG_GET_READ_FAILED;
        app.error.code = EX_IOERR;

        return EX_IOERR;
      }

      const size_t search_len = strlen(key);

      if (table256_scheme.key_length == search_len) {
        if (memcmp(table256_scheme.key, key, search_len) == 0) {
          printf("%s\n", (char *)table256_scheme.key);

          return EX_OK;
        }
      }

      size -= (long)sizeof(Table256Scheme);
    }
  }

  puts("Key not found");

  return EX_OK;
}

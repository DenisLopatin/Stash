#include "producer_logging.h"

#include <stdio.h>
#include <sysexits.h>

#include "file.h"

int producer_logging(const char * const path, char ** error) {
  FILE * const is_log_exists = file(path, "r", error);

  if (is_log_exists == nullptr) {
    FILE * const log_file = file(path, "a+", error);

    if (log_file == nullptr) {
      return EX_IOERR;
    }

    fclose(log_file);

    return EX_OK;
  }

  fclose(is_log_exists);

  return EX_OK;
}

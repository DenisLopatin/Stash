#include "producer_logging.h"

#include <stdio.h>
#include <sysexits.h>

int producer_logging(const char * const path, char ** error) {
  FILE * const is_log_exists = fopen(path, "r");

  if (is_log_exists == nullptr) {
    FILE * const log_file = fopen(path, "a+");

    if (log_file == nullptr) {
      *error = "Error when creating the logging file.";

      return EX_IOERR;
    }

    fclose(log_file);

    return EX_OK;
  }

  fclose(is_log_exists);

  return EX_OK;
}

#include "producer/infrastructure/producer_history.h"

#include <stdio.h>
#include <sysexits.h>

#include "file.h"

int producer_history(const char * const path, char ** error) {
  FILE * const is_history_exists = file(path, "r", error);

  if (is_history_exists == nullptr) {
    FILE * const history_file = file(path, "a+", error);

    if (history_file == nullptr) {
      return EX_IOERR;
    }

    fclose(history_file);

    return EX_OK;
  }

  fclose(is_history_exists);

  return EX_OK;
}

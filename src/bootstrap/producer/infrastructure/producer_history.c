#include "producer/infrastructure/producer_history.h"

#include <stdio.h>
#include <sysexits.h>

int producer_history(const char * const path, char ** error) {
  FILE * const is_history_exists = fopen(path, "r");

  if (is_history_exists == nullptr) {
    FILE * const history_file = fopen(path, "a+");

    if (history_file == nullptr) {
      *error = "Error when creating the history file.";

      return EX_IOERR;
    }

    fclose(history_file);

    return EX_OK;
  }

  fclose(is_history_exists);

  return EX_OK;
}

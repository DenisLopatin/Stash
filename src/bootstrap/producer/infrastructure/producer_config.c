#include "producer/infrastructure/producer_config.h"

#include <stdio.h>
#include <string.h>
#include <sysexits.h>

#include "data/config.h"

int producer_config(const char * const path, char ** error) {
  FILE * const is_config_exists = fopen(path, "r");

  if (is_config_exists == nullptr) {
    FILE * const config_file = fopen(path, "a+");

    if (config_file == nullptr) {
      *error = "Error when creating the configuration file.";

      return EX_IOERR;
    }

    fwrite(config, strlen(config), 1, config_file);
    fclose(config_file);

    return EX_OK;
  }

  fclose(is_config_exists);

  return EX_OK;
}

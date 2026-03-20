#include <stdio.h>
#include <string.h>
#include <sysexits.h>

#include "config_creator.h"
#include "file.h"
#include "config.h"

int config_creator(const char * const path, char ** error) {
  FILE * const is_config_exists = file(path, "r", error);

  if (is_config_exists == nullptr) {
    FILE * const config_file = file(path, "a+", error);

    if (config_file == nullptr) {
      return EX_IOERR;
    }

    fwrite(config, strlen(config), 1, config_file);
    fclose(config_file);

    return EX_OK;
  }

  fclose(is_config_exists);

  return EX_OK;
}

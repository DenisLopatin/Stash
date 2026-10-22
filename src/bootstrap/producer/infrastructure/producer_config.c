#include "producer/infrastructure/producer_config.h"

#include <errno.h>
#include <linux/limits.h>
#include <stdio.h>
#include <string.h>
#include <sysexits.h>

#include "data/config.h"
#include "dirr.h"

int producer_config(const char * const path, char ** error) {
  FILE * const is_config_exists = fopen(path, "r");

  if (is_config_exists == nullptr) {
    char path_to_dir[PATH_MAX];
    const char * const filename = "stash.ini";
    const size_t dir_length = strlen(path) - strlen(filename);

    memcpy(path_to_dir, path, dir_length);
    path_to_dir[dir_length] = '\0';

    if (!dirr(path_to_dir, 0700)) {
      if (errno != EEXIST) {
        *error = "Error when creating the stash configuration folder.";

        return EX_IOERR;
      }
    }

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

#include "producer_root.h"

#include <asm-generic/errno-base.h>
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <sysexits.h>

#include "dirr.h"

int producer_root(const char * path, char ** error) {
  DIR * is_root_dir_exists = opendir(path);

  if (is_root_dir_exists == nullptr) {
    if (!dirr(path, 0700)) {
      if (errno != EEXIST) {
        *error = "Error when creating the '.local/share/stash' root folder.";

        return EX_IOERR;
      }
    }
  }
  
  closedir(is_root_dir_exists);

  return EX_OK;
}

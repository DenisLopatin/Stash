#include "producer_root.h"

#include <sysexits.h>
#include <dirent.h>
#include <sys/stat.h>

int producer_root(const char * path, char ** error) {
  if (opendir(path) == nullptr) {
    if (mkdir(path, 0755) != 0) {
      *error = "Can't create 'stash' root folder.";

      return EX_IOERR;
    }
  }

  return EX_OK;
}

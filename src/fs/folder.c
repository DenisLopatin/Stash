#include "folder.h"
#include <stdio.h>
#include <sysexits.h>
#include <stdlib.h>

DIR * folder(const char * directory) {
  DIR * stream = opendir(directory);

  if (stream == nullptr) {
    printf("Cannot open file %s", directory);

    exit(EX_IOERR);
  }

  return stream;
}

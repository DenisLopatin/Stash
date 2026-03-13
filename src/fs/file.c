#include <stdlib.h>
#include <sysexits.h>

#include "file.h"

FILE * file(const char * filename, const char * modes) {
  FILE * stream = fopen(filename, modes);

  if (stream == nullptr) {
    printf("Cannot open file %s", filename);

    fclose(stream);
    exit(EX_IOERR);
  }

  return stream;
}

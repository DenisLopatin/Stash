#include "file.h"

#include <stdlib.h>
#include <string.h>
#include <sysexits.h>

FILE * file(const char * filename, const char * modes, char ** error) {
  FILE * stream = fopen(filename, modes);

  if (stream == nullptr) {
    *error = strcat("Cannot open file", filename);

    fclose(stream);
    return nullptr;
  }

  return stream;
}

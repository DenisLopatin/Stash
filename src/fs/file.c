#include "file.h"

#include "concatenate.h"

FILE * file(const char * filename, const char * modes, char ** error) {
  FILE * stream = fopen(filename, modes);

  if (stream == nullptr) {
    *error = concatenate(2, error, "Cannot open file:", filename);

    return nullptr;
  }

  return stream;
}

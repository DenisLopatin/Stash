#include "folder.h"

#include "concatenate.h"

DIR * folder(const char * directory, char ** error) {
  DIR * stream = opendir(directory);

  if (stream == nullptr) {
    *error = concatenate(2, error, "Cannot open file:", directory);

    return nullptr;
  }

  return stream;
}

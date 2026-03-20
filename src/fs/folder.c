#include "folder.h"

#include <string.h>

DIR * folder(const char * directory, char ** error) {
  DIR * stream = opendir(directory);

  if (stream == nullptr) {
    *error = strcat("Cannot open file", directory);

    return nullptr;
  }

  return stream;
}

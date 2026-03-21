#include "folder.h"

#include "concatenate.h"

DIR * folder(const char * directory, char ** error) {
  DIR * stream = opendir(directory);

  if (stream == nullptr) {
    *error = concatenate(error, "Cannot open file:", directory, nullptr);

    return nullptr;
  }

  return stream;
}

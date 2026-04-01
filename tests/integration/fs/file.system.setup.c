#include <stdio.h>
#include <sys/stat.h>
#include <sysexits.h>

#include "file.system.spec.h"

int file_system_setup(void ** state) {
  static Locations location = {.filename = "file.txt", .folder = "folder"};

  FILE * file = fopen(location.filename, "w");
  const int code = mkdir(location.folder, 0755);

  if (file == nullptr || code == -1) {
    return EX_IOERR;
  }

  fclose(file);

  *state = (void *)&location;

  return EX_OK;
}

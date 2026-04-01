#include <dirent.h>
#include <stdio.h>
#include <sysexits.h>
#include <unistd.h>

#include "file.system.spec.h"

int file_system_teardown(void ** state) {
  const Locations * location = *state;

  FILE * file = fopen(location->filename, "r");
  DIR * folder = opendir(location->folder);

  if (file == nullptr || folder == nullptr) {
    return EX_OSFILE;
  }

  fclose(file);
  unlink(location->filename);

  closedir(folder);
  rmdir(location->folder);

  return EX_OK;
}

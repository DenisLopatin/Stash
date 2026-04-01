#include "creator/infrastructure/storage_creator.h"

#include <dirent.h>
#include <sys/stat.h>
#include <sysexits.h>

#include "folder.h"

int storage_creator(const char * const path, char ** error) {
  DIR * is_tables_dir_exists = folder(path, error);

  if (is_tables_dir_exists == nullptr) {
    const int status = mkdir(path, 0755);

    if (status == -1) {
      *error = "The standard configuration path `/.local/share/` not exists";

      return EX_IOERR;
    }

    return EX_OK;
  }

  closedir(is_tables_dir_exists);

  return EX_OK;
}

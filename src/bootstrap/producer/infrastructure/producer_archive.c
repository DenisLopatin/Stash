#include "producer_archive.h"

#include <dirent.h>
#include <sys/stat.h>
#include <sysexits.h>

int producer_archive(const char * const path, char ** error) {
  DIR * is_archive_dir_exists = opendir(path);

  if (is_archive_dir_exists == nullptr) {
    const int status = mkdir(path, 0755);

    if (status == -1) {
      *error = "The standard configuration path `/.local/share/` not exists";

      return EX_IOERR;
    }

    return EX_OK;
  }

  closedir(is_archive_dir_exists);

  return EX_OK;
}

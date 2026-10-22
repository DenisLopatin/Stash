#include "dirr.h"

#include <dirent.h>
#include <errno.h>
#include <linux/limits.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

bool dirr(const char * path, const int mode) {
  if (path == nullptr || path[0] == '\0') {
    errno = EINVAL;

    return false;
  }

  const size_t length = strlen(path);

  if (length >= PATH_MAX) {
    errno = ENAMETOOLONG;

    return false;
  }

  char buffer[PATH_MAX];
  memcpy(buffer, path, length + 1);

  for (char * cursor = buffer + 1;; cursor++) {
    const char current = *cursor;

    if (current != '/' && current != '\0') {
      continue;
    }

    if (cursor[-1] != '/') {
      *cursor = '\0';

      if (mkdir(buffer, mode) != 0) {
        if (errno != EEXIST) {
          return false;
        }

        struct stat st;

        if (stat(buffer, &st) != 0) {
          return false;
        }

        if (!S_ISDIR(st.st_mode)) {
          errno = ENOTDIR;

          return false;
        }
      }

      *cursor = current;
    }

    if (current == '\0') {
      return true;
    }
  }
}

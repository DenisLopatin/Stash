#include "measure.h"

#include <linux/limits.h>
#include <stdarg.h>
#include <string.h>

bool measure(const size_t count, ...) {
  va_list args = {};
  va_start(args);

  for (size_t i = 0; i < count; i++) {
    const char * const string = va_arg(args, char *);

    if (string == nullptr || strlen(string) >= PATH_MAX) {
      va_end(args);

      return false;
    }
  }

  va_end(args);

  return true;
}

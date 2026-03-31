#include "nullable.h"

#include <stdarg.h>

bool nullable(const size_t count, ...) {
  va_list args;
  va_start(args);

  for (size_t i = 0; i < count; i++) {
    if (va_arg(args, void*) == nullptr) {
      va_end(args);

      return true;
    }
  }

  va_end(args);
  return false;
}

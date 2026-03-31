#include "repayment.h"

#include <stdarg.h>
#include <stdlib.h>

void repayment(void ** pointer, ...) {
  va_list args;
  va_start(args);

  for (void ** ptr = pointer; ptr != nullptr; ptr = va_arg(args, void **)) {
    free(*ptr);

    *ptr = nullptr;
  }

  va_end(args);
}

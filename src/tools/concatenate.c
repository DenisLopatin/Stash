#include "concatenate.h"

#include <string.h>

#include <stdarg.h>
#include "distribute.h"

char * concatenate(const size_t parameters, ...) {
  constexpr size_t null_terminator = 1;
  size_t required_bytes = 0;

  va_list factor;
  va_start(factor, parameters);

  for (int i = 0; i < parameters; i++) {
    required_bytes += strlen(va_arg(factor, char*));
  }

  va_end(factor);

  va_start(factor, parameters);

  char * result = distribute(required_bytes + null_terminator, sizeof(*result));

  for (int i = 0; i < parameters; i++) {
    strcat(result, va_arg(factor, char*));
  }

  va_end(factor);

  return result;
}

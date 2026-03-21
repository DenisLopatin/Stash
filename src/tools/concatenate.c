#include "concatenate.h"

#include <string.h>

#include <stdarg.h>
#include "distribute.h"

char * concatenate(char ** error, ...) {
  constexpr size_t null_terminator = 1;
  constexpr size_t space = 1;
  size_t required_bytes = 0;

  va_list factor;
  va_start(factor, parameters);

  for (const char * ptr = va_arg(factor, char*); ptr != nullptr; ptr = va_arg(factor, char*)) {
    const size_t length = strlen(ptr);

    if (length == 0) {
      continue;
    }

    required_bytes += length + space;
  }

  required_bytes -= required_bytes > 0 ? space : 0;

  va_end(factor);

  va_start(factor, parameters);

  char * result = distribute(required_bytes + null_terminator, sizeof(*result), error);

  if (result == nullptr) {
    return nullptr;
  }

  char * pointer = result;

  for (const char * ptr = va_arg(factor, char*); ptr != nullptr; ptr = va_arg(factor, char*)) {
    const size_t length = strlen(ptr);

    if (length == 0) {
      continue;
    }

    memcpy(pointer, ptr, length);

    pointer[length] = ' ';
    pointer += length + space;
  }

  result[required_bytes] = '\0';

  va_end(factor);

  return result;
}

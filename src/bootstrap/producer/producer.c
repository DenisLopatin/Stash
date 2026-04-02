#include "producer.h"

#include <stddef.h>
#include <sysexits.h>

int producer(const maker * makers, const char * resources[], char ** error) {
  for (maker builder = *makers; builder != nullptr; builder = *++makers, ++resources) {
    const size_t code = builder(*resources, error);

    if (code != EX_OK) {
      return EX_IOERR;
    }
  }

  return EX_OK;
}

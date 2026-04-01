#include "creator.h"

#include <stddef.h>
#include <sysexits.h>

int creator(const maker * makers, const char * resources[], char ** error) {
  for (maker builder = makers[0]; builder != nullptr; builder = *makers++, resources++) {
    const size_t code = builder(*resources, error);

    if (code != EX_OK) {
      return EX_IOERR;
    }
  }

  return EX_OK;
}

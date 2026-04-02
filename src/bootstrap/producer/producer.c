#include "producer.h"

#include <sysexits.h>

int producer(const Bootstrapper bootstrapper[], char ** error) {
  for (Bootstrapper boot = *bootstrapper; boot.loader.builder != nullptr; boot = *++bootstrapper) {
    const int code = boot.loader.builder(boot.loader.resource, error);

    if (code != EX_OK) {
      return code;
    }
  }

  return EX_OK;
}

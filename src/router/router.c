#include "router.h"

#include <string.h>

#include "help.h"
#include "put.h"
#include "version.h"

void (*router(const int argc, const char * const argv[]))(int, const char * const *) {
  if (argc == 0) {
    return version;
  }

  constexpr int command_position = 0;
  const char * const command = argv[command_position];

  if (strcmp(command, "put") == 0) {
    return put;
  }

  return help;
}

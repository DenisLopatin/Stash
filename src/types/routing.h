#pragma once

#include <stdint.h>

#include "executor.h"

typedef struct {
  executor command;
  char * message;
  uint8_t code;
} Routing;

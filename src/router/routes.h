#pragma once

#include "executor.h"

typedef struct {
  const char * const route;
  executor executor;
} Routes;

extern const Routes routes[];
extern const int routes_size;

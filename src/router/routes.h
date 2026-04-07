#pragma once

#include "executor.h"
#include "validator.h"

typedef struct {
  const char * const route;
  executor executor;
  validator validator;
} Routes;

extern const Routes routes[];
extern const int routes_size;

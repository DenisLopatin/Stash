#pragma once

#include "maker.h"

typedef struct {
  maker builder;
  char * resource;
} Loader;

typedef struct {
  Loader loader;
} Bootstrapper;

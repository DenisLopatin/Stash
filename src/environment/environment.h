#pragma once

#include <stdio.h>

#include "location.h"

typedef struct {
  FILE * config;
  FILE * logging;
  FILE * history;
} Environment;

Environment environment(const char * home, Location locator, char ** error);

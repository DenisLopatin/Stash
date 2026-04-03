#pragma once

#include <stdio.h>

typedef struct {
  FILE * config;
  FILE * logging;
  FILE * history;
} Environment;

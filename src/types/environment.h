#pragma once

#include <dictionary.h>
#include <stdio.h>

typedef struct {
  FILE * config;
  FILE * logging;
  FILE * history;
  dictionary * ini;
} Environment;

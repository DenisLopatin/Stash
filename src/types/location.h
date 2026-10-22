#pragma once
#include <linux/limits.h>

typedef struct {
  char config[PATH_MAX];
  char app[PATH_MAX];
  char storage[PATH_MAX];
  char archive[PATH_MAX];
  char state[PATH_MAX];
} Location;

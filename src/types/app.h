#pragma once

#include "environment.h"
#include "error.h"
#include "location.h"
#include "ini.h"

typedef struct {
  Location location;
  Environment environment;
  Error error;
  Ini ini;
} App;

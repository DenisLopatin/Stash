#pragma once

#include "environment.h"
#include "error.h"
#include "ini.h"
#include "location.h"

typedef struct {
  Location location;
  Environment environment;
  Ini ini;
  Error error;
} App;

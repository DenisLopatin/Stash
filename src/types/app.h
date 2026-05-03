#pragma once

#include "environment.h"
#include "error.h"
#include "location.h"

typedef struct {
  Location location;
  Environment environment;
  Error error;
} App;

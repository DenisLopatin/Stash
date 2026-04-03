#pragma once

#include "environment.h"
#include "location.h"
#include "error.h"

typedef struct {
  Location location;
  Environment environment;
  Error error;
} App;

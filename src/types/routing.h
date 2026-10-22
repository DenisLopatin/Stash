#pragma once

#include "executor.h"
#include "validator.h"

typedef struct {
  executor command;
  validator validator;
} Routing;

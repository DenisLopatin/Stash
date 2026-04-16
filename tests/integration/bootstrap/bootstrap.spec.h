#pragma once

#include "environment.h"
#include "location.h"

typedef struct {
  Location location;
  Environment environment;
} TestData;

int bootstrap_setup(void ** state);
int bootstrap_teardown(void ** state);

void bootstrap_initialization_app_success(void ** state);

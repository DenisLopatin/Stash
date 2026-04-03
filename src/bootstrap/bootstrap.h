#pragma once

#include "environment.h"
#include "location.h"

int bootstrap(const char * home, Location location, Environment * environment, char ** error);

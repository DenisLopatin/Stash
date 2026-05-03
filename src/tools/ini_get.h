#pragma once

#include "app.h"

int ini_get(const char * section, const char * directive, const char ** out_value, App app);

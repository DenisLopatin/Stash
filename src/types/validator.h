#pragma once

#include "routing.h"

typedef bool (*validator)(int, const char * const[], Routing *, const App *);

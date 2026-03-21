#pragma once

#include "executor.h"

/**
 * Gets the name of the command entered by the user.
 *
 * @file ../../tests/unit/router/router.spec.h
 */
executor router(int argc, const char * const argv[], char ** error);

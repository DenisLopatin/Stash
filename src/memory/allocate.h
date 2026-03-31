#pragma once

#include "stddef.h"

/**
 * Returns a pointer to the allocated memory using malloc.
 */
void * allocate(size_t quantity, char ** error);

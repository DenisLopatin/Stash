#pragma once

#include "stddef.h"

/**
 * Returns a pointer to the allocated memory using calloc.
 */
void * distribute(size_t quantity, size_t bytes, char ** error);

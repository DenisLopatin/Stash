#pragma once

typedef struct {
  char * MemoryAllocateError;
  char * MemoryReallocateError;
} Errors;

extern const Errors errors;

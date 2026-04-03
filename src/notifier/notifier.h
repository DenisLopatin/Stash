#pragma once

typedef struct {
  char * MemoryAllocateError;
  char * MemoryReallocateError;
} Notifier;

extern const Notifier errors;

#pragma once

typedef struct {
  const char * const config;
  const char * const app;
  const char * const storage;
} Location;

extern const Location location;

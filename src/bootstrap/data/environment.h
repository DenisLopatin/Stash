#pragma once

typedef struct {
  const char * const config_path;
  const char * const app_path;
  const char * const app_storage_path;
} Environment;

extern const Environment env;

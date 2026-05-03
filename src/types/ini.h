#pragma once

#include <linux/limits.h>

typedef struct {
  char user_name[64];
  char history_enable[8];
  size_t history_max_commands;
  size_t database_max_tables;
  char tables_current[64];
  char tables_max_size[8];
  char location_config_path[PATH_MAX];
  char location_storage_path[PATH_MAX];
} Ini;

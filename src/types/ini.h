#pragma once

typedef struct {
  char * user_name;
  char * history_history;
  size_t history_max_commands;
  size_t database_max_tables;
  char * tables_current;
  char * tables_primary;
  char * tables_max_size;
  char * location_config_path;
  char * location_storage_path;
} Ini;

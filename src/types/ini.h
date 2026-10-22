#pragma once

typedef struct {
  char * user_name;
  char * history_status;
  size_t history_commands;
  size_t tables_quantity;
  size_t tables_limit;
  char * tables_current;
  char * tables_primary;
  char * tables_size;
  char * location_config;
  char * location_storage;
  char * location_state;
} Ini;

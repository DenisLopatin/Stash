#pragma once

#include <inttypes.h>

typedef struct {
  char * const message;
  uint8_t code;
} Info;

typedef struct {
  Info memory_allocate_error;
  Info memory_reallocate_error;

  Info validator_incorrect_arguments_count;
  Info validator_bad_permissions;
  Info validator_table_already_exists;
  Info validator_table_not_exists;
  Info validator_origin_table_not_exists;
  Info validator_destination_table_not_exists;
  Info validator_table_accessible_length;
  Info validator_path_accessible_length;
  Info validator_incorrect_argument;
} Notifier;

extern const Notifier notifier;

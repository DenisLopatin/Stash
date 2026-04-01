#pragma once

#include <stdint.h>

typedef struct [[gnu::packed]] {
  uint8_t status;
  uint32_t count;
  uint32_t k_len;
  uint32_t v_len;
} CustomTableScheme;

typedef struct [[gnu::packed]] {
  uint32_t v_len;
  uint32_t k_len;
  uint32_t count;
  uint8_t status;
} CustomTableReverseScheme;

typedef struct [[gnu::packed]] {
  uint32_t length;
  uint32_t active_records;
  uint32_t remove_records;
  float memory_usage;
  uint8_t is_system;
} SystemTableScheme;

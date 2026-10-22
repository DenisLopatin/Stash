#pragma once

#include <stdint.h>

typedef struct [[gnu::packed, gnu::aligned(16)]] {
  uint32_t CRC32;
  uint32_t reserved;
  uint8_t is_protected;
  uint8_t key_length;
  uint8_t value_length;
  uint8_t memory_usage;
  uint16_t active_records;
  uint16_t remove_records;
} TableHeaderScheme;

typedef struct [[gnu::packed, gnu::aligned(64)]] {
  uint32_t CRC32;
  uint8_t status;
  uint8_t reserved;
  uint8_t key_length;
  uint8_t value_length;
  uint8_t key[56];
  uint8_t value[0];
} TableScheme;

typedef struct [[gnu::packed, gnu::aligned(64)]] {
  uint32_t CRC32;
  uint8_t status;
  uint8_t reserved;
  uint8_t key_length;
  uint8_t value_length;
  uint8_t key[16];
  uint8_t value[40];
} Table64Scheme;

typedef struct [[gnu::packed, gnu::aligned(64)]] {
  uint32_t CRC32;
  uint8_t status;
  uint8_t reserved;
  uint8_t key_length;
  uint8_t value_length;
  uint8_t key[56];
  uint8_t value[64];
} Table128Scheme;

typedef struct [[gnu::packed, gnu::aligned(64)]] {
  uint32_t CRC32;
  uint8_t status;
  uint8_t reserved;
  uint8_t key_length;
  uint8_t value_length;
  uint8_t key[56];
  uint8_t value[192];
} Table256Scheme;

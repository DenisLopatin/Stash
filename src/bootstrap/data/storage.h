#pragma once

#include <stdint.h>

typedef struct [[gnu::packed, gnu::aligned(64)]] {
  uint32_t CRC32;
  uint8_t status;
  uint8_t reserved;
  uint8_t k_len;
  uint8_t v_len;
  uint8_t key[56];
  uint8_t value[0];
} CustomTableScheme;

typedef struct [[gnu::packed, gnu::aligned(64)]] {
  uint32_t CRC32;
  uint8_t status;
  uint8_t reserved;
  uint8_t k_len;
  uint8_t v_len;
  uint8_t key[16];
  uint8_t value[40];
} CustomTable64Scheme;

typedef struct [[gnu::packed, gnu::aligned(64)]] {
  uint32_t CRC32;
  uint8_t status;
  uint8_t reserved;
  uint8_t k_len;
  uint8_t v_len;
  uint8_t key[56];
  uint8_t value[64];
} CustomTable128Scheme;

typedef struct [[gnu::packed, gnu::aligned(64)]] {
  uint32_t CRC32;
  uint8_t status;
  uint8_t reserved;
  uint8_t k_len;
  uint8_t v_len;
  uint8_t key[56];
  uint8_t value[192];
} CustomTable256Scheme;

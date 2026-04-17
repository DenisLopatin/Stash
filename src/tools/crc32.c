#include "crc32.h"

uint32_t crc32(const uint8_t * buf, size_t len)
{
  uint_least32_t crc = 0xFFFFFFFF;

  while (len--) {
    crc = (crc >> 8) ^ CRC32Table[(crc ^ *buf++) & 0xFF];
  }

  return crc ^ 0xFFFFFFFF;
}

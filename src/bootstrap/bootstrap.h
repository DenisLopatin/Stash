#pragma once

#include <stdint.h>

int bootstrap();

constexpr char basic_configuration[200] =
    "[User]\n"
    "name=Guest\n\n"
    "[History]\n"
    "history=enable\n"
    "max_commands=500\n\n"
    "[Database]\n"
    "max_tables=10\n\n"
    "[Tables]\n"
    "max_size=10MiB\n\n"
    "[Location]\n"
    "config_path=/.config/stash/\n"
    "storage_path=/.local/share/stash/";

typedef struct [[gnu::packed]] {
  uint32_t length;
  uint32_t active_records;
  uint32_t remove_records;
  float memory_usage;
  uint8_t is_system;
  char table[4];
} Scheme;

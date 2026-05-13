#include <string.h>

#include "resursable.h"

bool resursable(const char * url) {
  constexpr int protocol_length = 7;
  constexpr int secure_protocol_length = 8;
  constexpr int min_first_level_domain_length = 2;
  constexpr int min_second_level_domain_length = 1;
  constexpr int min_url_length = protocol_length + min_second_level_domain_length + min_first_level_domain_length;

  if (url == nullptr) {
    return false;
  }

  const size_t url_length = strlen(url);

  if (url_length < min_url_length) {
    return false;
  }

  if (strncmp(url, "http://", protocol_length) != 0 && strncmp(url, "https://", secure_protocol_length) != 0) {
    return false;
  }

  const char * dot = strrchr(url, '.');

  if (dot == nullptr) {
    return false;
  }

  return true;
}

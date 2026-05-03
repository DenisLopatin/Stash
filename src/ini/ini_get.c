#include "../tools/ini_get.h"

#include <stdio.h>
#include <string.h>
#include <sysexits.h>

int ini_get(const char * const section, const char * const directive, const char ** out_value, App app) {
  constexpr size_t max_length = 64;
  char section_key[max_length];
  char directive_key[max_length];
  char ini_line[max_length];

  section_key[max_length - 1] = '\0';
  directive_key[max_length - 1] = '\0';
  ini_line[max_length - 1] = '\0';

  if (strlen(section) > max_length) {
    app.error.message = "The length of the section exceeds the maximum possible length.";
    app.error.code = EX_USAGE;

    return EX_USAGE;
  }

  const int section_length = snprintf(section_key, max_length, "[%s]", section);
  const int directive_length = snprintf(directive_key, max_length, "%s=", directive);

  if (section_length < 0 || directive_length < 0) {
    app.error.message = "An encoding error occurs";
    app.error.code = EX_USAGE;

    return EX_USAGE;
  }

  if (section_length > max_length) {
    app.error.message = "The length of the section exceeds the maximum possible length.";
    app.error.code = EX_USAGE;

    return EX_USAGE;
  }

  if (directive_length > max_length) {
    app.error.message = "The length of the directive exceeds the maximum possible length.";
    app.error.code = EX_USAGE;

    return EX_USAGE;
  }

  bool find = false;
  while (fgets(ini_line, max_length, app.environment.config) != nullptr) {
    if (*ini_line == '[' && find) {
      break;
    }

    if (strncmp(ini_line, section_key, sizeof(ini_line)) != 0) {
      continue;
    }

    find = true;

    if (strstr(ini_line, directive_key) != nullptr) {
      int idx = 0;
      bool start = false;
      char value[max_length];

      for (int i = 0; i < max_length; i++) {
        if (ini_line[i] == '\n') {
          memcpy(out_value, value, strlen(value));

          return EX_USAGE;
        }

        if (ini_line[i] == '=') {
          start = true;
        }

        if (start) {
          value[idx++] = ini_line[i];
        }
      }
    }
  }

  app.error.message = "The directive is not found";
  app.error.code = EX_USAGE;

  return EX_USAGE;
}

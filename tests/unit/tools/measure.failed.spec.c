#include "measure.h"

#include <cmocka.h>
#include <linux/limits.h>
#include <string.h>

void measure_failed([[maybe_unused]] void ** state) {
  constexpr size_t arguments_count = 3;
  const char * first_path = "/.local/share/stash/";
  const char * second_path = "/home/user/.local/share/stash/tables/";
  char long_path[PATH_MAX + 1];

  memset(long_path, 'a', PATH_MAX);
  long_path[PATH_MAX] = '\0';

  const bool result = measure(arguments_count, first_path, second_path, long_path);

  assert_false(result);
}

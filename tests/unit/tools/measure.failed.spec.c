#include "measure.h"

#include <cmocka.h>
#include <linux/limits.h>

void measure_success([[maybe_unused]] void ** state) {
  constexpr size_t arguments_count = 3;
  const char * first_path = "/.local/share/stash/";
  const char * second_path = "/home/user/.local/share/stash/tables/";
  const char * third_path = "/home/user/.local/share/stash/archive/";

  const bool result = measure(arguments_count, first_path, second_path, third_path);

  assert_false(result);
}

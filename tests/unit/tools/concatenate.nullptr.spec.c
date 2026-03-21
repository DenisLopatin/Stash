#include "concatenate.h"

#include <cmocka.h>

void concatenate_with_nullptr_success([[maybe_unused]] void ** state) {
  auto error = "";
  const char * const first = "Hi";
  const char * const second = nullptr;
  const char * const third = "Dan";

  const char * const result = concatenate(&error, first, second, third, nullptr);

  assert_string_equal(result, "Hi");
}

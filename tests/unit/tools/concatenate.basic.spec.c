#include "concatenate.h"

#include <cmocka.h>

void concatenate_two_string_success([[maybe_unused]] void ** state) {
  auto error = "";
  const char * const first = "Hello";
  const char * const second = "world";

  const char * const result = concatenate(&error, first, second, nullptr);

  assert_string_equal(result, "Hello world");
}

void concatenate_three_string_success([[maybe_unused]] void ** state) {
  auto error = "";
  const char * const first = "Hello";
  const char * const second = "world.";
  const char * const third = "Good luck";

  const char * const result = concatenate(&error, first, second, third, nullptr);

  assert_string_equal(result, "Hello world. Good luck");
}

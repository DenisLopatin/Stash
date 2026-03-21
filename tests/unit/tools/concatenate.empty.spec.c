#include <cmocka.h>

#include "concatenate.h"

void concatenate_empty_string_success([[maybe_unused]] void ** state) {
  auto error = "";
  const char * const first = "";
  const char * const second = "";

  const char * const result = concatenate(&error, first, second, nullptr);

  assert_string_equal(result, "");
}

void concatenate_with_empty_string_success([[maybe_unused]] void ** state) {
  auto error = "";
  const char * const first = "Hi";
  const char * const second = "";
  const char * const third = "Dan";

  const char * const result = concatenate(&error, first, second, third, nullptr);

  assert_string_equal(result, "Hi Dan");
}

void concatenate_trailing_empty_string_success([[maybe_unused]] void ** state) {
  auto error = "";
  const char * const first = "Hi";
  const char * const second = "Dan";
  const char * const third = "";

  const char * const result = concatenate(&error, first, second, third, nullptr);

  assert_string_equal(result, "Hi Dan");
}

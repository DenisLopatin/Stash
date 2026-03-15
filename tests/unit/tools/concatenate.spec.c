#include "concatenate.spec.h"

#include <cmocka.h>

#include "concatenate.h"

void concatenate_two_string_success([[maybe_unused]] void ** state) {
  const char * const first = "Hello";
  const char * const second = "world";

  const char * const result = concatenate(2, first, second);

  assert_string_equal(result, "Hello world");
}

void concatenate_three_string_success([[maybe_unused]] void ** state) {
  const char * const first = "Hello";
  const char * const second = "world";
  const char * const third = "!";

  const char * const result = concatenate(2, first, second, third);

  assert_string_equal(result, "Hello world!");
}

void concatenate_empty_string_success([[maybe_unused]] void ** state) {
  const char * const first = "";
  const char * const second = "";

  const char * const result = concatenate(2, first, second);

  assert_string_equal(result, "");
}

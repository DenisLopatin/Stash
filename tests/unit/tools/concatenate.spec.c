#include "concatenate.spec.h"

#include <cmocka.h>
#include <string.h>

#include "concatenate.h"

void concatenate_two_string_success([[maybe_unused]] void ** state) {
  const char * const first = "Hello";
  const char * const second = "world";

  const char * const result = concatenate(2, first, second);

  assert_string_equal(result, "Hello world");
}

void concatenate_three_string_success([[maybe_unused]] void ** state) {
  const char * const first = "Hello";
  const char * const second = "world.";
  const char * const third = "Good luck";

  const char * const result = concatenate(3, first, second, third);

  assert_string_equal(result, "Hello world. Good luck");
}

void concatenate_empty_string_success([[maybe_unused]] void ** state) {
  const char * const first = "";
  const char * const second = "";

  const char * const result = concatenate(2, first, second);

  assert_string_equal(result, "");
}

void concatenate_with_empty_string_success([[maybe_unused]] void ** state) {
  const char * const first = "Hi";
  const char * const second = "";
  const char * const third = "Dan";

  const char * const result = concatenate(3, first, second, third);

  assert_string_equal(result, "Hi Dan");
}

void concatenate_trailing_empty_string_success([[maybe_unused]] void ** state) {
  const char * const first = "Hi";
  const char * const second = "Dan";
  const char * const third = "";

  const char * const result = concatenate(3, first, second, third);

  assert_string_equal(result, "Hi Dan");
}

void concatenate_with_nullptr_success([[maybe_unused]] void ** state) {
  const char * const first = "Hi";
  const char * const second = nullptr;
  const char * const third = "Dan";

  const char * const result = concatenate(3, first, second, third);

  assert_string_equal(result, "Hi Dan");
}

void concatenate_allocate_success([[maybe_unused]] void ** state) {
  const char * const first = "Hi,";
  const char * const second = "how are";
  const char * const third = "you?";

  const char * const result = concatenate(3, first, second, third);

  assert_string_equal(result, "Hi, how are you?");
  assert_true(result[strlen("Hi, how are you?")] == '\0');
  assert_int_equal(strlen(result), strlen("Hi, how are you?"));
}

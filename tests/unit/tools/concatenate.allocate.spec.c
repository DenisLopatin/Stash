#include "concatenate.h"

#include <cmocka.h>
#include <string.h>

void concatenate_allocate_success([[maybe_unused]] void ** state) {
  auto error = "";
  const char * const first = "Hi,";
  const char * const second = "how are";
  const char * const third = "you?";

  const char * const result = concatenate(&error, first, second, third, nullptr);

  assert_string_equal(result, "Hi, how are you?");
  assert_true(result[strlen("Hi, how are you?")] == '\0');
  assert_int_equal(strlen(result), strlen("Hi, how are you?"));
}

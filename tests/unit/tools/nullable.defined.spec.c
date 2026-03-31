#include "nullable.h"

#include <cmocka.h>

void nullable_defined_success([[maybe_unused]] void ** state) {
  auto string = "Hellp world";
  constexpr int number = 10;
  char ** pointer = &string;

  const bool sut = nullable(3, string, &number, pointer);

  assert_false(sut);
}

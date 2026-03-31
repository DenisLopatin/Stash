#include "nullable.h"

#include <cmocka.h>

void nullable_nullptr_success([[maybe_unused]] void ** state) {
  const auto string = "Hellp world";
  constexpr int number = 10;
  void * pointer = nullptr;

  const bool sut = nullable(3, string, &number, pointer);

  assert_true(sut);
}

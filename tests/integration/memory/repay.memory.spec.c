#include "repay.h"

#include <cmocka.h>
#include <stdlib.h>

void repay_memory_success([[maybe_unused]] void ** state) {
  char * pointer = malloc(10 * sizeof(char));

  repay((void**) &pointer);

  assert_null(pointer);
}

void repay_memory_nullptr_success([[maybe_unused]] void ** state) {
  char * pointer = nullptr;

  repay((void**) pointer);

  assert_null(pointer);
}

void repay_memory_pointer_of_pointer_success([[maybe_unused]] void ** state) {
  char * pointer = nullptr;

  repay((void**) &pointer);

  assert_null(pointer);
}

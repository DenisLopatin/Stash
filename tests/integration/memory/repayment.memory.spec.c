#include "repayment.h"

#include <cmocka.h>
#include <stdlib.h>

void repayment_memory_success([[maybe_unused]] void ** state) {
  char * first = malloc(10 * sizeof(char));
  char * second = malloc(10 * sizeof(char));
  char * third = malloc(10 * sizeof(char));

  repayment((void **) &first, (void **) &second, (void **) &third, nullptr);

  assert_null(first);
  assert_null(second);
  assert_null(third);
}

void repayment_nullptr_memory_success([[maybe_unused]] void ** state) {
  char * first = malloc(10 * sizeof(char));
  char * second = nullptr;
  char * third = malloc(10 * sizeof(char));

  repayment((void **) &first, (void **) &second, (void **) &third, nullptr);

  assert_null(first);
  assert_null(second);
  assert_null(third);
}

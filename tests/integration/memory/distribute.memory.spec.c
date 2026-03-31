#include "distribute.h"

#include <cmocka.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "errors.h"

void distribute_memory_success([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr size_t size = 15;

  char * pointer = distribute(size, sizeof(char), &error);

  pointer[0] = 'D';
  pointer[1] = 'I';
  pointer[2] = 'S';
  pointer[3] = 'T';
  pointer[4] = 'R';
  pointer[5] = 'I';
  pointer[6] = 'B';
  pointer[7] = 'U';
  pointer[8] = 'T';
  pointer[9] = 'E';
  pointer[10] = '\0';

  assert_non_null(pointer);
  assert_string_equal(error, "");
  assert_int_equal(strlen(pointer), 10);

  free(pointer);
}

void distribute_memory_failed([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr unsigned long long size = 1024 * 1024 * 1024;

  char * pointer = distribute(size, sizeof(char), &error);

  assert_null(pointer);
  assert_string_equal(error, errors.MemoryAllocateError);
}

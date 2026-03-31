#include "allocate.h"

#include <cmocka.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "errors.h"

void allocate_memory_success([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr size_t size = 10;

  char * pointer = allocate(size * sizeof(char), &error);

  pointer[0] = 'A';
  pointer[1] = 'L';
  pointer[2] = 'L';
  pointer[3] = 'O';
  pointer[4] = 'C';
  pointer[5] = 'A';
  pointer[6] = 'T';
  pointer[7] = 'E';
  pointer[8] = '\0';

  assert_non_null(pointer);
  assert_string_equal(error, "");
  assert_int_equal(strlen(pointer), 8);

  free(pointer);
}

void allocate_memory_failed([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr unsigned long long size = 1024 * 1024 * 1024;

  char * pointer = allocate(size * sizeof(char), &error);

  assert_null(pointer);
  assert_string_equal(error, errors.MemoryAllocateError);
}

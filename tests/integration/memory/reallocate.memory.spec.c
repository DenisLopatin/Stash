#include "reallocate.h"

#include <cmocka.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "errors.h"

void reallocate_memory_success([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr size_t size = 15;
  char * initialization = malloc(size);

  initialization[0] = 'M';
  initialization[1] = 'A';
  initialization[2] = 'L';
  initialization[3] = 'L';
  initialization[4] = 'O';
  initialization[5] = 'C';
  initialization[6] = '\0';

  char * pointer = reallocate(initialization, size * sizeof(char), &error);

  pointer[6] = 'R';
  pointer[7] = 'E';
  pointer[8] = 'A';
  pointer[9] = 'L';
  pointer[10] = 'L';
  pointer[11] = 'O';
  pointer[12] = 'C';
  pointer[13] = 'A';
  pointer[14] = 'T';
  pointer[15] = 'E';
  pointer[16] = '\0';

  assert_non_null(pointer);
  assert_string_equal(error, "");
  assert_int_equal(strlen(pointer), 16);

  free(pointer);
}

void reallocate_memory_failed([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr size_t size = 15;
  char * initialization = malloc(size);

  char * pointer = reallocate(initialization, 1024ULL * 1024 * 1024 * sizeof(char), &error);

  assert_null(pointer);
  assert_string_equal(error, errors.MemoryReallocateError);

  free(pointer);
}

#include <cmocka.h>

#include "file.h"

void success_file_test(void ** state) {
  auto error = "";
  const auto mode = "w";
  const char * const filename = *state;

  FILE * pointer = file(filename, mode, &error);

  assert_non_null(pointer);
}

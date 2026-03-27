#include <cmocka.h>

#include "file.h"

void null_file_test([[maybe_unused]] void ** state) {
  auto error = "";
  const auto mode = "r";
  const char * const filename = "/incorrect/path/to/file.txt";

  FILE * pointer = file(filename, mode, &error);

  assert_null(pointer);
}

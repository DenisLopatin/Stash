#include <cmocka.h>

#include "file.h"

void get_file_failed([[maybe_unused]] void ** state) {
  auto error = "";
  const auto mode = "r";
  const char * const filename = "/incorrect/path/to/file.txt";

  FILE * pointer = file(filename, mode, &error);

  assert_null(pointer);
}

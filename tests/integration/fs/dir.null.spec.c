#include <cmocka.h>

#include "folder.h"

void get_directory_failed([[maybe_unused]] void ** state) {
  auto error = "";
  const char * const filename = "/incorrect/path/to/file.txt";

  DIR * pointer = folder(filename, &error);

  assert_null(pointer);
}

#include <cmocka.h>

#include "folder.h"

void null_dir_test([[maybe_unused]] void ** state) {
  auto error = "";
  const char * const filename = "/incorrect/path/to/file.txt";

  DIR * pointer = folder(filename, &error);

  assert_null(pointer);
}

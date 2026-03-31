#include "file.h"

#include <cmocka.h>

#include "file.system.spec.h"

void success_file_test(void ** state) {
  auto error = "";
  const auto mode = "w";
  const Locations * location = *state;

  FILE * pointer = file(location->filename, mode, &error);

  assert_non_null(pointer);
}

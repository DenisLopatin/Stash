#include <cmocka.h>

#include "folder.h"
#include "fs.spec.h"

void success_dir_test(void ** state) {
  auto error = "";
  const Locations * location = *state;

  DIR * pointer = folder(location->folder, &error);

  assert_non_null(pointer);
}

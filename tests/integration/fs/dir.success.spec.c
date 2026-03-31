#include <cmocka.h>

#include "file.system.spec.h"
#include "folder.h"

void get_directory_success(void ** state) {
  auto error = "";
  const Locations * location = *state;

  DIR * pointer = folder(location->folder, &error);

  assert_non_null(pointer);
}

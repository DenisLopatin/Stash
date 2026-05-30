#include <cmocka.h>

#include "resursable.h"

void resursable_success([[maybe_unused]] void ** state) {
  const char * const url = "https://subdomain.domain.test/path/to/folder/resource.pdf";

  const bool result = resursable(url);

  assert_true(result);
}

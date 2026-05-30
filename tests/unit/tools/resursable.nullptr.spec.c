#include <cmocka.h>

#include "resursable.h"

void resursable_failed([[maybe_unused]] void ** state) {
  const char * const url = nullptr;
  
  const bool result = resursable(url);
  
  assert_false(result);
}

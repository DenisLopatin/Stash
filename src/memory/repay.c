#include <stdlib.h>

#include "repay.h"

void repay(void ** pointer) {
  if (pointer != nullptr && *pointer != nullptr) {
    free(*pointer);

    *pointer = nullptr;
  }
}

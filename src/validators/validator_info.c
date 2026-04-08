#include "validator_info.h"

#include "notifier.h"

bool validator_info(const int argc, [[maybe_unused]] const char * const argv[], Routing * const routing,
                    [[maybe_unused]] const App app) {
  if (argc > 2) {
    routing->message = notifier.validator_incorrect_arguments_count.message;
    routing->code = notifier.validator_incorrect_arguments_count.code;

    return false;
  }

  return true;
}

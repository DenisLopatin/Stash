#include "validator_redo.h"

#include <sys/stat.h>
#include <sysexits.h>

#include "validator_messages.h"

bool validator_redo(const int argc, [[maybe_unused]] const char * const argv[], Routing * const routing,
                    const App * const app) {
  if (argc != 1) {
    routing->message = STASH_MSG_INCORRECT_ARGC;
    routing->code = EX_USAGE;

    return false;
  }

  struct stat st;

  if (fstat(fileno(app->environment.history), &st) != 0) {
    routing->message = STASH_VALIDATOR_MSG_HISTORY_METADATA_ERROR;
    routing->code = EX_USAGE;

    return false;
  }

  if (st.st_size == 0) {
    routing->message = STASH_VALIDATOR_MSG_HISTORY_EMPTY;
    routing->code = EX_USAGE;

    return false;
  }

  return true;
}

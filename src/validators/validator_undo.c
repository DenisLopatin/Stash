#include "validator_undo.h"

#include <sys/stat.h>
#include <sysexits.h>

#include "validator_messages.h"

bool validator_undo(const int argc, [[maybe_unused]] const char * const argv[], App app) {
  if (argc != 1) {
    app.error.message = STASH_MSG_INCORRECT_ARGC;
    app.error.code = EX_USAGE;

    return false;
  }

  struct stat st;

  if (fstat(fileno(app.environment.history), &st) != 0) {
    app.error.message = STASH_VALIDATOR_MSG_HISTORY_METADATA_ERROR;
    app.error.code = EX_USAGE;

    return false;
  }

  if (st.st_size == 0) {
    app.error.message = STASH_VALIDATOR_MSG_HISTORY_EMPTY;
    app.error.code = EX_USAGE;

    return false;
  }

  return true;
}

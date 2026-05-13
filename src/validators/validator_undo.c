#include "validator_undo.h"

#include <sys/stat.h>
#include <sysexits.h>

bool validator_undo(const int argc, [[maybe_unused]] const char * const argv[], Routing * const routing,
                    const App app) {
  if (argc != 2) {
    routing->message = "Incorrect number of arguments passed for the command.";
    routing->code = EX_USAGE;

    return false;
  }

  struct stat st;

  if (fstat(fileno(app.environment.history), &st) != 0) {
    routing->message = "Error reading command history file metadata: `/.config/stash/.history`.";
    routing->code = EX_USAGE;

    return false;
  }

  if (st.st_size == 0) {
    routing->message = "You don't have any commands in your history.";
    routing->code = EX_USAGE;

    return false;
  }

  return true;
}

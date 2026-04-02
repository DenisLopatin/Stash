#include "environment.h"

#include <linux/limits.h>
#include <stdio.h>

#include "concatenate.h"
#include "file.h"
#include "location.h"
#include "nullable.h"

Environment environment(const char * const home, const Location locator, char ** error) {
  char config_path[PATH_MAX];
  char logging_path[PATH_MAX];
  char history_path[PATH_MAX];

  // TODO: path max check

  snprintf(config_path, PATH_MAX, "%s/%s/config.ini", home, locator.config);
  snprintf(logging_path, PATH_MAX, "%s/%s/stash.log", home, locator.app);
  snprintf(history_path, PATH_MAX, "%s/%s/.history", home, locator.app);

  FILE * config = file(config_path, "a", error);
  FILE * logging = file(logging_path, "a", error);
  FILE * history = file(history_path, "a", error);

  if (nullable(3, config, logging, history)) {
    const char * const message = "Can't open application file via initialization:";
    *error = concatenate(error, message, config_path, logging_path, history_path);
  }

  const Environment environment = {
      .config = config,
      .logging = logging,
      .history = history,
  };

  return environment;
}

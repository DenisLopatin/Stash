#include <cmocka.h>

#include "app.h"
#include "routing.h"
#include "validator_config.h"
#include "validators.spec.h"

void validator_config_name_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "config", "name", "Dan"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
}

void validator_config_name_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  constexpr char long_name[51] = "This is long name _________________________________";
  const char * const argv[100] = {"/home/user/desktop", "config", "name", long_name};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
}

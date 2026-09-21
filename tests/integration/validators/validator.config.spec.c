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

void validator_config_history_enable_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "config", "history", "enable"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
}

void validator_config_history_disable_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "config", "history", "disable"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
}

void validator_config_history_limit_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "config", "history", "100"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
}

void validator_config_history_limit_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "config", "history", "100001"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
}

void validator_config_tables_limit_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "config", "tables", "100"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
}

void validator_config_tables_limit_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "config", "tables", "0"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
}

void validator_config_tables_size_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "config", "tables", "100MiB"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
}

void validator_config_tables_size_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "config", "tables", "0MiB"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
}

void validator_config_main_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "config", "main", "not_exists_table"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
}

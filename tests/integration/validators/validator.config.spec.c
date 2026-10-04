#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_config.h"
#include "validators.spec.h"

void validator_config_name_success_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash/stash", "config", "name", "Dan"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_config_name_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  constexpr char long_name[] = "This is long name _________________________________";
  const char * const argv[] = {"/home/user/desktop/stash", "config", "name", long_name};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_config_history_enable_success_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "history", "enable"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_config_history_enable_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "history", "ENABLE"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_config_history_disable_success_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "history", "disable"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_config_history_disable_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "history", "DISABLE"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_config_history_limit_success_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "history", "100"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_config_history_limit_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "history", "100001"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_config_tables_limit_success_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "tables", "100"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_config_tables_limit_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "tables", "0"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_config_tables_size_success_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "tables", "100MiB"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_config_tables_size_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "tables", "0MiB"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_config_main_success_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "main", "main"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const Location location = {.storage = "app/.local/share/stash/tables"};
  static App app = {.location = location};

  FILE * dummy = fopen("app/.local/share/stash/tables/main.db", "wb");
  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);

  fclose(dummy);
}

void validator_config_main_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "main", "not_exists_table"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_IOERR);
}

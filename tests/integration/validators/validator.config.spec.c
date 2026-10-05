#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_config.h"
#include "validators.spec.h"

void validator_config_name_success_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash/stash", "config", "name", "Dan"};
  const App app = {};
  Routing routing = {};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_config_name_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  constexpr char long_name[] = "This is long name _________________________________";
  const char * const argv[] = {"/home/user/desktop/stash", "config", "name", long_name};
  const App app = {};
  Routing routing = {};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_config_history_enable_success_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "history", "enable"};
  const App app = {};
  Routing routing = {};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_config_history_enable_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "history", "ENABLE"};
  const App app = {};
  Routing routing = {};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_config_history_disable_success_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "history", "disable"};
  const App app = {};
  Routing routing = {};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_config_history_disable_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "history", "DISABLE"};
  const App app = {};
  Routing routing = {};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_config_history_limit_success_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "history", "100"};
  const App app = {};
  Routing routing = {};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_config_history_limit_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "history", "100001"};
  const App app = {};
  Routing routing = {};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_config_tables_limit_success_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "tables", "100"};
  const App app = {};
  Routing routing = {};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_config_tables_limit_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "tables", "0"};
  const App app = {};
  Routing routing = {};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_config_tables_size_success_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "tables", "100MiB"};
  const App app = {};
  Routing routing = {};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_config_tables_size_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "tables", "0MiB"};
  const App app = {};
  Routing routing = {};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_config_main_success_test(void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "main", "main"};
  const auto app = (App *)*state;
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};

  const int status = validator_config(argc - 1, argv + 1, &routing, *app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_config_main_failed_test([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "config", "main", "not_exists_table"};
  const App app = {};
  Routing routing = {};

  const int status = validator_config(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_IOERR);
}

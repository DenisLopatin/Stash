#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_create.h"
#include "validators.spec.h"

void validator_create_table_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_create_table_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = {.storage = "app/.local/share/stash/tables"}, .environment = nullptr, .error = {}};

  const int creating_status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_true(creating_status);
  assert_int_equal(routing.code, EX_OK);

  FILE * dummy = fopen("app/.local/share/stash/tables/table.db", "wb");

  const int repeating_status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_false(repeating_status);
  assert_int_equal(routing.code, EX_CANTCREAT);

  fclose(dummy);
}

void validator_create_table_varchar_0_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar=0"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_create_table_varchar_0_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar="};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_create_table_varchar_64_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar=64"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_create_table_varchar_64_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar = 64"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_create_table_varchar_128_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar=128"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_create_table_varchar_128_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar = 128"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_create_table_varchar_256_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar=256"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_create_table_varchar_256_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar = 256"};
  Routing routing = {.code = 0, .command = nullptr, .message = nullptr};
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

#include <cmocka.h>
#include <sysexits.h>

#include "app.h"
#include "routing.h"
#include "validator_create.h"
#include "validators.spec.h"

void validator_create_table_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table"};
  const App app = {};
  Routing routing = {};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_create_table_failed_test(void ** state) {
  constexpr char argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "dummy"};
  const auto app = (App *)*state;
  Routing routing = {};

  const int status = validator_create(argc - 1, argv + 1, &routing, *app);

  assert_false(status);
  assert_int_equal(routing.code, EX_CANTCREAT);
}

void validator_create_table_varchar_0_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar=0"};
  const App app = {};
  Routing routing = {};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_create_table_varchar_0_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar="};
  const App app = {};
  Routing routing = {};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_create_table_varchar_64_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar=64"};
  const App app = {};
  Routing routing = {};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_create_table_varchar_64_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar = 64"};
  const App app = {};
  Routing routing = {};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_create_table_varchar_128_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar=128"};
  const App app = {};
  Routing routing = {};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_create_table_varchar_128_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar = 128"};
  const App app = {};
  Routing routing = {};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

void validator_create_table_varchar_256_success_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar=256"};
  const App app = {};
  Routing routing = {};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_true(status);
  assert_int_equal(routing.code, EX_OK);
}

void validator_create_table_varchar_256_failed_test([[maybe_unused]] void ** state) {
  constexpr char argc = 4;
  const char * const argv[] = {"/home/user/desktop/stash", "create", "table", "--varchar = 256"};
  const App app = {};
  Routing routing = {};

  const int status = validator_create(argc - 1, argv + 1, &routing, app);

  assert_false(status);
  assert_int_equal(routing.code, EX_USAGE);
}

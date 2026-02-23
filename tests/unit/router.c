#include "router.h"

#include <cmocka.h>
#include <string.h>

#include "clean.h"
#include "config.h"
#include "create.h"
#include "delete.h"
#include "drop.h"
#include "executor.h"
#include "export.h"
#include "get.h"
#include "help.h"
#include "info.h"
#include "inspire.h"
#include "migrate.h"
#include "nullable.h"
#include "optimize.h"
#include "put.h"
#include "redo.h"
#include "remove.h"
#include "rename.h"
#include "restore.h"
#include "show.h"
#include "undo.h"
#include "use.h"
#include "version.h"
#include "view.h"

static void inspire_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/user/desktop", "inspire"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, inspire);
}

static void show_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/user/desktop", "show", "tables"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, show);
}

static void clean_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/user/desktop", "clean", "key"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, clean);
}

static void config_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "config", "name", "username"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, config);
}

static void create_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "create", "table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, create);
}

static void delete_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "delete", "table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, delete);
}

static void drop_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "drop", "table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, drop);
}

static void export_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 5;
  const char * const argv[100] = {"/home/user/desktop", "export", "table", "/home/user/desktop/table", "--tar"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, export);
}

static void get_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "get", "key"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, get);
}

static void help_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "help"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, help);
}

static void info_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "info"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, info);
}

static void migrate_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "migrate", "origin_table", "destination_table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, migrate);
}

static void optimize_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "optimize"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, optimize);
}

static void put_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "put", "key", "value"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, put);
}

static void redo_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "redo"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, redo);
}

static void remove_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "remove", "key", "value"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, remove);
}

static void rename_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "rename", "table_old_name", "table_new_name"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, rename);
}

static void restore_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "restore", "table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, restore);
}

static void undo_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "undo"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, undo);
}

static void use_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "use", "table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, use);
}

static void version_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "version"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, version);
}

static void view_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "view", "table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, view);
}

static void call_without_args_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 1;
  const char * const argv[100] = {"/home/user/desktop"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, version);
}

static void call_with_incorrect_args_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 5;
  const char * const argv[100] = {"/home/user/desktop", "some", "useless", "arguments", "provide"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, nullable);
}

int main(void) {
  const struct CMUnitTest commands[] = {
      cmocka_unit_test(inspire_command_test_success),  cmocka_unit_test(show_command_test_success),
      cmocka_unit_test(clean_command_test_success),    cmocka_unit_test(config_command_test_success),
      cmocka_unit_test(create_command_test_success),   cmocka_unit_test(delete_command_test_success),
      cmocka_unit_test(drop_command_test_success),     cmocka_unit_test(export_command_test_success),
      cmocka_unit_test(get_command_test_success),      cmocka_unit_test(help_command_test_success),
      cmocka_unit_test(info_command_test_success),     cmocka_unit_test(migrate_command_test_success),
      cmocka_unit_test(optimize_command_test_success), cmocka_unit_test(put_command_test_success),
      cmocka_unit_test(redo_command_test_success),     cmocka_unit_test(remove_command_test_success),
      cmocka_unit_test(rename_command_test_success),   cmocka_unit_test(restore_command_test_success),
      cmocka_unit_test(undo_command_test_success),     cmocka_unit_test(use_command_test_success),
      cmocka_unit_test(version_command_test_success),  cmocka_unit_test(view_command_test_success),
  };

  const struct CMUnitTest boundary_cases[] = {
      cmocka_unit_test(call_without_args_test_success),
      cmocka_unit_test(call_with_incorrect_args_test_success),
  };

  cmocka_run_group_tests_name("Test commands", commands, nullptr, nullptr);
  cmocka_run_group_tests_name("Test boundary cases", boundary_cases, nullptr, nullptr);

  return 0;
}

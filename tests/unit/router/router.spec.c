#include "router.spec.h"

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
#include "router.h"
#include "show.h"
#include "undo.h"
#include "use.h"
#include "version.h"
#include "view.h"

void inspire_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/user/desktop", "inspire"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, inspire);
}

void show_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/user/desktop", "show", "tables"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, show);
}

void clean_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/user/desktop", "clean", "key"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, clean);
}

void config_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "config", "name", "username"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, config);
}

void create_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "create", "table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, create);
}

void delete_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "delete", "table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, delete);
}

void drop_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "drop", "table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, drop);
}

void export_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 5;
  const char * const argv[100] = {"/home/user/desktop", "export", "table", "/home/user/desktop/table", "--tar"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, export);
}

void get_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "get", "key"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, get);
}

void help_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "help"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, help);
}

void info_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "info"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, info);
}

void migrate_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "migrate", "origin_table", "destination_table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, migrate);
}

void optimize_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "optimize"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, optimize);
}

void put_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "put", "key", "value"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, put);
}

void redo_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "redo"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, redo);
}

void remove_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "remove", "key", "value"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, remove);
}

void rename_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "rename", "table_old_name", "table_new_name"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, rename);
}

void restore_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "restore", "table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, restore);
}

void undo_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "undo"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, undo);
}

void use_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "use", "table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, use);
}

void version_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "version"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, version);
}

void view_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "view", "table"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, view);
}

void call_without_args_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 1;
  const char * const argv[100] = {"/home/user/desktop"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, version);
}

void call_with_incorrect_args_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 5;
  const char * const argv[100] = {"/home/user/desktop", "some", "useless", "arguments", "provide"};

  const executor command = router(argc - 1, argv + 1);

  assert_ptr_equal(command, nullable);
}

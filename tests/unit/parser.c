#include "parser.h"

#include <cmocka.h>
#include <stdlib.h>
#include <string.h>

static void * on_command_handler([[maybe_unused]] const char * message, [[maybe_unused]] const int available_memory) {
  return nullptr;
}

static void clean_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/user/desktop", "clean", "key"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "clean key");
  free(command);
}

static void config_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "config", "name", "Dan"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "config name Dan");
  free(command);
}

static void create_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "create", "place"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "create place");
  free(command);
}

static void delete_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "delete", "place"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "delete place");
  free(command);
}

static void drop_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "drop", "place"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "drop place");
  free(command);
}

static void export_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 5;
  const char * const argv_tar[100] = {"/home/user/desktop", "export", "place", "/home/user/desktop/place", "--tar"};
  const char * const argv_json[100] = {"/home/user/desktop", "export", "place", "/home/user/desktop/place", "--json"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command_tar = parser(argc, argv_tar, parser_handler);
  char * const command_json = parser(argc, argv_json, parser_handler);

  assert_string_equal(command_tar, "export place /home/user/desktop/place --tar");
  assert_string_equal(command_json, "export place /home/user/desktop/place --json");
  free(command_tar);
  free(command_json);
}

static void get_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "get", "key"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "get key");
  free(command);
}

static void help_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv_help[100] = {"/home/user/desktop", "help"};
  const char * const argv_dash_help[100] = {"/home/user/desktop", "--help"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv_help, parser_handler);
  char * const fallback = parser(argc, argv_dash_help, parser_handler);

  assert_string_equal(command, "help");
  assert_string_equal(fallback, "--help");
  free(command);
  free(fallback);
}

static void info_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc_info_places = 2;
  constexpr int argc_info_place = 3;
  const char * const argv_info_places[100] = {"/home/user/desktop", "info"};
  const char * const argv_info_place[100] = {"/home/user/desktop", "info", "place"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command_place = parser(argc_info_places, argv_info_places, parser_handler);
  char * const command_places = parser(argc_info_place, argv_info_place, parser_handler);

  assert_string_equal(command_place, "info");
  assert_string_equal(command_places, "info place");
  free(command_place);
  free(command_places);
}

static void migrate_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "migrate", "origin_place", "destination_place"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "migrate origin_place destination_place");
  free(command);
}

static void optimize_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc_optimize_places = 2;
  constexpr int argc_optimize_place = 3;
  const char * const argv_optimize_places[100] = {"/home/user/desktop", "optimize"};
  const char * const argv_optimize_place[100] = {"/home/user/desktop", "optimize", "place"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command_optimize_places = parser(argc_optimize_places, argv_optimize_places, parser_handler);
  char * const command_optimize_place = parser(argc_optimize_place, argv_optimize_place, parser_handler);

  assert_string_equal(command_optimize_places, "optimize");
  assert_string_equal(command_optimize_place, "optimize place");
  free(command_optimize_places);
  free(command_optimize_place);
}

static void put_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "put", "key", "value"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "put key value");
  free(command);
}

static void redo_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "redo"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "redo");
  free(command);
}

static void remove_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "remove", "key", "value"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "remove key value");
  free(command);
}

static void rename_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 4;
  const char * const argv[100] = {"/home/user/desktop", "rename", "place_old_name", "place_new_name"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "rename place_old_name place_new_name");
  free(command);
}

static void restore_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "restore", "place"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "restore place");
  free(command);
}

static void undo_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "undo"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "undo");
  free(command);
}

static void use_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "use", "place"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "use place");
  free(command);
}

static void version_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 2;
  const char * const argv_version[100] = {"/home/user/desktop", "version"};
  const char * const argv_fallback[100] = {"/home/user/desktop", "--version"};
  const char * const argv_fallback_short[100] = {"/home/user/desktop", "-v"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command_version = parser(argc, argv_version, parser_handler);
  char * const command_fallback = parser(argc, argv_fallback, parser_handler);
  char * const command_fallback_short = parser(argc, argv_fallback_short, parser_handler);

  assert_string_equal(command_version, "version");
  assert_string_equal(command_fallback, "--version");
  assert_string_equal(command_fallback_short, "-v");
  free(command_version);
  free(command_fallback);
  free(command_fallback_short);
}

static void view_command_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {"/home/user/desktop", "view", "place"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "view place");
  free(command);
}

static void call_without_args_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 1;
  const char * const argv[100] = {"/home/user/desktop"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "version");
  free(command);
}

static void call_with_incorrect_args_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 5;
  const char * const argv[100] = {"/home/user/desktop", "some", "useless", "arguments", "provide"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_string_equal(command, "some useless arguments provide");
  free(command);
}

static void def_overflow_buffer_test_success([[maybe_unused]] void ** state) {
  constexpr int argc = 3;
  const char * const argv[100] = {
      "/user/desktop/stash", "put",
      "This is a very long line for a program that will overflow the buffer when trying to assign a given key"};
  void * (*parser_handler)(const char *, int) = on_command_handler;

  char * const command = parser(argc, argv, parser_handler);

  assert_null(command);
  free(command);
}

int main(void) {
  const struct CMUnitTest commands[] = {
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

  const struct CMUnitTest error_cases[] = {cmocka_unit_test(def_overflow_buffer_test_success)};

  cmocka_run_group_tests_name("Test commands", commands, nullptr, nullptr);
  cmocka_run_group_tests_name("Test boundary cases", boundary_cases, nullptr, nullptr);
  cmocka_run_group_tests_name("Test error cases", error_cases, nullptr, nullptr);

  return 0;
}

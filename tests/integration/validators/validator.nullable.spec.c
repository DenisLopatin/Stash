#include <cmocka.h>
#include <sysexits.h>

// #include "cmd_not_found.h"
// #include "commands.spec.h"
//
// void nillable_command_test_success([[maybe_unused]] void ** state) {
//   constexpr char argc = 2;
//   const char * const argv[100] = {"/home/user/desktop", "incorrect", "command"};
//   const App app = {.location = nullptr, .environment = nullptr, .error = {}};
//
//   const int code = cmd_not_found(argc, argv, app);
//
//   assert_int_equal(code, EX_OK);
// }

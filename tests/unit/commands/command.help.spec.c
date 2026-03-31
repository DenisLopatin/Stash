#include <cmocka.h>
#include <sysexits.h>

#include "cmd_help.h"
#include "commands.spec.h"

void help_command_test_success([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr char argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "help"};

  const int code = cmd_help(argc, argv, &error);

  assert_int_equal(code, EX_OK);
}

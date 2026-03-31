#include <cmocka.h>
#include <sysexits.h>

#include "cmd_not_found.h"
#include "commands.spec.h"

void nillable_command_test_success([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr char argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "incorrect", "command"};

  const int code = cmd_not_found(argc, argv, &error);

  assert_int_equal(code, EX_OK);
}

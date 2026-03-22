#include <cmocka.h>
#include <sysexits.h>

#include "commands.spec.h"
#include "inspire.h"

void inspire_command_test_success([[maybe_unused]] void ** state) {
  auto error = "";
  constexpr char argc = 2;
  const char * const argv[100] = {"/home/user/desktop", "inspire"};

  const int code = inspire(argc, argv, &error);

  assert_int_equal(code, EX_OK);
}

#include <cmocka.h>
#include <sysexits.h>

#include "../../../src/ini/ini_get.h"
#include "app.h"
#include "ini.spec.h"

void ini_get_directive_user_success([[maybe_unused]] char ** state) {
  const char * value = nullptr;
  const char * const section = "user";
  const char * const directive = "name";
  const App app = {.location = nullptr, .environment = nullptr, .error = {}};

  const int code = ini_get(section, directive, &value, app);

  assert_int_equal(code, EX_OK);
}

#include <cmocka.h>
#include <sys/stat.h>
#include <sysexits.h>
#include <unistd.h>

#include "bootstrap.spec.h"

int main() {
  const struct CMUnitTest bootstrap_test_cases[] = {
      cmocka_unit_test(bootstrap_initialization_app_success),
  };

  cmocka_run_group_tests_name("When initialization app", bootstrap_test_cases, bootstrap_setup, bootstrap_teardown);

  return EX_OK;
}

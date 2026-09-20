#include <cmocka.h>
#include <sys/stat.h>
#include <sysexits.h>

#include "bootstrap.spec.h"
#include "validators/validators.spec.h"

int main() {
  const struct CMUnitTest bootstrap_test_cases[] = {
      cmocka_unit_test(bootstrap_initialization_app_success),
  };

  const struct CMUnitTest validators_success_test_cases[] = {
      cmocka_unit_test(validator_config_name_success_test),
  };

  const struct CMUnitTest validators_failed_test_cases[] = {
      cmocka_unit_test(validator_config_name_failed_test),
  };

  cmocka_run_group_tests_name("When initialization app", bootstrap_test_cases, bootstrap_setup, bootstrap_teardown);

  cmocka_run_group_tests_name("When data is valid", validators_success_test_cases, nullptr, nullptr);
  cmocka_run_group_tests_name("When data is invalid", validators_failed_test_cases, nullptr, nullptr);

  return EX_OK;
}

/* =====================================================================================================================
  Application Integration Tests                                                     Tests of individual system modules
    - bootstrap                                                                     during file system integration and
    - validator                                                                     application initialization.
    - commands

                              ____      __                        __  _
                             /  _/___  / /____  ____ __________ _/ /_(_)___  ____
                             / // __ \/ __/ _ \/ __ `/ ___/ __ `/ __/ / __ \/ __ \
                           _/ // / / / /_/  __/ /_/ / /  / /_/ / /_/ / /_/ / / / /
                          /___/_/ /_/\__/\___/\__, /_/   \__,_/\__/_/\____/_/ /_/
                                             /____/

===================================================================================================================== */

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
      cmocka_unit_test(validator_config_history_enable_success_test),
      cmocka_unit_test(validator_config_history_disable_success_test),
      cmocka_unit_test(validator_config_history_limit_success_test),
      cmocka_unit_test(validator_config_tables_limit_success_test),
      cmocka_unit_test(validator_config_tables_size_success_test),
      cmocka_unit_test(validator_config_main_success_test),

      cmocka_unit_test(validator_create_table_success_test),
      cmocka_unit_test(validator_create_table_varchar_0_success_test),
      cmocka_unit_test(validator_create_table_varchar_64_success_test),
      cmocka_unit_test(validator_create_table_varchar_128_success_test),
      cmocka_unit_test(validator_create_table_varchar_256_success_test),

      cmocka_unit_test(validator_delete_table_success_test),

      cmocka_unit_test(validator_drop_table_success_test),
      cmocka_unit_test(validator_drop_force_table_success_test),

      cmocka_unit_test(validator_export_json_table_success_test),
      cmocka_unit_test(validator_export_tar_table_success_test),

      cmocka_unit_test(validator_get_success_test),

      cmocka_unit_test(validator_help_success_test),

      cmocka_unit_test(validator_info_success_test),
      cmocka_unit_test(validator_info_table_success_test),
  };

  const struct CMUnitTest validators_failed_test_cases[] = {
      cmocka_unit_test(validator_config_name_failed_test),
      cmocka_unit_test(validator_config_history_enable_failed_test),
      cmocka_unit_test(validator_config_history_disable_failed_test),
      cmocka_unit_test(validator_config_history_limit_failed_test),
      cmocka_unit_test(validator_config_tables_limit_failed_test),
      cmocka_unit_test(validator_config_tables_size_failed_test),
      cmocka_unit_test(validator_config_main_failed_test),

      cmocka_unit_test(validator_create_table_failed_test),
      cmocka_unit_test(validator_create_table_varchar_0_failed_test),
      cmocka_unit_test(validator_create_table_varchar_64_failed_test),
      cmocka_unit_test(validator_create_table_varchar_128_failed_test),
      cmocka_unit_test(validator_create_table_varchar_256_failed_test),

      cmocka_unit_test(validator_delete_table_failed_test),

      cmocka_unit_test(validator_drop_table_failed_test),
      cmocka_unit_test(validator_drop_force_table_failed_test),

      cmocka_unit_test(validator_export_json_table_failed_test),
      cmocka_unit_test(validator_export_tar_table_failed_test),

      cmocka_unit_test(validator_get_failed_test),

      cmocka_unit_test(validator_help_failed_test),

      cmocka_unit_test(validator_info_failed_test),
      cmocka_unit_test(validator_info_table_failed_test),
  };

  cmocka_run_group_tests_name("When initialization app", bootstrap_test_cases, bootstrap_setup, bootstrap_teardown);

  cmocka_run_group_tests_name("When data is valid", validators_success_test_cases, bootstrap_setup, bootstrap_teardown);
  cmocka_run_group_tests_name("When data is invalid", validators_failed_test_cases, bootstrap_setup,
                              bootstrap_teardown);

  return EX_OK;
}

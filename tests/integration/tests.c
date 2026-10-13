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
#include <stdlib.h>
#include <sys/stat.h>

#include "bootstrap.spec.h"
#include "validators/validators.spec.h"

int main() {
  int failed = 0;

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
      cmocka_unit_test(validator_inspire_success_test),
      cmocka_unit_test(validator_migrate_success_test),
      cmocka_unit_test(validator_open_success_test),
      cmocka_unit_test(validator_optimize_success_test),
      cmocka_unit_test(validator_optimize_table_success_test),
      cmocka_unit_test(validator_put_success_test),
      cmocka_unit_test(validator_redo_success_test),
      cmocka_unit_test(validator_undo_success_test),
      cmocka_unit_test(validator_remove_success_test),
      cmocka_unit_test(validator_rename_success_test),
      cmocka_unit_test(validator_restore_success_test),
      cmocka_unit_test(validator_search_success_test),
      cmocka_unit_test(validator_show_tables_success_test),
      cmocka_unit_test(validator_show_history_success_test),
      cmocka_unit_test(validator_show_logs_success_test),
      cmocka_unit_test(validator_use_success_test),
      cmocka_unit_test(validator_version_success_test),
      cmocka_unit_test(validator_view_current_success_test),
      cmocka_unit_test(validator_view_other_success_test),
  };

  const struct CMUnitTest validators_failed_test_cases[] = {
      cmocka_unit_test(validator_config_argc_failed_test),
      cmocka_unit_test(validator_config_directive_failed_test),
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
      cmocka_unit_test(validator_delete_table_noperm_failed_test),
      cmocka_unit_test(validator_drop_table_failed_test),
      cmocka_unit_test(validator_drop_force_table_failed_test),
      cmocka_unit_test(validator_export_json_table_failed_test),
      cmocka_unit_test(validator_export_tar_table_failed_test),
      cmocka_unit_test(validator_get_failed_test),
      cmocka_unit_test(validator_get_crc_failed_test),
      cmocka_unit_test(validator_help_failed_test),
      cmocka_unit_test(validator_info_failed_test),
      cmocka_unit_test(validator_info_table_failed_test),
      cmocka_unit_test(validator_inspire_failed_test),
      cmocka_unit_test(validator_migrate_failed_test),
      cmocka_unit_test(validator_open_failed_test),
      cmocka_unit_test(validator_optimize_failed_test),
      cmocka_unit_test(validator_optimize_table_failed_test),
      cmocka_unit_test(validator_put_key_failed_test),
      cmocka_unit_test(validator_put_value_failed_test),
      cmocka_unit_test(validator_redo_failed_test),
      cmocka_unit_test(validator_undo_failed_test),
      cmocka_unit_test(validator_remove_failed_test),
      cmocka_unit_test(validator_rename_failed_test),
      cmocka_unit_test(validator_restore_failed_test),
      cmocka_unit_test(validator_search_failed_test),
      cmocka_unit_test(validator_show_tables_failed_test),
      cmocka_unit_test(validator_show_history_failed_test),
      cmocka_unit_test(validator_show_logs_failed_test),
      cmocka_unit_test(validator_use_failed_test),
      cmocka_unit_test(validator_version_failed_test),
      cmocka_unit_test(validator_view_current_failed_test),
      cmocka_unit_test(validator_view_other_failed_test),
  };

  failed +=
      cmocka_run_group_tests_name("When initialization app", bootstrap_test_cases, bootstrap_setup, bootstrap_teardown);

  failed += cmocka_run_group_tests_name("When data is valid", validators_success_test_cases, bootstrap_setup,
                                        bootstrap_teardown);
  failed += cmocka_run_group_tests_name("When data is invalid", validators_failed_test_cases, bootstrap_setup,
                                        bootstrap_teardown);

  return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

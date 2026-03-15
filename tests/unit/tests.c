#include <cmocka.h>

#include "concatenate.spec.h"
#include "router.spec.h"

int main(void) {
  const struct CMUnitTest router_unit_test_cases[] = {
      cmocka_unit_test(inspire_command_test_success),  cmocka_unit_test(show_command_test_success),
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

  const struct CMUnitTest router_unit_test_boundary_cases[] = {
      cmocka_unit_test(call_without_args_test_success),
      cmocka_unit_test(call_with_incorrect_args_test_success),
  };

  const struct CMUnitTest tools_concatenate_unit_test_cases[] = {
      cmocka_unit_test(concatenate_two_string_success),
      cmocka_unit_test(concatenate_three_string_success),
      cmocka_unit_test(concatenate_empty_string_success),
      cmocka_unit_test(concatenate_with_empty_string_success),
      cmocka_unit_test(concatenate_trailing_empty_string_success),
  };

  const struct CMUnitTest tools_concatenate_unit_test_boundary_cases[] = {
      cmocka_unit_test(concatenate_allocate_success),
      cmocka_unit_test(concatenate_with_nullptr_success),
  };

  cmocka_run_group_tests_name("Routes return the correct commands [router]", router_unit_test_cases, nullptr, nullptr);
  cmocka_run_group_tests_name("Routes boundary cases [router]", router_unit_test_boundary_cases, nullptr, nullptr);
  cmocka_run_group_tests_name("Concatenate correct join strings [tools]", tools_concatenate_unit_test_cases, nullptr,
                              nullptr);
  cmocka_run_group_tests_name("Concatenate boundary cases [tools]", tools_concatenate_unit_test_boundary_cases, nullptr,
                              nullptr);

  return 0;
}

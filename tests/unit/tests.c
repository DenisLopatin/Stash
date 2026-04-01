#include <cmocka.h>

#include "concatenate.spec.h"
#include "nullable.spec.h"
#include "router.spec.h"

int main(void) {
  const struct CMUnitTest router_test_cases[] = {
      cmocka_unit_test(inspire_route_test_success),  cmocka_unit_test(show_route_test_success),
      cmocka_unit_test(clean_route_test_success),    cmocka_unit_test(config_route_test_success),
      cmocka_unit_test(create_route_test_success),   cmocka_unit_test(delete_route_test_success),
      cmocka_unit_test(drop_route_test_success),     cmocka_unit_test(export_route_test_success),
      cmocka_unit_test(get_route_test_success),      cmocka_unit_test(help_route_test_success),
      cmocka_unit_test(info_route_test_success),     cmocka_unit_test(migrate_route_test_success),
      cmocka_unit_test(optimize_route_test_success), cmocka_unit_test(put_route_test_success),
      cmocka_unit_test(redo_route_test_success),     cmocka_unit_test(remove_route_test_success),
      cmocka_unit_test(rename_route_test_success),   cmocka_unit_test(restore_route_test_success),
      cmocka_unit_test(undo_route_test_success),     cmocka_unit_test(use_route_test_success),
      cmocka_unit_test(version_route_test_success),  cmocka_unit_test(view_route_test_success),
  };

  const struct CMUnitTest router_test_boundary_cases[] = {
      cmocka_unit_test(empty_route_test_success),
      cmocka_unit_test(incorrect_route_test_success),
  };

  const struct CMUnitTest concatenate_test_cases[] = {
      cmocka_unit_test(concatenate_two_string_success),
      cmocka_unit_test(concatenate_three_string_success),
      cmocka_unit_test(concatenate_empty_string_success),
      cmocka_unit_test(concatenate_with_empty_string_success),
      cmocka_unit_test(concatenate_trailing_empty_string_success),
  };

  const struct CMUnitTest concatenate_test_boundary_cases[] = {
      cmocka_unit_test(concatenate_allocate_success),
      cmocka_unit_test(concatenate_with_nullptr_success),
  };

  const struct CMUnitTest nullable_test_cases[] = {
    cmocka_unit_test(nullable_defined_success),
    cmocka_unit_test(nullable_nullptr_success),
};

  cmocka_run_group_tests_name("When the router receives the command [router]", router_test_cases, nullptr, nullptr);
  cmocka_run_group_tests_name("Routes boundary cases [router]", router_test_boundary_cases, nullptr, nullptr);

  cmocka_run_group_tests_name("When concatenate joined strings [tools]", concatenate_test_cases, nullptr, nullptr);
  cmocka_run_group_tests_name("Concatenate boundary cases [tools]", concatenate_test_boundary_cases, nullptr, nullptr);
  cmocka_run_group_tests_name("When nullable util check pointers [tools]", nullable_test_cases, nullptr, nullptr);

  return 0;
}

/* ====================================================================================================================
  Application Unit Tests                                                            Tests of individual system modules
    - router                                                                        in isolation from the system.
    - tools

                                          __  __     _ __
                                         / / / /__  (_) /_
                                        / /_/ / _ \/ / __/
                                        \____/_//_/_/\__/

===================================================================================================================== */

#include <cmocka.h>
#include <stdlib.h>

#include "measure.spec.h"
#include "nullable.spec.h"
#include "router.spec.h"

int main() {
  int failed = 0;

  const struct CMUnitTest router_test_cases[] = {
      cmocka_unit_test(inspire_route_test_success),  cmocka_unit_test(show_route_test_success),
      cmocka_unit_test(search_route_test_success),   cmocka_unit_test(config_route_test_success),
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

  const struct CMUnitTest nullable_test_cases[] = {
      cmocka_unit_test(nullable_defined_success),
      cmocka_unit_test(nullable_nullptr_success),
  };

  const struct CMUnitTest measure_test_cases[] = {
      cmocka_unit_test(measure_success),
      cmocka_unit_test(measure_failed),
      cmocka_unit_test(measure_nullptr),
  };

  failed +=
      cmocka_run_group_tests_name("When the router receives the command [router]", router_test_cases, nullptr, nullptr);
  failed += cmocka_run_group_tests_name("Routes boundary cases [router]", router_test_boundary_cases, nullptr, nullptr);

  failed +=
      cmocka_run_group_tests_name("When nullable util check pointers [tools]", nullable_test_cases, nullptr, nullptr);
  failed += cmocka_run_group_tests_name("When measure util check path [tools]", measure_test_cases, nullptr, nullptr);

  return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

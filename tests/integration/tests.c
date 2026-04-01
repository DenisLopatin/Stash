#include <cmocka.h>
#include <sys/stat.h>
#include <sysexits.h>
#include <unistd.h>

#include "bootstrap.spec.h"
#include "file.system.spec.h"
#include "memory.spec.h"

int main() {
  const struct CMUnitTest bootstrap_test_cases[] = {
      cmocka_unit_test(bootstrap_initialization_app_success),
  };

  const struct CMUnitTest fs_files_test_cases[] = {
      cmocka_unit_test(get_file_success),
      cmocka_unit_test(get_file_failed),
  };

  const struct CMUnitTest fs_folders_test_cases[] = {
      cmocka_unit_test(get_directory_success),
      cmocka_unit_test(get_directory_failed),
  };

  const struct CMUnitTest memory_test_cases[] = {
      cmocka_unit_test(allocate_memory_success),
      cmocka_unit_test(allocate_memory_failed),
      cmocka_unit_test(distribute_memory_success),
      cmocka_unit_test(distribute_memory_failed),
      cmocka_unit_test(reallocate_memory_success),
      cmocka_unit_test(reallocate_memory_failed),
      cmocka_unit_test(repay_memory_success),
      cmocka_unit_test(repay_memory_nullptr_success),
      cmocka_unit_test(repay_memory_success),
      cmocka_unit_test(repay_memory_nullptr_success),
      cmocka_unit_test(repay_memory_pointer_of_pointer_success),
      cmocka_unit_test(repayment_memory_success),
      cmocka_unit_test(repayment_nullptr_memory_success),
  };

  cmocka_run_group_tests_name("When initialization app", bootstrap_test_cases, bootstrap_setup, bootstrap_teardown);

  cmocka_run_group_tests_name("When use files utils", fs_files_test_cases, file_system_setup, file_system_teardown);
  cmocka_run_group_tests_name("When use folders utils", fs_folders_test_cases, file_system_setup, file_system_teardown);

  cmocka_run_group_tests_name("When use memory utils", memory_test_cases, nullptr, nullptr);

  return EX_OK;
}

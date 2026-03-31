#include <cmocka.h>
#include <dirent.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sysexits.h>
#include <unistd.h>

#include "file.system.spec.h"
#include "memory.spec.h"

int setup(void ** state) {
  static Locations location = {.filename = "file.txt", .folder = "folder"};

  FILE * file = fopen(location.filename, "w");
  const int code = mkdir(location.folder, 0755);

  if (file == nullptr || code == -1) {
    return EX_IOERR;
  }

  fclose(file);

  *state = (void *)&location;

  return EX_OK;
}

int teardown(void ** state) {
  const Locations * location = *state;

  FILE * file = fopen(location->filename, "r");
  DIR * folder = opendir(location->folder);

  if (file == nullptr || folder == nullptr) {
    return EX_OSFILE;
  }

  fclose(file);
  unlink(location->filename);

  closedir(folder);
  rmdir(location->folder);

  return EX_OK;
}

int main() {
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

  cmocka_run_group_tests_name("File system (files) utilities are correct", fs_files_test_cases, setup, teardown);
  cmocka_run_group_tests_name("File system (folders) utilities are correct", fs_folders_test_cases, setup, teardown);

  cmocka_run_group_tests_name("Memory utilities are correct", memory_test_cases, nullptr, nullptr);

  return EX_OK;
}

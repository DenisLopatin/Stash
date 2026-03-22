#include <cmocka.h>
#include <stdio.h>
#include <sysexits.h>
#include <unistd.h>

#include "fs.spec.h"

int setup(void ** state) {
  const char * const filename = "tmp.txt";
  const FILE * file = fopen(filename, "w");

  if (file == nullptr) {
    return EX_IOERR;
  }

  *state = (void*) filename;

  return EX_OK;
}

int teardown(void ** state) {
  const char * const filename = *state;
  FILE * file = fopen(filename, "w");

  if (file == nullptr) {
    return EX_OSFILE;
  }

  fclose(file);
  unlink(filename);

  return EX_OK;
}

int main() {
  const struct CMUnitTest fs_test_cases[] = {
    cmocka_unit_test(success_file_test),
};

  return cmocka_run_group_tests_name("File system utilities are correct", fs_test_cases, setup, teardown);
}

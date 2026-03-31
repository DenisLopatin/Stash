#pragma once

typedef struct {
  char * filename;
  char * folder;
} Locations;

void success_file_test(void ** state);
void success_dir_test(void ** state);
void null_file_test([[maybe_unused]] void ** state);
void null_dir_test([[maybe_unused]] void ** state);

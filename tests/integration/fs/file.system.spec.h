#pragma once

typedef struct {
  char * filename;
  char * folder;
} Locations;

int file_system_setup(void ** state);
int file_system_teardown(void ** state);

void get_file_success(void ** state);
void get_file_failed([[maybe_unused]] void ** state);

void get_directory_success(void ** state);
void get_directory_failed([[maybe_unused]] void ** state);

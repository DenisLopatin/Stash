#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"
#include "../memory/allocate.h"

/**
 * Get current command
 *
 * @file ../../tests/unit/test.c
 */
char * parser(int const argc, const char * const argv[]) {
  constexpr int available_memory = 100;
  int counter_memory = available_memory;
  char * command = allocate((available_memory + 1) * sizeof(*command));

  command[0] = '\0';

  for (int i = 1; i < argc; i++) {
    const size_t length = strlen(argv[i]);
    constexpr int space = 1;

    counter_memory = counter_memory - (int)length - space;

    if (counter_memory < 0) {
      const auto message = "Error: The argument length limit (%d symbols) has been exceeded";
      fprintf(stderr, message, available_memory);

      free(command);
      exit(1);
    }

    strncat(command, argv[i], length);
    strcat(command, " ");
  }

  command[available_memory] = '\0';

  printf("%s", command);

  return command;
}

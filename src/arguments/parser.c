#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"
#include "allocate.h"

char * parser(int const argc, const char * const argv[]) {
  if (argc <= 1) {
    char * command = allocate(10 * sizeof(*command));
    const auto nothing = "nothing";

    strcpy(command, nothing);

    return command;
  }

  constexpr int space = 1;
  constexpr int null_terminator = 1;
  constexpr int available_memory = 100;

  int counter_memory = available_memory;
  char * command = allocate((available_memory + null_terminator) * sizeof(*command));

  command[0] = '\0';

  for (int i = 1; i < argc; i++) {
    const size_t length = strlen(argv[i]);

    counter_memory = counter_memory - (int)length - space;

    if (counter_memory < 0) {
      const auto message = "Error: The argument length limit (%d symbols) has been exceeded";
      fprintf(stderr, message, available_memory);

      free(command);
      exit(1);
    }

    strcat(strcat(command, argv[i]), " ");
  }

  command[available_memory - counter_memory - space] = '\0';
  printf("%s", command);

  return command;
}

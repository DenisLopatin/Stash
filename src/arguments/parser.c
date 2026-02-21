#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"
#include "allocate.h"
#include "distribute.h"
#include "repay.h"

char * parser(int const argc, const char * const argv[]) {
  if (argc <= 1) {
    char * command = allocate(10 * sizeof(*command));
    const char * const nothing = "nothing";

    strcpy(command, nothing);

    return command;
  }

  constexpr int null_terminator = 1;
  constexpr int available_memory = 100;

  int counter_memory = available_memory;
  char * command = distribute((available_memory + null_terminator), sizeof(*command));

  for (int i = 1; i < argc; i++) {
    constexpr int space = 1;
    const size_t length = strlen(argv[i]);

    counter_memory = counter_memory - (int)length - space;

    if (counter_memory < 0) {
      const char * const message = "Error: The argument length limit (%ul symbols) has been exceeded";
      fprintf(stderr, message, available_memory);

      repay((void **)&command);
      exit(71);
    }

    strcat(strcat(command, argv[i]), " ");
  }

  return command;
}

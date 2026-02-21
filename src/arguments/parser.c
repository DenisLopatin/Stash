#include <stdio.h>
#include <string.h>

#include "parser.h"
#include "allocate.h"
#include "distribute.h"
#include "repay.h"

char * parser(int const argc, const char * const argv[], void * (*handler) (const char*, int)) {
  if (argc <= 1) {
    char * command = allocate(10 * sizeof(*command));
    const char * const version = "version";

    strcpy(command, version);

    return command;
  }

  constexpr int space = 1;
  constexpr int null_terminator = 1;
  constexpr int available_memory = 100;

  int counter_memory = available_memory;
  char * command = distribute((available_memory + null_terminator), sizeof(*command));

  for (int i = 1; i < argc; i++) {
    const size_t length = strlen(argv[i]);

    counter_memory = counter_memory - (int)length - space;

    if (counter_memory < 0) {
      repay((void **)&command);

      handler("Error: The argument length limit (%i symbols) has been exceeded", available_memory);

      return command;
    }

    strcat(strcat(command, argv[i]), " ");
  }

  command[available_memory - counter_memory - space] = '\0';

  return command;
}

#include <stdio.h>
#include "arguments/parser.h"

int main(int const argc, char * argv[]) {
  char * command = parser(argc, (const char **)argv);

  return 0;
}

#include "parser.h"
#include "on-parser-handler.h"

int main(int const argc, char * argv[]) {
  void * (*parser_handler)(const char *, int) = on_parser_handler;

  char * command = parser(argc, (const char **)argv, parser_handler);

  return 0;
}

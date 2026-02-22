#include "executor.h"
#include "handler.h"
#include "router.h"
#include "on-command-handler.h"

int main(int const argc, const char * argv[]) {
  const executor command = router(argc - 1, argv + 1);
  command(argc - 1, argv + 1, on_command_handler);

  return 0;
}

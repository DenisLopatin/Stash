#include "executor.h"
#include "router.h"

int main(int const argc, const char * argv[]) {
  const executor command = router(argc - 1, argv + 1);
  command(argc - 1, argv + 1);

  return 0;
}

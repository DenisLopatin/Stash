#include "executor.h"
#include "router.h"
#include "presentation.h"

int main(int const argc, const char * argv[]) {
  const executor command = router(argc - 1, argv + 1);
  command(argc - 1, argv + 1, presentation);

  return 0;
}

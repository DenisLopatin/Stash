#include <stdio.h>

#include "on-command-handler.h"
#include "repay.h"
#include "router.h"
#include "version.h"

typedef void(* executor)(int, const char * const *);

int main(int const argc, const char * argv[]) {
  const executor command = router(argc - 1, argv + 1);
  command(argc - 1, argv + 1);

  return 0;
}

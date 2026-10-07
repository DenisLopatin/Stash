#include <cmocka.h>
#include <linux/limits.h>
#include <stdio.h>
#include <sysexits.h>

#include "app.h"
#include "data/storage.h"
#include "routing.h"
#include "validator_get.h"
#include "validators.spec.h"
#include "stash_messages.h"

void validator_get_crc_failed_test(void ** state) {
  constexpr int argc = 3;
  const char * const argv[] = {"/home/user/desktop/stash", "get", "documentation"};
  const auto app = (App *)*state;
  Routing routing = {};

  char path[PATH_MAX];
  snprintf(path, PATH_MAX, "%s/main.db", app->location.storage);

  FILE * table = fopen(path, "r+b");
  TableHeaderScheme original = {};
  fread(&original, sizeof(original), 1, table);

  TableHeaderScheme corrupted = original;
  corrupted.CRC32 = 0;
  rewind(table);
  fwrite(&corrupted, sizeof(corrupted), 1, table);
  fflush(table);
  fclose(table);

  const int status = validator_get(argc - 1, argv + 1, &routing, *app);

  table = fopen(path, "r+b");
  rewind(table);
  fwrite(&original, sizeof(original), 1, table);
  fclose(table);

  assert_false(status);
  assert_int_equal(routing.code, EX_IOERR);
  assert_string_equal(routing.message, STASH_MSG_HEADER_CORRUPTED);
}

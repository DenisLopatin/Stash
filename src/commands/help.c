#include "help.h"

#include <stdio.h>

void help([[maybe_unused]] int argc, [[maybe_unused]] const char * const argv[], [[maybe_unused]] handler handler) {
  const char * const message =
      "Example usage:\n\n"

      "\tWorking with tables:\n"

      "\t\tstash use [table] — select table\n"
      "\t\tstash create [table] — create new table\n"
      "\t\tstash delete [table] — clears the table\n"
      "\t\tstash drop [table] — drop table\n"
      "\t\tstash restore — restore data from history in table\n"
      "\t\tstash rename [name] — rename table\n"
      "\t\tstash migrate [origin] [destination] — migrate table from origin to destination\n"
      "\t\tstash info [:table] — get table(s) info\n"
      "\t\t\tstash info\n"
      "\t\t\tstash info table\n"
      "\t\tstash view [:table] — view current or any table\n"
      "\t\t\tstash view table\n\n"

      "\tWorking with keys:\n"

      "\t\tstash get [key] — get key from table\n"
      "\t\tstash put [key] [value] — put value by key\n"
      "\t\tstash remove [key] — remove key from table\n\n"

      "\tShow commands:\n"

      "\t\tstash show tables — show all tables\n"
      "\t\tstash show history — show history logs\n"

      "\tRewind commands:\n"

      "\t\tstash redo — redo last command\n"
      "\t\tstash undo — undo last command\n\n"

      "\tOptimization commands:\n"

      "\t\tstash optimize [:table] — optimize table(s)\n"
      "\t\t\tstash optimize\n"
      "\t\t\tstash optimize table\n"
      "\t\tstash clean [:key] — deletes key duplicate from table\n"
      "\t\t\tstash clean\n"
      "\t\t\tstash clean key\n\n"

      "\tExport commands:\n"

      "\t\tstash export [table] [path] [--ext] — export table\n"
      "\t\t\tstash export table /home/user/filename --tar\n"
      "\t\t\tstash export table /home/user/filename --json\n\n"

      "\tConfiguration commands:\n"

      "\t\tstash config [parameter] [value] — sets up personal data\n"
      "\t\t\tstash config name username — sets up user name\n\n"

      "\tAdditionally commands:\n"

      "\t\tstash help — example cli usage\n"
      "\t\t\tstash -h\n"
      "\t\t\tstash --help\n"
      "\t\tstash version — view stash current version\n"
      "\t\t\tstash -v\n"
      "\t\t\tstash --version\n"
      "\t\tstash inspire — a little philosophy?";

  puts(message);
}

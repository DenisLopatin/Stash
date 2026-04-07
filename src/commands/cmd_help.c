#include "cmd_help.h"

#include <stdio.h>
#include <sysexits.h>

#include "colors.h"

int cmd_help([[maybe_unused]] int argc, [[maybe_unused]] const char * const argv[], [[maybe_unused]] const App app) {
  const char * const message =
      ANSI_COLOR_MAGENTA "Example usage:\n\n" ANSI_COLOR_RESET

      ANSI_COLOR_GREEN "\tWorking with tables:\n" ANSI_COLOR_RESET

                         "\t\tstash use [table] — select table\n"
                         "\t\tstash create [table] — create new table\n"
                         "\t\tstash delete [table] — clears the table\n"
                         "\t\tstash drop [table] — drop table\n"
                         "\t\tstash restore [table] — restore data from history in table\n"
                         "\t\tstash rename [name] — rename table\n"
                         "\t\tstash migrate [origin] [destination] — migrate table from origin to destination\n"
                         "\t\tstash view [:table] — view current or any table\n"
                         "\t\t\tstash view\n\n"
                         "\t\t\tstash view [table]\n\n"
                         "\t\tstash info [:table] — get table(s) info\n"
                         "\t\t\tstash info\n"
                         "\t\t\tstash info [table]\n"

      ANSI_COLOR_GREEN "\tWorking with keys:\n" ANSI_COLOR_RESET

                         "\t\tstash get [key] — get key from table\n"
                         "\t\tstash put [key] [value] — put value by key\n"
                         "\t\tstash remove [key] — remove key from table\n\n"
                         "\t\tstash open [key] [:position] — open in browser\n"
                         "\t\t\tstash open [key]\n"
                         "\t\t\tstash open [key] [position]\n"

      ANSI_COLOR_GREEN "\tShow commands:\n" ANSI_COLOR_RESET

                         "\t\tstash show tables — show all tables\n"
                         "\t\tstash show history — show history logs\n"
                         "\t\tstash show logs — show app logs\n"

      ANSI_COLOR_GREEN "\tRewind commands:\n" ANSI_COLOR_RESET

                         "\t\tstash redo — redo last command\n"
                         "\t\tstash undo — undo last command\n\n"

      ANSI_COLOR_GREEN "\tOptimization commands:\n" ANSI_COLOR_RESET

                         "\t\tstash optimize [:table] — optimize table(s)\n"
                         "\t\t\tstash optimize\n"
                         "\t\t\tstash optimize table\n"
                         "\t\tstash clean [:key] — deletes key duplicate from table\n"
                         "\t\t\tstash clean\n"
                         "\t\t\tstash clean [key]\n\n"

      ANSI_COLOR_GREEN "\tExport commands:\n" ANSI_COLOR_RESET

                         "\t\tstash export [table] [path] [--ext] — export table\n"
                         "\t\t\tstash export [table] /home/user/filename --tar\n"
                         "\t\t\tstash export [table] /home/user/filename --json\n\n"

      ANSI_COLOR_GREEN "\tConfiguration commands:\n" ANSI_COLOR_RESET

                         "\t\tstash config [parameter] [value] — sets up personal data\n"
                         "\t\t\tstash config [name] [username] — sets up user name\n\n"

      ANSI_COLOR_GREEN "\tAdditionally commands:\n" ANSI_COLOR_RESET

                         "\t\tstash help — example cli usage\n"
                         "\t\t\tstash -h\n"
                         "\t\t\tstash --help\n"
                         "\t\tstash version — view stash current version\n"
                         "\t\t\tstash -v\n"
                         "\t\t\tstash --version\n"
                         "\t\tstash inspire — a little philosophy?";

  puts(message);

  return EX_OK;
}

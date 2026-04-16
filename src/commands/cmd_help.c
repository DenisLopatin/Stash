#include "cmd_help.h"

#include <stdio.h>
#include <sysexits.h>

#include "colors.h"

int cmd_help([[maybe_unused]] int argc, [[maybe_unused]] const char * const argv[], [[maybe_unused]] const App app) {
  const char * const message =
      ANSI_COLOR_MAGENTA "Example usage:\n\n" ANSI_COLOR_RESET

      ANSI_COLOR_GREEN "\tWorking with tables:\n" ANSI_COLOR_RESET

                         "\t\tstash use [table] — select a table\n"
                         "\t\tstash create [table] [:varchar] — create a new table\n"
                         "\t\t\tstash create [table] — create a table with a value length of 40 bytes by default\n"
                         "\t\t\tstash create [table] --varchar=64 — create a table with a value length of 40 bytes\n"
                         "\t\t\tstash create [table] --varchar=128 — create a table with a value length of 64 bytes\n"
                         "\t\t\tstash create [table] --varchar=256 — create a table with a value length of 192 bytes\n"
                         "\t\t\tstash create [table] --varchar=512 — create a table with a value length of 448 bytes\n"
                         "\t\t\tstash create [table] --varchar=1024 — create a table with a value length of 960 bytes\n"
                         "\t\tstash delete [table] — delete all values from the table\n"
                         "\t\tstash drop [table] [:force] — destroy the table\n"
                         "\t\t\tstash drop [table] — destroying a table with data archiving by default\n"
                         "\t\t\tstash drop [table] --force — destroying the data along with the table\n"
                         "\t\tstash restore [table] — restoring a table from an archive\n"
                         "\t\tstash rename [table] [name] — rename a table\n"
                         "\t\tstash migrate [origin] [destination] — migrate table from origin to destination\n"
                         "\t\tstash view [:table] — viewing the current or any other table\n"
                         "\t\t\tstash view — viewing the current table\n\n"
                         "\t\t\tstash view [table] — viewing any table\n\n"
                         "\t\tstash info [:table] — getting information about a table(s)\n"
                         "\t\t\tstash info — getting information about a tables\n"
                         "\t\t\tstash info [table] — getting information about a table\n\n"

                         "\t\t\t\texamples:\n"

                         "\t\t\t\tstash create private\n"
                         "\t\t\t\tstash use private\n"
                         "\t\t\t\tstash put token 12345\n"
                         "\t\t\t\tstash delete token\n\n"

                         "\t\t\t\tstash create logs --varchar=1024\n"
                         "\t\t\t\tstash use logs\n"
                         "\t\t\t\tstash put 1776276378889 \"{...big json data}\"\n\n"

                         "\t\t\t\tstash create bookmarks --varchar=256\n"
                         "\t\t\t\tstash use bookmarks\n"
                         "\t\t\t\tstash put gh github.com/username\n"
                         "\t\t\t\tstash put mail gmail.com\n"
                         "\t\t\t\tstash put mail outlook.live.com/mail/\n"
                         "\t\t\t\tstash put \"linked in\" https://www.linkedin.com/\n"
                         "\t\t\t\tstash get \"linked in\"\n"
                         "\t\t\t\tstash open gh\n"
                         "\t\t\t\tstash open mail 2\n\n"

      ANSI_COLOR_GREEN "\tWorking with keys:\n" ANSI_COLOR_RESET

                         "\t\tstash get [key] — get key from the table\n"
                         "\t\tstash put [key] [value] — put value by key in the table\n"
                         "\t\tstash remove [key] — remove key from table\n\n"
                         "\t\tstash open [key] [:position] — open a valid url key in the browser\n"
                         "\t\t\tstash open [key] — open in the browser by displaying the resource\n"
                         "\t\t\tstash open [key] [position] — open in the browser by position (default — first key)\n\n"

                         "\t\t\t\texample:\n\n"

                         "\t\t\t\tstash put url google.com\n"
                         "\t\t\t\tstash put url github.com\n"
                         "\t\t\t\tstash open url\n"
                         "\t\t\t\tstash open url 2\n\n"

      ANSI_COLOR_GREEN "\tShow commands:\n" ANSI_COLOR_RESET

                         "\t\tstash show tables — show all available tables\n"
                         "\t\tstash show history — show the history of commands\n"
                         "\t\tstash show logs — show the application log\n"

      ANSI_COLOR_GREEN "\tRewind commands:\n" ANSI_COLOR_RESET

                         "\t\tstash redo — repeat the last command\n"
                         "\t\tstash undo — cancel the last command\n\n"

      ANSI_COLOR_GREEN "\tOptimization commands:\n" ANSI_COLOR_RESET

                         "\t\tstash optimize [:table] — defragmentation of occupied space\n"
                         "\t\t\tstash optimize — defragmentation of all existing tables\n"
                         "\t\t\tstash optimize [table] — defragmentation of a specific table\n"
                         "\t\tstash clean [:key] — delete all duplicate values\n"
                         "\t\t\tstash clean\n — delete all duplicate values for all keys\n"
                         "\t\t\tstash clean [key] — delete all duplicate values for the key\n\n"

      ANSI_COLOR_GREEN "\tExport commands:\n" ANSI_COLOR_RESET

                         "\t\tstash export [table] [path] [--ext] — export tables along the way in the format\n"
                         "\t\t\tstash export [table] [path] --tar — export tables as tar.gz\n"
                         "\t\t\tstash export [table] [path] --json — export tables as json\n\n"

                         "\t\t\t\texample:\n\n"

                         "\t\t\t\tstash create table personal\n"
                         "\t\t\t\tstash use personal\n"
                         "\t\t\t\tstash put city Moscow\n"
                         "\t\t\t\tstash export personal /home/user/filename --tar\n"
                         "\t\t\t\tstash export personal /home/user/filename --json\n\n"

      ANSI_COLOR_GREEN "\tConfiguration commands:\n" ANSI_COLOR_RESET

                         "\t\tstash config [parameter] [value] — installing configuration data\n"
                         "\t\t\tstash config name [username] — sets the user's name\n\n"
                         "\t\t\tstash config history enable — set the enabled command history\n\n"
                         "\t\t\tstash config history disable — set the disable command history\n\n"
                         "\t\t\tstash config history [limit] — set the limit for command history (default 500)\n\n"
                         "\t\t\tstash config tables [limit] — set the limit for tables (default 10)\n\n"
                         "\t\t\tstash config tables [size] — set the limit for tables size (default 10MiB)\n\n"
                         "\t\t\tstash config main [table] — set the main table (default — main)\n\n"

                         "\t\t\t\texample:\n\n"

                         "\t\t\t\texample: stash config name Dan\n"
                         "\t\t\t\texample: stash config history 1500\n"
                         "\t\t\t\texample: stash config tables 100\n"
                         "\t\t\t\texample: stash config tables 100MiB\n"
                         "\t\t\t\texample: stash config tables 100MB\n\n"

      ANSI_COLOR_GREEN "\tAdditionally commands:\n" ANSI_COLOR_RESET

                         "\t\tstash help — get information about the app's operation\n"
                         "\t\t\tstash -h\n"
                         "\t\t\tstash --help\n"
                         "\t\tstash version — view stash current version\n"
                         "\t\t\tstash -v\n"
                         "\t\t\tstash --version\n"
                         "\t\tstash inspire — a little philosophy?";

  puts(message);

  return EX_OK;
}

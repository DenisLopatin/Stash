#pragma once

#include "common_messages.h"

#define STASH_VALIDATOR_VALIDATION_ERROR "Validation error";

#define STASH_VALIDATOR_MSG_CONFIG_NAME_TOO_LONG "The maximum length of a user name cannot exceed 50 bytes."
#define STASH_VALIDATOR_MSG_CONFIG_HISTORY_INVALID                                              \
  "Incorrect `history` argument has been passed. Expected `enable`, `disable` or numeric value" \
  "greater than 0 and less than 100000"
#define STASH_VALIDATOR_MSG_CONFIG_TABLES_LIMIT \
  "The maximum size of tables is 100MiB, and the maximum number of tables is 100."
#define STASH_VALIDATOR_MSG_CONFIG_TABLES_SIZE_SUFFIX \
  "The correct designations for setting the table size are mebibytes: MiB or MB"
#define STASH_VALIDATOR_MSG_CONFIG_UNKNOWN_DIRECTIVE \
  "Incorrect command provided. Please see `stash help` for more details"

#define STASH_VALIDATOR_MSG_CREATE_VARCHAR_FORMAT "The passed argument is incorrect: it should be `varchar=[size]`."
#define STASH_VALIDATOR_MSG_CREATE_VARCHAR_NUMERIC "The passed argument is incorrect: it should be numeric value."
#define STASH_VALIDATOR_MSG_CREATE_VARCHAR_ALLOWED \
  "The passed argument is incorrect: it should be numeric value like 0, 64, 128, 256."
#define STASH_VALIDATOR_MSG_CREATE_TABLE_LENGTH_EXCEEDED "The table exceed the maximum possible length."
#define STASH_VALIDATOR_MSG_CREATE_TABLE_LENGTH_UNACCEPTABLE "The table cannot be shorter than one character."
#define STASH_VALIDATOR_MSG_CREATE_PATH_LENGTH_EXCEEDED "The path exceed the maximum possible length."

#define STASH_VALIDATOR_MSG_DROP_FORCE_EXPECTED "Incorrect argument was passed, expected `--force`"
#define STASH_VALIDATOR_MSG_DROP_PRIMARY "The primary table cannot be dropped."

#define STASH_VALIDATOR_MSG_EXPORT_DIR_NOT_EXISTS "Export directory is not exists."
#define STASH_VALIDATOR_MSG_EXPORT_EXTENSION_INVALID "Incorrect extension, available: --tar, --json."

#define STASH_VALIDATOR_MSG_MAIN_TABLE_RENAME_DISALLOW "Can't rename the main table."

#define STASH_VALIDATOR_MSG_HELP_INVALID "Incorrect argument passed for the command, allowed: `help`, `--help` or `-h`."

#define STASH_VALIDATOR_MSG_MIGRATE_ORIGIN_SHOULD_NOT_BE_EQUAL_DEST \
  "The origin table is not to be equal destination table."
#define STASH_VALIDATOR_MSG_MIGRATE_ORIGIN_NOT_EXISTS "The origin table is not exists."
#define STASH_VALIDATOR_MSG_MIGRATE_DEST_NOT_EXISTS "The destination table is not exists."

#define STASH_VALIDATOR_MSG_RESTORE_NOT_ARCHIVED "The table was not archived"

#define STASH_VALIDATOR_MSG_SEARCH_REGEX_INVALID "The regular expression is not valid."

#define STASH_VALIDATOR_MSG_SHOW_INVALID "Incorrect argument, allowed: tables, history or logs."

#define STASH_VALIDATOR_MSG_TABLE_LIMIT_EXCEEDED "Incorrect argument, allowed: tables, history or logs."

#define STASH_VALIDATOR_MSG_HISTORY_METADATA_ERROR \
  "Error reading command history file metadata: `/.config/stash/.history`."
#define STASH_VALIDATOR_MSG_HISTORY_EMPTY "You don't have any commands in your history."

#include "routes.h"

#include "cmd_clean.h"
#include "cmd_config.h"
#include "cmd_create.h"
#include "cmd_delete.h"
#include "cmd_drop.h"
#include "cmd_export.h"
#include "cmd_get.h"
#include "cmd_help.h"
#include "cmd_info.h"
#include "cmd_inspire.h"
#include "cmd_migrate.h"
#include "cmd_open.h"
#include "cmd_optimize.h"
#include "cmd_put.h"
#include "cmd_redo.h"
#include "cmd_remove.h"
#include "cmd_rename.h"
#include "cmd_restore.h"
#include "cmd_show.h"
#include "cmd_undo.h"
#include "cmd_use.h"
#include "cmd_version.h"
#include "cmd_view.h"
#include "validator_create.h"
#include "validator_delete.h"
#include "validator_drop.h"
#include "validator_info.h"
#include "validator_migrate.h"
#include "validator_rename.h"
#include "validator_restore.h"
#include "validator_use.h"
#include "validator_view.h"

const Routes routes[] = {
    {"use", cmd_use, validator_use},
    {"create", cmd_create, validator_create},
    {"delete", cmd_delete, validator_delete},
    {"drop", cmd_drop, validator_drop},
    {"restore", cmd_restore, validator_restore},
    {"rename", cmd_rename, validator_rename},
    {"migrate", cmd_migrate, validator_migrate},
    {"info", cmd_info, validator_info},
    {"view", cmd_view, validator_view},

    {"get", cmd_get},
    {"open", cmd_open},
    {"put", cmd_put},
    {"remove", cmd_remove},

    {"show", cmd_show},

    {"redo", cmd_redo},
    {"undo", cmd_undo},

    {"optimize", cmd_optimize},
    {"clean", cmd_clean, nullptr},

    {"export", cmd_export},

    {"config", cmd_config},

    {"help", cmd_help},
    {"-h", cmd_help},
    {"--help", cmd_help},
    {"version", cmd_version},
    {"-v", cmd_version},
    {"--version", cmd_version},
    {"inspire", cmd_inspire},
};

const int routes_size = sizeof(routes) / sizeof(routes[0]);

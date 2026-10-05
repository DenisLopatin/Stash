#include "routes.h"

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
#include "cmd_search.h"
#include "cmd_show.h"
#include "cmd_undo.h"
#include "cmd_use.h"
#include "cmd_version.h"
#include "cmd_view.h"
#include "validator_config.h"
#include "validator_create.h"
#include "validator_delete.h"
#include "validator_drop.h"
#include "validator_export.h"
#include "validator_get.h"
#include "validator_help.h"
#include "validator_info.h"
#include "validator_inspire.h"
#include "validator_migrate.h"
#include "validator_open.h"
#include "validator_optimize.h"
#include "validator_put.h"
#include "validator_redo.h"
#include "validator_remove.h"
#include "validator_rename.h"
#include "validator_restore.h"
#include "validator_search.h"
#include "validator_show.h"
#include "validator_undo.h"
#include "validator_use.h"
#include "validator_version.h"
#include "validator_view.h"

const Routes routes[] = {
    {.route = "use",       .executor = cmd_use,      .validator = validator_use     },
    {.route = "create",    .executor = cmd_create,   .validator = validator_create  },
    {.route = "delete",    .executor = cmd_delete,   .validator = validator_delete  },
    {.route = "drop",      .executor = cmd_drop,     .validator = validator_drop    },
    {.route = "restore",   .executor = cmd_restore,  .validator = validator_restore },
    {.route = "rename",    .executor = cmd_rename,   .validator = validator_rename  },
    {.route = "migrate",   .executor = cmd_migrate,  .validator = validator_migrate },
    {.route = "info",      .executor = cmd_info,     .validator = validator_info    },
    {.route = "view",      .executor = cmd_view,     .validator = validator_view    },

    {.route = "get",       .executor = cmd_get,      .validator = validator_get     },
    {.route = "open",      .executor = cmd_open,     .validator = validator_open    },
    {.route = "put",       .executor = cmd_put,      .validator = validator_put     },
    {.route = "remove",    .executor = cmd_remove,   .validator = validator_remove  },
    {.route = "search",    .executor = cmd_search,   .validator = validator_search  },

    {.route = "show",      .executor = cmd_show,     .validator = validator_show    },

    {.route = "redo",      .executor = cmd_redo,     .validator = validator_redo    },
    {.route = "undo",      .executor = cmd_undo,     .validator = validator_undo    },

    {.route = "optimize",  .executor = cmd_optimize, .validator = validator_optimize},

    {.route = "export",    .executor = cmd_export,   .validator = validator_export  },

    {.route = "config",    .executor = cmd_config,   .validator = validator_config  },

    {.route = "help",      .executor = cmd_help,     .validator = validator_help    },
    {.route = "-h",        .executor = cmd_help,     .validator = validator_help    },
    {.route = "--help",    .executor = cmd_help,     .validator = validator_help    },
    {.route = "version",   .executor = cmd_version,  .validator = validator_version },
    {.route = "-v",        .executor = cmd_version,  .validator = validator_version },
    {.route = "--version", .executor = cmd_version,  .validator = validator_version },
    {.route = "inspire",   .executor = cmd_inspire,  .validator = validator_inspire },
};

const int routes_size = sizeof(routes) / sizeof(routes[0]);

#include "routes.h"

#include "clean.h"
#include "config.h"
#include "create.h"
#include "delete.h"
#include "drop.h"
#include "export.h"
#include "get.h"
#include "help.h"
#include "info.h"
#include "inspire.h"
#include "migrate.h"
#include "optimize.h"
#include "put.h"
#include "redo.h"
#include "remove.h"
#include "rename.h"
#include "restore.h"
#include "show.h"
#include "undo.h"
#include "use.h"
#include "version.h"
#include "view.h"

const Routes routes[] = {
    {"use",       use     },
    {"create",    create  },
    {"delete",    delete  },
    {"drop",      drop    },
    {"restore",   restore },
    {"rename",    rename  },
    {"migrate",   migrate },
    {"info",      info    },
    {"view",      view    },

    {"get",       get     },
    {"put",       put     },
    {"remove",    remove  },

    {"show",      show    },

    {"redo",      redo    },
    {"undo",      undo    },

    {"optimize",  optimize},
    {"clean",     clean   },

    {"export",    export  },

    {"config",    config  },

    {"help",      help    },
    {"-h",        help    },
    {"--help",    help    },
    {"version",   version },
    {"-v",        version },
    {"--version", version },
    {"inspire",   inspire },
};

const int routes_size = sizeof(routes) / sizeof(routes[0]);

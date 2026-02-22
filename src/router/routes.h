#pragma once

#include "clean.h"
#include "executor.h"
#include "help.h"
#include "put.h"
#include "version.h"

typedef struct {
  const char * const route;
  executor executor;
} Routes;

static const Routes routes[] = {
    {"clean",     clean   },
    {"config",    config  },
    {"create",    create  },
    {"delete",    delete  },
    {"drop",      drop    },
    {"export",    export  },
    {"get",       get     },
    {"info",      info    },
    {"inspire",   inspire },
    {"migrate",   migrate },
    {"optimize",  optimize},
    {"put",       put     },
    {"redo",      redo    },
    {"remove",    remove  },
    {"rename",    rename  },
    {"restore",   restore },
    {"show",      show    },
    {"undo",      undo    },
    {"use",       use     },
    {"view",      view    },
    {"version",   version },
    {"-v",        version },
    {"--version", version },
    {"help",      help    },
    {"-h",        help    },
    {"--help",    help    }
};

static const int routes_size = sizeof(Routes);

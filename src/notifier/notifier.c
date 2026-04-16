#include "notifier.h"

#include <sysexits.h>

const Notifier notifier = {
    {"There is not enough memory to execute the command.",    EX_OSERR    },
    {"Cannot reallocate memory for entity.",                  EX_OSERR    },

    {"Incorrect number of arguments passed for the command.", EX_USAGE    },
    {"You do not have permission to manipulate this table.",  EX_NOPERM   },
    {"The table is already exists.",                          EX_CANTCREAT},
    {"The table was not found.",                              EX_NOINPUT  },
    {"The origin table was not found.",                       EX_NOINPUT  },
    {"The destination table was not found.",                  EX_NOINPUT  },
    {"The table exceed the maximum possible length.",         EX_USAGE    },
    {"The path exceed the maximum possible length.",          EX_USAGE    },
    {"The passed argument is incorrect.",                     EX_USAGE    },
};

#include "notifier.h"

#include <sysexits.h>

const Notifier notifier = {
    {"There is not enough memory to execute the command.",    _SYSEXITS_H },
    {"Cannot reallocate memory for entity.",                  _SYSEXITS_H },

    {"Incorrect number of arguments passed for the command.", _SYSEXITS_H },
    {"You do not have permission to manipulate this table.",  EX_NOPERM   },
    {"The table is already exists.",                          EX_CANTCREAT},
    {"The table was not found.",                              EX_CANTCREAT},
    {"The origin table was not found.",                       EX_CANTCREAT},
    {"The destination table was not found.",                  EX_CANTCREAT},
    {"The table exceed the maximum possible length.",         _SYSEXITS_H },
    {"The path exceed the maximum possible length.",          _SYSEXITS_H },
};

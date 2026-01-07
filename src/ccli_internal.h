
#ifndef CCLI_PRIVATE_H
#define CCLI_PRIVATE_H

#include <common.h>
#include <stddef.h> /* size_t */
#include "../include/ccli/ccli.h"


struct CCLI_COMMAND_SPEC {
    const char *name;
    const char *description;
    HandlerFn handler;
};



struct CCLI {
    Arena arena; 
    HashMap *command_map;
    CCLI_COMMAND_SPEC **spec_list;

    size_t command_count;

    const char *name;
    const char *description;
} ;

#endif /* CCLI_H */

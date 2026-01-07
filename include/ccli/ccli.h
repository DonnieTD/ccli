#ifndef CCLI_H
#define CCLI_H

#include <common.h>
#include <stddef.h> /* size_t */

/*
============================================================
 ccli — Public API
============================================================

 Easy cli library

 This module depends on common for commoning
============================================================
*/

/*
------------------------------------------------------------
 Methods
------------------------------------------------------------
*/

typedef bool (*HandlerFn)(int argc, char **argv);

typedef struct CCLI_COMMAND_SPEC CCLI_COMMAND_SPEC;
typedef struct CCLI CCLI;


CCLI *ccli_create(const char *name,
                  const char *description);

bool ccli_add_command(CCLI *cli,
                      const char *name,
                      const char *description,
                      HandlerFn handler);

int ccli_run(CCLI *cli, int argc, char **argv);


#endif /* CCLI_H */

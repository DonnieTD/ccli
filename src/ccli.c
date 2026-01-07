#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "./ccli_internal.h"

/* ============================================================
   Creation
   ============================================================ */

CCLI *ccli_create(const char *name, const char *description)
{
    CCLI *cli;

    cli = calloc(1, sizeof *cli);
    if (!cli)
        return NULL;

    cli->name = name;
    cli->description = description;
    cli->command_count = 0;

    arena_init(&cli->arena, 64 * 1024, 64 * 1024);

    cli->command_map = hashmap_create(&cli->arena, 64);

    /* initial spec list capacity */
    cli->spec_list = arena_alloc(&cli->arena,
                                 64 * sizeof *cli->spec_list);
    if (!cli->spec_list)
        return NULL;

    return cli;
}

/* ============================================================
   Usage generation (uses spec_list ONLY)
   ============================================================ */

char *derive_usage_from_specs(CCLI *cli)
{
    size_t i;
    char *out;
    char *p;

    /* fixed buffer for v0 */
    out = arena_alloc(&cli->arena, 4096);
    if (!out)
        return NULL;

    p = out;
    *p = '\0';

    /* Header */
    if (cli->name) {
        strcpy(p, cli->name);
        p += strlen(p);
    }
    strcpy(p, ":\n");
    p += 2;

    if (cli->description) {
        strcpy(p, cli->description);
        p += strlen(p);
    }

    strcpy(p, "\n\nCommands:\n\n");
    p += strlen("\n\nCommands:\n\n");

    /* For each command spec */
    for (i = 0; i < cli->command_count; i++) {
        CCLI_COMMAND_SPEC *spec = cli->spec_list[i];

        strcpy(p, "  ");
        p += 2;

        strcpy(p, spec->name);
        p += strlen(p);

        strcpy(p, "\n    ");
        p += 5;

        strcpy(p, spec->description);
        p += strlen(p);

        strcpy(p, "\n\n");
        p += 2;
    }

    return out;
}

/* ============================================================
   Command registration
   ============================================================ */

bool ccli_add_command(CCLI *cli,
                      const char *name,
                      const char *description,
                      HandlerFn handler)
{
    CCLI_COMMAND_SPEC *spec;

    spec = arena_alloc(&cli->arena, sizeof *spec);
    if (!spec)
        return false;

    spec->name = name;
    spec->description = description;
    spec->handler = handler;

    /* router */
    hashmap_put(cli->command_map, name, spec);

    /* documentation / enumeration */
    cli->spec_list[cli->command_count++] = spec;

    return true;
}

/* ============================================================
   Dispatch
   ============================================================ */

int ccli_run(CCLI *cli, int argc, char **argv)
{
    CCLI_COMMAND_SPEC *spec;
    char *usage;

    /* no args → print usage */
    if (argc < 2) {
        usage = derive_usage_from_specs(cli);
        if (usage)
            puts(usage);
        return 0;
    }

    /* route */
    spec = hashmap_get(cli->command_map, argv[1]);
    if (!spec) {
        fprintf(stderr, "Unknown command: %s\n\n", argv[1]);
        usage = derive_usage_from_specs(cli);
        if (usage)
            puts(usage);
        return 1;
    }

    /* dispatch */
    return spec->handler(argc - 1, argv + 1) ? 0 : 1;
}

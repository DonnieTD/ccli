#include <stdio.h>
#include <string.h>

#include "../include/ccli/ccli.h"

/* ============================================================
   Command handlers
   ============================================================ */

static bool cmd_hello(int argc, char **argv)
{
    if (argc > 1) {
        printf("Hello, %s!\n", argv[1]);
    } else {
        printf("Hello!\n");
    }
    return true;
}

static bool cmd_echo(int argc, char **argv)
{
    int i;
    for (i = 1; i < argc; i++) {
        printf("%s", argv[i]);
        if (i + 1 < argc)
            printf(" ");
    }
    printf("\n");
    return true;
}

static bool cmd_version(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    printf("ccli demo version 0.1\n");
    return true;
}

/* ============================================================
   main
   ============================================================ */

int main(int argc, char **argv)
{
    CCLI *cli;

    cli = ccli_create(
        "demo-cli",
        "Small demo CLI using ccli (command router)"
    );

    if (!cli) {
        fprintf(stderr, "Failed to create CLI\n");
        return 1;
    }

    ccli_add_command(
        cli,
        "hello",
        "Print a greeting (optionally takes a name)",
        cmd_hello
    );

    ccli_add_command(
        cli,
        "echo",
        "Echo all arguments back to stdout",
        cmd_echo
    );

    ccli_add_command(
        cli,
        "version",
        "Print version information",
        cmd_version
    );

    return ccli_run(cli, argc, argv);
}

Absolutely. Here’s a **clean, honest README** that matches what `ccli` actually is and how it’s meant to be used — no framework hype, no lies.

You can drop this straight into `ReadMe.md`.

---

# ccli

**ccli** is a small C library for building command-line tools using a **router-style** design.

It lets you:

* define commands as simple functions
* register them by name
* dispatch based on `argv[1]`
* automatically derive usage/help text

There is **no framework**, **no DSL**, and **no hidden lifecycle**.
Just routing.

---

## Design goals

* **Minimal public API** (3 functions)
* **No global state**
* **No heap management for users**
* **Fast dispatch** via hash map
* **Simple usage generation**
* **C89 compatible**

Internally, `ccli` uses:

* an arena allocator for lifetime management
* a hash map for O(1) command routing
* a flat list for deterministic help output

None of this leaks into the public API.

---

## Public API

```c
typedef struct CCLI CCLI;

typedef bool (*HandlerFn)(int argc, char **argv);

CCLI *ccli_create(const char *name, const char *description);

bool ccli_add_command(CCLI *cli,
                      const char *name,
                      const char *description,
                      HandlerFn handler);

int ccli_run(CCLI *cli, int argc, char **argv);
```

That’s it.

---

## Basic usage

### 1. Define command handlers

```c
#include <stdio.h>
#include <stdbool.h>

static bool cmd_hello(int argc, char **argv)
{
    if (argc > 1)
        printf("Hello, %s!\n", argv[1]);
    else
        printf("Hello!\n");

    return true;
}
```

Handlers receive `argc/argv` just like `main`, and return `true` on success.

---

### 2. Create and configure the CLI

```c
#include <ccli/ccli.h>

int main(int argc, char **argv)
{
    CCLI *cli = ccli_create(
        "demo-cli",
        "Small demo CLI using ccli"
    );

    ccli_add_command(
        cli,
        "hello",
        "Print a greeting",
        cmd_hello
    );

    return ccli_run(cli, argc, argv);
}
```

---

### 3. Run it

```sh
$ ./demo-cli
demo-cli:
Small demo CLI using ccli

Commands:

  hello
    Print a greeting
```

```sh
$ ./demo-cli hello world
Hello, world!
```

```sh
$ ./demo-cli wat
Unknown command: wat

demo-cli:
Small demo CLI using ccli

Commands:

  hello
    Print a greeting
```

---

## What ccli is (and is not)

**ccli is:**

* a command router
* a thin abstraction over `argv`
* suitable for small and medium CLI tools

**ccli is not:**

* a flag parser
* a subcommand framework
* a config system
* a lifecycle manager

Those can be layered on top if you want — they are not baked in.

---

## Build notes

`ccli` builds as a static library:

```sh
make
```

A demo CLI using `cli/cli.c` can be built separately:

```sh
make cli
```

The demo binary links against:

* `libccli.a`
* `giga-arena`
* `giga-hash-map`
* `common`

---

## Philosophy

`ccli` follows a simple rule:

> **Routing should be explicit.
> Configuration should be data.
> Control flow should be obvious.**

If you can read `main`, you can understand the CLI.

---

## Status

* Minimal API: stable
* Demo CLI: working
* Intended for embedding, not frameworks

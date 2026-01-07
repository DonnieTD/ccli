# ============================================================
# Giga Hash Map — static library + benchmark (C89)
# ============================================================

CC      ?= cc
AR      ?= ar
ARFLAGS := rcs
CFLAGS  := -std=c89 -O2 -Wall -Wextra -Wpedantic


# ------------------------------------------------------------
# Paths
# ------------------------------------------------------------

ARENA_DIR  := ../giga-arena
ARENA_INC  := $(ARENA_DIR)/include
ARENA_LIB  := $(ARENA_DIR)/dist/libgiga-arena.a

HASH_MAP_DIR  := ../giga-hash-map
HASH_MAP_INC  := $(HASH_MAP_DIR)/include
HASH_MAP_LIB  := $(HASH_MAP_DIR)/dist/libgiga-hashmap.a

COMMON_DIR  := ../common
COMMON_INC  := $(COMMON_DIR)/include
COMMON_LIB  := $(COMMON_DIR)/dist/libcommon.a

SRC_DIR    := src
INC_DIR    := include

BUILD_DIR  := build
DIST_DIR   := dist

LIB        := $(DIST_DIR)/libccli.a

CLI_SRC := cli/cli.c
CLI_BIN := ccli

# ------------------------------------------------------------
# Sources
# ------------------------------------------------------------

CCLI_SRC := $(SRC_DIR)/ccli.c
CCLI_OBJ := $(BUILD_DIR)/ccli.o


CFLAGS := \
	-std=c89 \
	-Wall \
	-Wextra \
	-Wpedantic \
	-Werror \
	-Wdeclaration-after-statement \
	-Wc99-compat \
	-Wc99-extensions \
	-g \
	-Isrc \
	-I../giga-arena/include \
	-I../giga-hash-map/include \
	-I../common/src

# ------------------------------------------------------------
# Default
# ------------------------------------------------------------

.PHONY: all
all: lib 

# ------------------------------------------------------------
# Objects
# ------------------------------------------------------------

$(CCLI_OBJ): $(CCLI_SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@


# ------------------------------------------------------------
# Static library
# ------------------------------------------------------------

$(LIB): $(CCLI_OBJ) | $(DIST_DIR)
	$(AR) $(ARFLAGS) $@ $(CCLI_OBJ)

.PHONY: lib
lib: $(LIB)


# ------------------------------------------------------------
# CCLI CLI build /cli.c that uses ccli
# ------------------------------------------------------------

.PHONY: build
build: $(LIB)
	$(CC) $(CFLAGS) $(INCLUDES) \
		$(CLI_SRC) \
		$(LIB) \
		$(ARENA_LIB) \
		$(HASH_MAP_LIB) \
		$(COMMON_LIB) \
		-o $(CLI_BIN)

CC          := clang
CFLAGS_BASE := -g -O0 -std=c99 -Wall -Wextra -Wno-missing-braces -MMD -MP
LDFLAGS     := -fuse-ld=lld
TARGET_NAME := aoc26

ifeq ($(OS),Windows_NT)
    EXE     := .exe
    OS_NAME := windows
    CFLAGS  := $(CFLAGS_BASE) -gcodeview
    MKDIR    = if not exist "$(subst /,\,$1)" mkdir "$(subst /,\,$1)"
    RM       = rmdir /S /Q "$(subst /,\,$1)" 2>nul || exit 0
    RUN_CMD  = $(subst /,\,./$(TARGET))
    LDFLAGS += -Wl,/debug
else
    EXE     :=
    OS_NAME := linux
    CFLAGS  := $(CFLAGS_BASE)
    MKDIR    = mkdir -p "$1"
    RM       = rm -rf "$1"
    RUN_CMD  = ./$(TARGET)
endif

OBJ_DIR := obj/$(OS_NAME)
BIN_DIR := bin/$(OS_NAME)
TARGET  := $(BIN_DIR)/$(TARGET_NAME)$(EXE)

SRCS    := main.c $(wildcard solutions/*.c)
OBJS    := $(patsubst %.c,$(OBJ_DIR)/%.o,$(SRCS))
DEPS    := $(OBJS:.o=.d)

.PHONY: all clean clean-all run

all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	@$(call MKDIR,$(dir $@))
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR) $(OBJ_DIR):
	$(call MKDIR,$@)

run: $(TARGET)
	$(RUN_CMD)

clean:
	$(call RM,$(OBJ_DIR))
	$(call RM,$(BIN_DIR))

clean-all:
	$(call RM,obj)
	$(call RM,bin)

-include $(DEPS)
# Makefile for sovik and libsovik.
#
# Build libsovik as a static library and link it against
# the frontend. All generated files are kept under build/
# except the executable itself.
#
# PREFIX and DESTDIR can be overridden at installation.

CC := clang
AR := llvm-ar

TARGET := sovik

SRC_DIR := src
BUILD_DIR := build
LIB_DIR := lib

SOURCES := $(wildcard $(SRC_DIR)/*.c)
CLI_OBJECTS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))

LIB_SRC := $(wildcard $(LIB_DIR)/*.c)
LIB_OBJECTS := $(patsubst $(LIB_DIR)/%.c,$(BUILD_DIR)/$(LIB_DIR)/%.o,$(LIB_SRC))
LIB_TARGET := $(BUILD_DIR)/libsovik.a

DEPS := $(CLI_OBJECTS:.o=.d) $(LIB_OBJECTS:.o=.d)

CPPFLAGS := -Iinclude
CFLAGS := -std=c17 -Wall -Wextra -Wpedantic -Wmissing-prototypes -Wstrict-prototypes -O2 \
		  -fcolor-diagnostics -Wshadow

LDFLAGS := -fuse-ld=lld
LDLIBS :=

PREFIX ?= /usr/local
BINDIR := $(PREFIX)/bin

all: $(TARGET)

$(TARGET): $(CLI_OBJECTS) $(LIB_TARGET)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(LIB_TARGET): $(LIB_OBJECTS)
	$(AR) rcs $@ $^

$(BUILD_DIR)/$(LIB_DIR)/%.o: $(LIB_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

install: $(TARGET)
	install -Dm755 $(TARGET) $(DESTDIR)$(BINDIR)/$(TARGET)

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/$(TARGET)

.PHONY: all run clean install uninstall

-include $(DEPS)

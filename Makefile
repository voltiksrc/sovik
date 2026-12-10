# Makefile for sovik and libsovik

CC := clang
AR := llvm-ar

CLI_DIR := cli
LIB_DIR := lib
BUILD_DIR := build

TARGET := $(BUILD_DIR)/sovik
LIB_TARGET := $(BUILD_DIR)/libsovik.a
TEST_TARGET := $(BUILD_DIR)/tests/test_index

CLI_SRC := $(wildcard $(CLI_DIR)/*.c)
LIB_SRC := $(wildcard $(LIB_DIR)/*.c)

CLI_OBJECTS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(CLI_SRC))
LIB_OBJECTS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(LIB_SRC))
TEST_OBJECT := $(BUILD_DIR)/tests/test_index.o

DEPS := $(CLI_OBJECTS:.o=.d) $(LIB_OBJECTS:.o=.d) $(TEST_OBJECT:.o=.d)

CPPFLAGS := -Iinclude -D_POSIX_C_SOURCE=200809L
CFLAGS := -std=c17 -Wall -Wextra -Wpedantic -Wmissing-prototypes \
          -Wstrict-prototypes -O2 -fcolor-diagnostics -Wshadow \
          -Wformat=2 -Wconversion -Wundef -Wvla -Wcast-qual \
          -MMD -MP

LDFLAGS := -fuse-ld=lld
LDLIBS := -lfetch

PREFIX ?= /usr/local
BINDIR := $(PREFIX)/bin
MANDIR := $(PREFIX)/share/man/man8

all: $(TARGET)

$(TARGET): $(CLI_OBJECTS) $(LIB_TARGET)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

# build libsovik separately from the frontend
$(LIB_TARGET): $(LIB_OBJECTS)
	@mkdir -p $(@D)
	$(AR) rcs $@ $^

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

lib: $(LIB_TARGET)
cli: $(TARGET)

$(TEST_TARGET): $(TEST_OBJECT) $(LIB_TARGET)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

test: $(TEST_TARGET)
	./$(TEST_TARGET)

format:
	find cli lib include tests -type f \( -name '*.c' -o -name '*.h' \) -exec clang-format -i {} +

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)

install: $(TARGET)
	install -Dm755 $(TARGET) $(DESTDIR)$(BINDIR)/sovik
	install -Dm644 man/sovik.8 $(DESTDIR)$(MANDIR)/sovik.8

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/sovik
	rm -f $(DESTDIR)$(MANDIR)/sovik.8

.PHONY: all lib cli test format run clean install uninstall

-include $(DEPS)

CC      ?= cc
CFLAGS  ?= -std=c11 -Wall -Wextra -Wpedantic -O2
CPPFLAGS += -Iinclude
AR      ?= ar

BUILD   := build
LIB     := $(BUILD)/libalum.a

SRCS       := $(wildcard src/*.c)
OBJS       := $(SRCS:src/%.c=$(BUILD)/obj/%.o)
TEST_SRCS  := $(wildcard tests/*.c)
TEST_BIN   := $(BUILD)/test_alum
DEMO_BIN   := $(BUILD)/demo

.PHONY: all test example clean

all: $(LIB)

$(LIB): $(OBJS)
	$(AR) rcs $@ $^

$(BUILD)/obj/%.o: src/%.c | $(BUILD)/obj
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD)/obj:
	mkdir -p $@

$(TEST_BIN): $(TEST_SRCS) $(LIB)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TEST_SRCS) $(LIB) -o $@

test: $(TEST_BIN)
	./$(TEST_BIN)

$(DEMO_BIN): examples/demo.c $(LIB)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LIB) -o $@

example: $(DEMO_BIN)

clean:
	rm -rf $(BUILD)

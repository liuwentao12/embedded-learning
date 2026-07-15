CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Werror

BUILD_DIR := build
DEMO := $(BUILD_DIR)/ring-buffer-demo
TEST := $(BUILD_DIR)/ring-buffer-test
LIB_SOURCE := ring_buffer.c

.PHONY: all demo test clean

all: $(DEMO) $(TEST)

demo: $(DEMO)
	./$(DEMO)

test: $(TEST)
	./$(TEST)

$(DEMO): main.c $(LIB_SOURCE) ring_buffer.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) main.c $(LIB_SOURCE) -o $@

$(TEST): test_ring_buffer.c $(LIB_SOURCE) ring_buffer.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) test_ring_buffer.c $(LIB_SOURCE) -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)

ifndef KERNEL_DIR
$(error KERNEL_DIR is required, for example: make KERNEL_DIR=/path/to/FreeRTOS-Kernel)
endif

CC ?= gcc

CFLAGS ?= -Wall -Wextra -g
CFLAGS += \
	-I. \
	-I$(KERNEL_DIR)/include \
	-I$(KERNEL_DIR)/portable/ThirdParty/GCC/Posix \
	-I$(KERNEL_DIR)/portable/ThirdParty/GCC/Posix/utils

SRC = \
	main.c \
	$(KERNEL_DIR)/tasks.c \
	$(KERNEL_DIR)/queue.c \
	$(KERNEL_DIR)/list.c \
	$(KERNEL_DIR)/timers.c \
	$(KERNEL_DIR)/event_groups.c \
	$(KERNEL_DIR)/stream_buffer.c \
	$(KERNEL_DIR)/portable/MemMang/heap_4.c \
	$(KERNEL_DIR)/portable/ThirdParty/GCC/Posix/port.c \
	$(KERNEL_DIR)/portable/ThirdParty/GCC/Posix/utils/wait_for_event.c

BUILD_DIR := build
TARGET := $(BUILD_DIR)/freertos-demo

all: $(TARGET)

$(TARGET): $(SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) -pthread

$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR)

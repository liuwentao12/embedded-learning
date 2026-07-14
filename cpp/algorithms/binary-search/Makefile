CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
BUILD_DIR := build
TARGET := $(BUILD_DIR)/binary-search

.PHONY: all run clean

all: $(TARGET)

$(TARGET): main.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) main.cpp -o $@

$(BUILD_DIR):
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)

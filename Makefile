CXX ?= c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
BUILD_DIR := build
TARGET := $(BUILD_DIR)/backend_demo
BACKEND_SOURCES := $(wildcard src/*.cpp)
SOURCES := $(BACKEND_SOURCES) examples/backend_demo.cpp
QT_PROJECT := AlchemistQt.pro
QT_BUILD_DIR := $(BUILD_DIR)/qt
QMAKE ?= $(shell command -v qmake6 2>/dev/null || command -v qmake 2>/dev/null)

.PHONY: all clean run qt

all: $(TARGET)

$(TARGET): $(SOURCES) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(TARGET)
	$(TARGET)

qt: | $(QT_BUILD_DIR)
	@if [ -z "$(QMAKE)" ]; then \
		echo "qmake was not found. Install Qt or set QMAKE=/path/to/qmake."; \
		exit 1; \
	fi
	cd $(QT_BUILD_DIR) && $(QMAKE) ../../$(QT_PROJECT) && $(MAKE)

$(QT_BUILD_DIR):
	mkdir -p $(QT_BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)

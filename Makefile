# Convenience wrapper for terminal and Vim users: `make` (or `:make` in Vim)
# configures, builds and runs the app. CMake does the real work.
# `make PRESET=release` does the same with an optimised build.

PRESET ?= debug
BUILD_DIR := $(if $(filter release,$(PRESET)),build-release,build)

.PHONY: run build test clean

run: $(BUILD_DIR)/CMakeCache.txt
	cmake --build --preset $(PRESET) --target run

build: $(BUILD_DIR)/CMakeCache.txt
	cmake --build --preset $(PRESET)

test: build
	ctest --preset $(PRESET)

$(BUILD_DIR)/CMakeCache.txt:
	cmake --preset $(PRESET)

clean:
	cmake -E rm -rf build build-release

# Convenience wrapper for terminal and Vim users: `make` (or `:make` in Vim)
# configures, builds and runs the app. CMake does the real work.

PRESET ?= debug

.PHONY: run build test clean

run: build/CMakeCache.txt
	cmake --build --preset $(PRESET) --target run

build: build/CMakeCache.txt
	cmake --build --preset $(PRESET)

test: build
	ctest --preset $(PRESET)

build/CMakeCache.txt:
	cmake --preset $(PRESET)

clean:
	cmake -E rm -rf build

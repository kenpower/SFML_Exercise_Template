# SFML Exercise Template

A small C++17 starter with an SFML 3 window, a sprite, and Google Test. Move the
sprite with the arrow keys and close the window to quit.

## Requirements

- CMake 3.24 or newer, Git, and a C++17 compiler.
- Internet access on the first configure if dependencies are not installed.
- On Linux, SFML's development dependencies. On Ubuntu/Debian:

  ```sh
  sudo apt-get install libx11-dev libxrandr-dev libxcursor-dev libxi-dev \
    libudev-dev libgl1-mesa-dev libfreetype-dev
  ```

On Windows, install Visual Studio with the **Desktop development with C++**
workload. On macOS, install the Xcode command line tools.

## Build, run and test

From the repository folder, on Linux, macOS or Windows:

```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Run `build/sfml_exercise` on Linux/macOS, or `build/Debug/sfml_exercise.exe`
with Visual Studio. Other generators may put the executable in a different
location. The sprite image is loaded from this source folder, so keep the
repository in place when running the executable.

In Visual Studio, you can also open the folder directly, build the
`sfml_exercise` target and run or debug it. Google Test tests appear in Test
Explorer when the Google Test adapter is installed.

## Dependencies

By default, CMake finds an installed SFML 3 and Google Test first and downloads
SFML 3.0.2 or Google Test 1.15.2 if either is missing. To use a particular
installation, set `CMAKE_PREFIX_PATH`, `SFML_DIR` or `GTest_DIR` when configuring,
for example:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="/path/to/install"
```

For SFML, set `-DSFML_SOURCE=SYSTEM` to require an installed package, or
`-DSFML_SOURCE=FETCH` to force a source build; the default is `AUTO`. Google Test
has the equivalent `GTEST_SOURCE` setting. CMake's
`FETCHCONTENT_SOURCE_DIR_SFML` and `FETCHCONTENT_SOURCE_DIR_GOOGLETEST` can
point to local source checkouts instead of downloading. If using a shared SFML
installation on Windows, its DLLs must be available on `PATH` when running.
Set `-DSFML_STATIC_LIBRARIES=ON` or `OFF` to explicitly choose an installed
static or shared SFML. Use a fresh build directory when changing dependency
sources or compilers.

Set `-DBUILD_TESTING=OFF` to skip Google Test, or `-DBUILD_APP=OFF` to build
and run the tests without SFML.

## Make an exercise

- `src/main.cpp` opens the window and draws `assets/sprite.png`.
- `src/movement.h` contains a small, SFML-independent example to replace or extend.
- `tests/movement_test.cpp` demonstrates testing that code with Google Test.
- The **Build and test** GitHub Actions workflow runs only when manually started
  from the Actions tab; it builds and tests on Linux, macOS, and Windows.

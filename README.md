# SFML Exercise Template

A small C++17 starter with an SFML 3 window, a sprite, and Google Test. Move the
sprite with the arrow keys and close the window to quit!

## Requirements

- CMake 3.24 or newer, Git, and a C++17 compiler.
- SFML 3, installed. On Windows, download it from
  <https://www.sfml-dev.org/download/>, unzip it to `C:/SFML-3.x` (or D:/E:),
  or set the `SFML_SDK` environment variable to wherever you put it. See
  [Dependencies](#dependencies) for other options, including letting CMake
  download it.
- Internet access on the first configure, to download Google Test if it is not
  installed.
- On Linux, SFML's development dependencies. On Ubuntu/Debian:

  ```sh
  sudo apt-get install libx11-dev libxrandr-dev libxcursor-dev libxi-dev \
    libudev-dev libgl1-mesa-dev libfreetype-dev
  ```

On Windows, install Visual Studio with the **Desktop development with C++**
workload. On macOS, install the Xcode command line tools.

## Run it

The first configure downloads Google Test, which takes a minute or so.
After that, each IDE builds and runs the app with one action:

| Environment | Open | Run |
| --- | --- | --- |
| **Visual Studio** | File → Open → Folder | Pick `sfml_exercise.exe` as the startup item once, then **F5** |
| **VS Code** | Open the folder; install the recommended extensions when asked | **Ctrl+Shift+B** to run, **F5** to debug |
| **CLion** | Open the folder; enable the **Debug** CMake preset if asked | **Shift+F10** with the `sfml_exercise` configuration |
| **Vim / terminal** | `cd` into the folder | `make` (or `:make` in Vim) |

Without `make`, use CMake directly:

```sh
cmake --preset debug
cmake --build --preset debug --target run
ctest --preset debug
```

In VS Code, F5 uses the first debug configuration, which is the Windows one.
On Linux or macOS, pick **Debug sfml_exercise (Linux/macOS)** once in the Run
and Debug view. `make test` runs the tests, and so does **CMake: Run Tests** in
VS Code. Visual Studio's Test Explorer shows them when the Google Test adapter
is installed.

For an optimised build, use the `release` preset. It builds into
`build-release/`, so it never overwrites the Debug build:

```sh
cmake --preset release
cmake --build --preset release --target run
ctest --preset release
```

`make PRESET=release` does the same. In VS Code, start **Release
sfml_exercise** from the Run and Debug view, or run the **Run sfml_exercise
(Release)** task. In Visual Studio and CLion, pick the **Release** preset.

The executable is always built at `build/bin/sfml_exercise` (`.exe` on
Windows), or `build-release/bin/sfml_exercise` for the release preset. It loads the sprite image from this source folder, so keep the
repository in place when running it.

## How it works

- `CMakePresets.json` defines a `debug` preset that builds into `build/` and
  a `release` preset that builds into `build-release/`.
  Visual Studio, VS Code and CLion all read it.
- The CMake `run` target builds the app and then starts it. The Makefile and
  the VS Code build task both use it.
- `.vscode/` holds the VS Code tasks, debug configurations and recommended
  extensions. `.run/` holds the CLion run configuration.

## Dependencies

CMake uses an installed SFML 3. If it can't find one, it stops and explains how
to point it at your installation; it does not download SFML unless asked.
Google Test is used if installed and downloaded (1.15.2) otherwise. To use a particular
installation, set `CMAKE_PREFIX_PATH`, `SFML_DIR` or `GTest_DIR` when configuring,
for example:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="/path/to/install"
```

CMake also looks for an installed SFML 3 in these places:

- the folders named by the `SFML_SDK` or `SFML` environment variables, which
  are checked before anywhere else;
- `SFML-3.*` folders at the root of drives C:, D: and E: (for example
  `C:/SFML-3.0.2`), newest version first;
- `/usr/local` and `/usr`, the default Linux install locations.

`SFML_SOURCE` chooses where SFML comes from:

- `SYSTEM` (default): installed SFML only; configure stops with instructions if
  none is found.
- `AUTO`: installed SFML if found, otherwise download and build SFML 3.0.2.
- `FETCH`: always download and build SFML 3.0.2. This takes several minutes.

Google Test has the equivalent `GTEST_SOURCE` setting, which defaults to `AUTO`. CMake's
`FETCHCONTENT_SOURCE_DIR_SFML` and `FETCHCONTENT_SOURCE_DIR_GOOGLETEST` can
point to local source checkouts instead of downloading. SFML is linked
statically, whether installed or downloaded, so the app needs no SFML DLLs to
run. Set `-DSFML_STATIC_LIBRARIES=OFF` to use a shared SFML installation
instead; on Windows its DLLs must then be on `PATH` when running. Use a fresh build
directory when changing dependency sources or compilers.

Set `-DBUILD_TESTING=OFF` to skip Google Test, or `-DBUILD_APP=OFF` to build
and run the tests without SFML.

## Make an exercise

- `src/main.cpp` opens the window and draws `assets/sprite.png`.
- `src/movement.h` contains a small, SFML-independent example to replace or extend.
- `tests/movement_test.cpp` demonstrates testing that code with Google Test.
- The **Build and test** GitHub Actions workflow runs only when manually started
  from the Actions tab; it builds and tests on Linux and Windows.

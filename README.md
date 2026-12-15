# Kinetis

Kinetis is a native C++23 graphics and physics application for macOS. It uses
Apple Metal through Metal-cpp, AppKit/MetalKit for the application and view,
and Project Chrono for rigid-body simulation.

## Prerequisites

- macOS with Xcode (or a selected Xcode installation) and Apple's Metal tools
  (`xcrun`, `metal`, and `metallib`).
- CMake 3.20 or newer, Ninja, and Git.
- Project Chrono 10.0.0, built with its core module and Bullet
  collision support.
- Eigen3 3.3 or newer, required when building Chrono from source.
- Internet access on the first CMake configure so CMake can fetch GoogleTest
  1.17.0.

The `Backend/metal-cpp` submodule is required to build. `metal-analyzer` is an
optional editor/tooling submodule and is not part of the application build.
Use Xcode's C++ compiler; the application does not use Objective-C++ source
files or Swift.

## Clone the repository

Initialize the required submodules when cloning:

```sh
git clone --recurse-submodules https://github.com/hchalin/Kinetis.git
cd Kinetis
```

For an existing clone, initialize/update submodules with:

```sh
git submodule update --init --recursive
```

## Install and locate Project Chrono

Kinetis uses Chrono 10.0.0 APIs. The original development setup used a Chrono
10.0.0 package; its local build enabled several optional modules, but this
project only needs and links `Chrono::Chrono_core`. A minimal Chrono build is
preferred. Keep Chrono's build and install outside tracked project files.

You can use an existing Chrono installation, or build the pinned Eigen and
Chrono revisions locally with the opt-in helper:

```sh
./bootstrap-macos.sh --build-dependencies
```

The script fetches Eigen 3.4.0 and Project Chrono 10.0.0 at pinned commits and
builds them under the ignored `build/deps` directory. It does not invoke a
package manager or write outside the repository. It requires CMake, Ninja,
Git, and Apple's Metal tools to already be installed.

To use an existing Chrono package, provide either its CMake package directory
or its installation prefix. For example:

```sh
cmake --preset debug -DChrono_DIR=/path/to/chrono/lib/cmake/Chrono
```

or:

```sh
cmake --preset debug -DCMAKE_PREFIX_PATH=/path/to/chrono/install
```

The package directory may be named `cmake` or `lib/cmake/Chrono`, depending on
how Chrono was installed. `Chrono_DIR` and `CMAKE_PREFIX_PATH` are local CMake
cache values, not project settings. For a persistent per-machine choice, use
the ignored `CMakeUserPresets.json`; do not commit local package paths.

## Configure and build

The checked-in presets use portable, ignored output directories:
`build/debug` and `build/release`.

Debug:

```sh
cmake --preset debug -DCMAKE_PREFIX_PATH=/path/to/chrono/install
cmake --build --preset debug
```

Release:

```sh
cmake --preset release -DCMAKE_PREFIX_PATH=/path/to/chrono/install
cmake --build --preset release
```

If Chrono is in the local prefix produced by the bootstrap script, substitute
`build/deps/install` for `/path/to/chrono/install`. If using `Chrono_DIR`,
pass that option to the configure command instead. CMake also accepts
`CMAKE_PREFIX_PATH` from the environment.

The app executable is `build/<configuration>/Kinetis`. CMake compiles
`Shaders/Basic.metal` and links the resulting `Kinetis.metallib` as part of
building the application.

## Tests

GoogleTest is fetched automatically by CMake at the pinned 1.17.0 release.
Run all registered unit tests after configuring/building:

```sh
ctest --test-dir build/debug --output-on-failure
```

The unit-test executable can also be run directly:

```sh
./build/debug/KinetisUnitTests
```

## Run

Launch the Debug executable from a Terminal:

```sh
./build/debug/Kinetis
```

The application requires a macOS GUI session and a Metal-capable device.

## Troubleshooting

- **Chrono not found:** configure with `-DChrono_DIR=/path/to/ChronoConfig.cmake-directory`
  or `-DCMAKE_PREFIX_PATH=/path/to/chrono/install`. Ensure the installation
  exports `Chrono::Chrono_core` and is Chrono 10.0.0.
- **Chrono dependency or library missing:** use a complete Chrono installation
  built for the same macOS architecture and configuration. Chrono requires
  Eigen3; Kinetis uses Chrono's core and Bullet collision support.
- **Metal tools not found:** install/select Xcode with the Metal toolchain,
  then check `xcode-select -p` and `xcrun --find metal`.
- **Ninja or CMake preset unavailable:** install CMake 3.20+ and Ninja, or
  configure manually with a generator supported by your IDE. CLion can open
  the project and use the checked-in CMake presets.
- **Submodule headers missing:** run
  `git submodule update --init --recursive`.
- **GoogleTest fetch fails:** check network access and rerun the configure
  command; GoogleTest is fetched by CMake and is not installed globally.
- **Stale local paths:** remove only the relevant ignored build directory and
  configure again with the correct local Chrono discovery option.

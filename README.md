# glem

Build a C++ SDL2 app for web via webassembly and emscripten or desktop (with ninja/gcc presets for now).

Project dependencies are managed via vcpkg in manifest mode.

## Build for web

Ensure that vcpkg is available and `VCPKG_ROOT` set.

Ensure emscripten is available and `EMROOT` set, e.g.:

    source ~/repos/emsdk/emsdk_env.fish

Ensure dependencies are available for wasm build, e.g.:

    embuilder build sdl2

Configure and build via cmake

    cmake --preset wasm
    cmake --build --preset wasm-release

Preview result, locally served

    emrun build/wasm/glem.html

Copy distributable files to `dist/web/bin`:

    cmake --install ./build/wasm --prefix dist/web

## Build for desktop

Ensure that vcpkg is available and `VCPKG_ROOT` set.

Configure and build via cmake, e.g. for release configuration:

    cmake --preset desktop-ninja-gcc
    cmake --build --preset desktop-ninja-gcc-release

Run in terminal

    ./build/desktop-ninja-gcc/Release/glem

Copy binary to `dist/desktop`:

    cmake --install ./build/desktop-ninja-gcc --config Release --prefix dist/desktop
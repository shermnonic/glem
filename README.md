# glem

Build a C++ SDL2 app for web via webassembly and emscripten or Linux desktop via ninja and gcc.

## Build for web

Ensure emscripten is available and `EMROOT` set, e.g.:

    source ~/repos/emsdk/emsdk_env.fish

Ensure dependencies are available for wasm build, e.g.:

    embuilder build sdl2

Configure and build via cmake

    cmake --preset wasm
    cmake --build --preset wasm-release

Preview result, locally served

    emrun build/wasm/glem.html

## Build for desktop

Ensure that SDL2 is available.

Configure and build via cmake

    cmake --preset ninja-gcc
    cmake --build --preset desktop-release

Run in terminal

    ./build/ninja-gcc/Release/glem
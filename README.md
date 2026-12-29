# glem

Build C++ to webassembly via emscripten.

## How to build

Ensure emscripten is available and `EMROOT` set, e.g.:

    source ~/repos/emsdk/emsdk_env.fish

Ensure dependencies are available for wasm build, e.g.:

    embuilder build sdl2

Build via cmake

    cmake --preset wasm
    cmake --build --preset wasm-release

Preview result, locally served

    emrun build/wasm/glem.html




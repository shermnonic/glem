cmake_minimum_required(VERSION 3.26)

project(glem LANGUAGES CXX)

find_package(SDL2 REQUIRED)

add_definitions(-std=c++23)
set(CMAKE_CXX_STANDARD 23)

add_executable(glem main.cpp)
target_link_libraries(glem SDL2::SDL2)

if (EMSCRIPTEN)
    set_target_properties(glem PROPERTIES SUFFIX ".html")  # or ".wasm" for standalone

    #set_target_properties(glem PROPERTIES COMPILE_FLAGS "-Os -s SIDE_MODULE=1 ")
    #set_target_properties(glem PROPERTIES LINK_FLAGS    "-Os -s WASM=1 -s SIDE_MODULE=1 -s STANDALONE_WASM --no-entry")

    #target_sources(glem PRIVATE platform_web.cpp)

    target_link_options(glem PRIVATE -sALLOW_MEMORY_GROWTH)
else()
    #target_sources(glem PRIVATE platform_desktop.cpp)
endif()

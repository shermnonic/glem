cmake_minimum_required(VERSION 3.26)

project(glem LANGUAGES CXX)

find_package(SDL2 REQUIRED)

add_definitions(-std=c++23)
set(CMAKE_CXX_STANDARD 23)

add_executable(glem main.cpp)
target_link_libraries(glem SDL2::SDL2)

if (EMSCRIPTEN)
    set_target_properties(glem PROPERTIES SUFFIX ".html")  # or ".wasm" for standalone

    target_link_options(glem PRIVATE 
        -sALLOW_MEMORY_GROWTH
        "SHELL:--shell-file ${CMAKE_SOURCE_DIR}/glem-template.html"
    )

    #target_sources(glem PRIVATE platform_web.cpp)
else()
    #target_sources(glem PRIVATE platform_desktop.cpp)
endif()

cmake_minimum_required(VERSION 3.26)

project(glem LANGUAGES CXX)

find_package(SDL2 CONFIG REQUIRED)

add_definitions(-std=c++23)
set(CMAKE_CXX_STANDARD 23)

if (MSVC)
    add_compile_options(/W4)
else()
    # additional warnings
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_executable(glem)
target_sources(glem PRIVATE main.cpp)
target_link_libraries(glem SDL2::SDL2)

if (EMSCRIPTEN)
    set_target_properties(glem PROPERTIES SUFFIX ".html")

    target_link_options(glem PRIVATE 
        -sALLOW_MEMORY_GROWTH
        "SHELL:--shell-file ${CMAKE_SOURCE_DIR}/glem-template.html"
    )

    # It seems there is no automated way to collect all relevant files yet, so we have to manually specify them here.
    # (Note that the main target is installable via the install(TARGETS ...) command, but not the *.js and *.wasm files.)
    install(
        FILES 
            ${CMAKE_BINARY_DIR}/glem.html 
            ${CMAKE_BINARY_DIR}/glem.js 
            ${CMAKE_BINARY_DIR}/glem.wasm 
        TYPE 
            BIN
    )
else()
    install(TARGETS glem)
endif()


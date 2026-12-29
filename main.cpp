#include <cstdlib>
#include <print>

#include <SDL2/SDL.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

SDL_Renderer *renderer = nullptr;
int screenWidth = 512;
int screenHeight = 512;
float posX = 0;
float posY = 0;
constexpr int BOX_SIZE = 23;

void main_loop_tick()
{
    // SDL main loop code adapted from https://www.cosmiclearn.com/wasm/emscripten-sdl-opengl.php
    SDL_Event event;
    
    // auto currentTicks = SDL_GetTicks();
    // float deltaTime = (currentTicks - lastTicks) / 1000.0f;

    // 1. Process standard SDL2 Input Events
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
        {
#ifdef __EMSCRIPTEN__
            emscripten_cancel_main_loop();
#else
            std::exit(0);
#endif
            return;
        }
        else if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_RESIZED)
        {
            screenWidth = event.window.data1;
            screenHeight = event.window.data2;
            std::println("Screen resized to {} x {}", screenWidth, screenHeight);
        }
        else if (event.type == SDL_MOUSEMOTION)
        {
            if (event.motion.state & SDL_BUTTON_LMASK)
            {
                posX = static_cast<float>(event.motion.x) - (BOX_SIZE / 2.f);
                posY = static_cast<float>(event.motion.y) - (BOX_SIZE / 2.f);
            }
        }
        else if (event.type == SDL_MOUSEBUTTONDOWN)
        {
            posX = static_cast<float>(event.button.x) - (BOX_SIZE / 2.f);
            posY = static_cast<float>(event.button.y) - (BOX_SIZE / 2.f);
        }
    }

    // 2. Render Pass
    SDL_SetRenderDrawColor(renderer, 23, 42, 23, 255);
    SDL_RenderClear(renderer);

    SDL_Rect const rect = {static_cast<int>(posX), static_cast<int>(posY), BOX_SIZE, BOX_SIZE};
    SDL_SetRenderDrawColor(renderer, 230, 230, 230, 255);
    SDL_RenderFillRect(renderer, &rect);

    // Swap the frame buffers (presents to HTML5 Canvas)
    SDL_RenderPresent(renderer);
}

int main(int argc [[maybe_unused]], char **argv [[maybe_unused]])
{
    // SDL initialization code adapted from
    // https://www.cosmiclearn.com/wasm/emscripten-sdl-opengl.php

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        std::println("SDL_Init Error: {}", SDL_GetError());
        return EXIT_FAILURE;
    }

    SDL_Window *window =
        SDL_CreateWindow("glem", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, screenWidth,
                         screenHeight, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

    if (!window)
    {
        std::println("SDL_CreateWindow Error: {}", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    if (!renderer)
    {
        std::println("SDL_CreateRenderer Error: {}", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    std::println("Starting main render loop...");

#ifdef __EMSCRIPTEN__
    // Hand execution to browser event loop
    emscripten_set_main_loop(main_loop_tick, 0, 1);
#else
    while(true)
    {
        main_loop_tick();
    }
#endif

    return EXIT_SUCCESS;
}

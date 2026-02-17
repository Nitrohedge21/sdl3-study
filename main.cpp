#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_video.h>
#include <cmath>
#include <string_view>
#include <filesystem>
#include <thread>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

// 1. Define a struct to hold your "App State"
struct AppContext {
    SDL_Window* window;
    SDL_Renderer* renderer;
};

SDL_AppResult SDL_AppInit(void** state, int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) return SDL_APP_FAILURE;
    AppContext* app = new AppContext();
    *state = app;

    app->window = SDL_CreateWindow("SDL3 Test", SCREEN_WIDTH, SCREEN_HEIGHT, SDL_EVENT_WINDOW_SHOWN);

    app->renderer = SDL_CreateRenderer(app->window, NULL);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* state) {
    AppContext* app = (AppContext*)state;

    Uint64 currentTime = SDL_GetTicks();

    // Toggle color every 3000ms (3 seconds)
    if ((currentTime / 3000) % 2 == 0) {
        SDL_SetRenderDrawColor(app->renderer, 255, 0, 0, 255); // Red
    }
    else {
        SDL_SetRenderDrawColor(app->renderer, 0, 255, 0, 255); // Green
    }


    // This basically has to happen at the end of "Update" function
    // In order to actually make changes on the screen
    SDL_RenderClear(app->renderer);
    
    SDL_RenderPresent(app->renderer);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* state, SDL_Event* event) {
    if (event->type == SDL_EVENT_QUIT) return SDL_APP_SUCCESS;
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* state, SDL_AppResult result) {
    if (state) {
        AppContext* app = (AppContext*)state;
        SDL_DestroyRenderer(app->renderer);
        SDL_DestroyWindow(app->window);
        delete app;
    }
    SDL_Quit();
}
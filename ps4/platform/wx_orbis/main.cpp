#include <SDL2/SDL.h>
#include <cstdio>

namespace {
FILE* gLog = nullptr;

void Log(const char* message) {
    std::puts(message);
    if (gLog) {
        std::fprintf(gLog, "%s\n", message);
        std::fflush(gLog);
    }
}

void WaitOnFatalError(const char* stage) {
    const char* error = SDL_GetError();
    std::fprintf(stdout, "[FileZilla] FATAL: %s: %s\n", stage, error);
    if (gLog) {
        std::fprintf(gLog, "[FileZilla] FATAL: %s: %s\n", stage, error);
        std::fflush(gLog);
    }
    for (;;) SDL_Delay(1000);
}

void DrawTestPattern(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 20, 32, 43, 255);
    SDL_RenderClear(renderer);
    const SDL_Rect bars[] = {
        {120, 120, 1680, 120}, {120, 300, 1680, 120},
        {120, 480, 1680, 120}, {120, 660, 1680, 120},
        {120, 840, 1680, 120}
    };
    const SDL_Color colors[] = {
        {46, 134, 171, 255}, {88, 166, 92, 255},
        {224, 161, 58, 255}, {184, 92, 92, 255},
        {119, 119, 170, 255}
    };
    for (unsigned int i = 0; i < sizeof(bars) / sizeof(bars[0]); ++i) {
        SDL_SetRenderDrawColor(renderer, colors[i].r, colors[i].g,
                               colors[i].b, colors[i].a);
        SDL_RenderFillRect(renderer, &bars[i]);
    }
    SDL_RenderPresent(renderer);
}
}

int main(int, char**) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    gLog = std::fopen("/data/FileZilla.log", "a");
    Log("[FileZilla] SDL2 startup");

    // Bring up video independently; controller support is optional.
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        WaitOnFatalError("SDL video initialization");
    }
    Log("[FileZilla] SDL video initialized");

    if (SDL_InitSubSystem(SDL_INIT_JOYSTICK) == 0) {
        SDL_JoystickEventState(SDL_ENABLE);
        Log("[FileZilla] SDL joystick subsystem initialized");
    } else {
        Log("[FileZilla] SDL joystick unavailable; continuing without it");
    }

    SDL_Window* window = SDL_CreateWindow(
        "FileZilla", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
        1920, 1080, 0);
    if (!window) WaitOnFatalError("SDL_CreateWindow");
    Log("[FileZilla] SDL window created");

    // Match the renderer creation path used in the working PS4 Calculator.
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);
    if (!renderer) WaitOnFatalError("SDL_CreateRenderer");
    Log("[FileZilla] SDL renderer created");

    Log("[FileZilla] Entering SDL2 render loop");
    for (;;) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            // Intentionally remain resident instead of returning from main.
        }
        DrawTestPattern(renderer);
        SDL_Delay(16);
    }
}

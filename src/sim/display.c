#include "../platform.h"
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>

#define SCALE 4

static SDL_Window   *s_window   = NULL;
static SDL_Renderer *s_renderer = NULL;
static bool          s_quit     = false;

void platform_display_init(void) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return;
    }
    s_window = SDL_CreateWindow(
        "simfriend",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        DISPLAY_WIDTH * SCALE, DISPLAY_HEIGHT * SCALE,
        0
    );
    if (!s_window) {
        fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        return;
    }
    s_renderer = SDL_CreateRenderer(s_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!s_renderer)
        s_renderer = SDL_CreateRenderer(s_window, -1, SDL_RENDERER_SOFTWARE);
}

void platform_display_flush(const uint8_t *framebuf) {
    if (!s_renderer) return;

    SDL_SetRenderDrawColor(s_renderer, 0x1A, 0x1A, 0x2E, 0xFF);  // dark background
    SDL_RenderClear(s_renderer);

    SDL_SetRenderDrawColor(s_renderer, 0xA0, 0xFF, 0xA0, 0xFF);  // green phosphor pixels

    for (int y = 0; y < DISPLAY_HEIGHT; y++) {
        for (int x = 0; x < DISPLAY_WIDTH; x++) {
            if (framebuf[y * DISPLAY_WIDTH + x]) {
                SDL_Rect r = { x * SCALE, y * SCALE, SCALE, SCALE };
                SDL_RenderFillRect(s_renderer, &r);
            }
        }
    }
    SDL_RenderPresent(s_renderer);
}

void platform_poll_events(void) {
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_QUIT)
            s_quit = true;
        if (ev.type == SDL_KEYDOWN && ev.key.keysym.sym == SDLK_ESCAPE)
            s_quit = true;
    }
}

bool platform_should_quit(void) {
    return s_quit;
}
